/**
 * @file    fileio.c
 * @brief   文件读写模块实现
 * @details 实现地铁线网数据的结构化文本文件保存和加载功能
 */

#include "fileio.h"
#include "utils.h"      /* SafeReadLineNonEmpty 安全输入函数 */

/* ================================================================
 * 函数：SaveGraphToFile
 * 功能：将地铁线网数据保存到文件
 * 参数：G - 指向地铁线网图的指针
 * 文件格式说明：
 *   第1行：站点数 线路数
 *   接下来 stationNum 行：站点名 isTransfer lineCount lines...
 *   接下来 1 行：边数
 *   接下来 edgeCount 行：u v runTime lineID
 * 说明：由于是无向图，每条边只保存一次（i < j 时保存）
 * ================================================================ */
void SaveGraphToFile(MGraph *G) {
    /* 空图检查 */
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空，无法保存！\n");
        return;
    }

    char filename[100];
    printf("\n请输入保存文件名：");
    fflush(stdout);
    /* 使用 SafeReadLineNonEmpty 拒绝空文件名 */
    if (SafeReadLineNonEmpty(filename, sizeof(filename), "文件名") == NULL) {
        return;
    }

    /* 打开文件（写入模式） */
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("无法创建文件【%s】！\n", filename);
        return;
    }

    /* ---- 第1部分：写入站点数和线路数 ---- */
    fprintf(fp, "%d %d\n", G->stationNum, G->lineNum);

    /* ---- 第2部分：写入每个站点的信息 ---- */
    for (int i = 0; i < G->stationNum; i++) {
        fprintf(fp, "%s %d %d",                              /* 名称 是否换乘站 线路数 */
                G->stationList[i].name,
                G->stationList[i].isTransfer,
                G->stationList[i].lineCount);
        for (int k = 0; k < G->stationList[i].lineCount; k++) {
            fprintf(fp, " %d", G->stationList[i].lines[k]);  /* 各线路编号 */
        }
        fprintf(fp, "\n");
    }

    /* ---- 第3部分：统计边数（去重） ---- */
    int edgeCount = 0;
    for (int i = 0; i < G->stationNum; i++) {
        ENode *e = G->stationList[i].firstEdge;
        while (e) {
            if (i < e->index) edgeCount++;  /* 只计算 i<j 的边，避免重复 */
            e = e->next;
        }
    }

    fprintf(fp, "%d\n", edgeCount);         /* 写入边数 */

    /* ---- 第4部分：写入每条边 ---- */
    for (int i = 0; i < G->stationNum; i++) {
        ENode *e = G->stationList[i].firstEdge;
        while (e) {
            if (i < e->index) {             /* 每条边只写一次 */
                fprintf(fp, "%d %d %d %d\n", i, e->index, e->runTime, e->lineID);
            }
            e = e->next;
        }
    }

    fclose(fp);                             /* 关闭文件 */
    printf("\n地铁线网数据已保存到【%s】！\n", filename);
    printf("  站点数：%d，线路数：%d，边数：%d\n",
           G->stationNum, G->lineNum, edgeCount);
}

/* ================================================================
 * 函数：LoadGraphFromFile
 * 功能：从文件加载地铁线网数据
 * 参数：G - 指向地铁线网图的指针
 * 说明：按照 SaveGraphToFile 的文件格式读取数据；
 *       加载前会先销毁旧图，确保数据一致性；
 *       包含文件格式校验和容量检查
 * ================================================================ */
void LoadGraphFromFile(MGraph *G) {
    char filename[100];
    printf("\n请输入加载文件名：");
    fflush(stdout);
    /* 使用 SafeReadLineNonEmpty 拒绝空文件名 */
    if (SafeReadLineNonEmpty(filename, sizeof(filename), "文件名") == NULL) {
        return;
    }

    /* 打开文件（读取模式） */
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("无法打开文件【%s】！\n", filename);
        return;
    }

    /* ---- 销毁旧图，准备加载新数据 ---- */
    DestroyGraph(G);
    InitGraph(G);

    /* ---- 读取站点数和线路数 ---- */
    if (fscanf(fp, "%d %d", &G->stationNum, &G->lineNum) != 2) {
        printf("文件格式错误：无法读取站点数和线路数！\n");
        fclose(fp);
        return;
    }

    /* 容量检查 */
    if (G->stationNum > MAX_VERTEX_NUM) {
        printf("站点数(%d)超出最大限制(%d)！\n", G->stationNum, MAX_VERTEX_NUM);
        fclose(fp);
        return;
    }

    /* ---- 读取每个站点的信息 ---- */
    for (int i = 0; i < G->stationNum; i++) {
        fscanf(fp, "%s %d %d",                              /* 名称 是否换乘站 线路数 */
               G->stationList[i].name,
               &G->stationList[i].isTransfer,
               &G->stationList[i].lineCount);
        if (G->stationList[i].isTransfer) G->transferNum++; /* 统计换乘站 */

        for (int k = 0; k < G->stationList[i].lineCount; k++) {
            fscanf(fp, "%d", &G->stationList[i].lines[k]);  /* 读取线路编号 */
        }
        G->stationList[i].firstEdge = NULL;                 /* 初始化邻接表为空 */
    }

    /* ---- 读取边数 ---- */
    int edgeCount;
    fscanf(fp, "%d", &edgeCount);

    /* ---- 读取每条边并重建邻接表 ---- */
    for (int i = 0; i < edgeCount; i++) {
        int u, v, time, line;
        fscanf(fp, "%d %d %d %d", &u, &v, &time, &line);

        /* 创建双向边 u -> v（头插法） */
        ENode *e1 = (ENode *)malloc(sizeof(ENode));
        e1->index = v;
        e1->runTime = time;
        e1->lineID = line;
        e1->next = G->stationList[u].firstEdge;
        G->stationList[u].firstEdge = e1;

        /* 创建双向边 v -> u（头插法） */
        ENode *e2 = (ENode *)malloc(sizeof(ENode));
        e2->index = u;
        e2->runTime = time;
        e2->lineID = line;
        e2->next = G->stationList[v].firstEdge;
        G->stationList[v].firstEdge = e2;
    }

    fclose(fp);                                         /* 关闭文件 */
    printf("\n地铁线网数据已从【%s】加载！\n", filename);
    printf("  站点数：%d，线路数：%d，换乘站数：%d\n",
           G->stationNum, G->lineNum, G->transferNum);
}