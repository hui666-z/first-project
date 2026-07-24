/**
 * @file    graph.c
 * @brief   地铁线网图基本操作实现
 * @details 实现图的初始化、创建、展示、查找、销毁、线路详情、统计信息等核心功能，
 *          所有输入均使用 utils.h 中的 SafeReadLine/SafeReadInt/SafeReadTwoInt
 */

#include "graph.h"
#include "utils.h"      /* 公共工具函数（SafeReadLine等） */
#include <ctype.h>      /* 字符处理函数 */

/* ================================================================
 * 函数：InitGraph
 * 功能：初始化图结构，将所有字段清零
 * 说明：遍历所有顶点的顶点数组，清空名称、标记和邻接表头指针
 * ================================================================ */
void InitGraph(MGraph *G) {
    G->stationNum = 0;
    G->lineNum = 0;
    G->transferNum = 0;
    for (int i = 0; i < MAX_VERTEX_NUM; i++) {
        G->stationList[i].name[0] = '\0';   /* 空字符串表示未使用 */
        G->stationList[i].isTransfer = 0;   /* 默认不是换乘站 */
        G->stationList[i].lineCount = 0;    /* 无经过线路 */
        G->stationList[i].firstEdge = NULL; /* 邻接表为空 */
    }
}

/* ================================================================
 * 函数：LocateVertex
 * 功能：按站点名称查找顶点索引
 * 参数：G    - 指向图的指针
 *       name - 要查找的站点名称
 * 返回值：找到返回索引值(0~stationNum-1)，未找到返回 -1
 * 说明：线性遍历 stationList 数组，使用 strcmp 进行精确匹配
 * ================================================================ */
int LocateVertex(MGraph *G, const char *name) {
    for (int i = 0; i < G->stationNum; i++) {
        if (strcmp(G->stationList[i].name, name) == 0) {
            return i;   /* 名称匹配，返回索引 */
        }
    }
    return -1;          /* 未找到 */
}

/* ================================================================
 * 函数：CreateGraph
 * 功能：交互式创建地铁线网图
 * 说明：创建流程：
 *       1. 显示操作指南
 *       2. 输入站点总数和线路总数（SafeReadTwoInt）
 *       3. 逐个输入站点名称（SafeReadLine），换乘站名称后加 * 号
 *       4. 逐条线路输入站点序列及运行时间（SafeReadInt）
 *       5. 自动构建邻接表的双向边
 *       输入错误自动重试，输入 0 可取消
 * ================================================================ */
void CreateGraph(MGraph *G) {
    /* ---- 销毁旧图，重新初始化 ---- */
    DestroyGraph(G);
    InitGraph(G);

    printf("\n");
    printf("╔══════════════════════════════════════════════╗\n");
    printf("║         创建地铁线网图 - 操作指南           ║\n");
    printf("╠══════════════════════════════════════════════╣\n");
    printf("║  ① 站点总数 和 线路总数                     ║\n");
    printf("║  ② 每个站点的名称（换乘站名称后加 * 号）    ║\n");
    printf("║  ③ 每条线路依次经过哪些站点                 ║\n");
    printf("║  ④ 相邻站点之间的运行时间（分钟）           ║\n");
    printf("║  ※ 输入 back 可返回上一步                   ║\n");
    printf("║  ※ 输入 0 可随时取消创建                    ║\n");
    printf("╚══════════════════════════════════════════════╝\n");

    int ret;
    char prompt[200];
    char lineBuf[500];

    /* ===== 第1步：输入站点数和线路数 ===== */
step1:
    printf("\n--- 第1步：输入站点数和线路数 ---\n");
    printf("示例：如果有 25 个站点、5 条线路，请输入：25 5\n");
    ret = SafeReadTwoInt("请输入站点总数和线路总数（输入 back 取消）：",
                         &G->stationNum, &G->lineNum);
    if (ret == -1) { printf("已取消创建。\n"); return; }
    if (ret == -2) { printf("已取消创建。\n"); return; }
    if (G->stationNum == 0 || G->lineNum == 0) {
        printf("已取消创建。\n");
        return;
    }
    if (G->stationNum <= 0 || G->lineNum <= 0) {
        printf("[错误] 站点数和线路数必须大于 0！\n");
        goto step1;
    }
    if (G->stationNum > MAX_VERTEX_NUM) {
        printf("[错误] 站点数不能超过 %d！\n", MAX_VERTEX_NUM);
        goto step1;
    }
    printf("已设定：%d 个站点，%d 条线路\n\n", G->stationNum, G->lineNum);

    /* ===== 第2步：输入站点名称 ===== */
step2:
    printf("--- 第2步：输入站点名称 ---\n");
    printf("说明：逐个输入站点名称，换乘站请在名称末尾加 * 号\n");
    printf("示例：普通站 → 火车站\n");
    printf("      换乘站 → 中心广场*\n");
    printf("提示：输入 back 可返回第1步重新设置站点数和线路数\n\n");

    /* 重置第2步的状态（从第3步退回时可能需要） */
    G->transferNum = 0;
    for (int i = 0; i < G->stationNum; i++) {
        G->stationList[i].name[0] = '\0';
        G->stationList[i].isTransfer = 0;
        G->stationList[i].lineCount = 0;
        /* 清除旧边 */
        ENode *e = G->stationList[i].firstEdge;
        while (e) { ENode *tmp = e; e = e->next; free(tmp); }
        G->stationList[i].firstEdge = NULL;
    }

    for (int i = 0; i < G->stationNum; i++) {
        printf("第 %d/%d 个站点名称：", i + 1, G->stationNum);
        if (SafeReadLine(G->stationList[i].name, MAX_NAME_LEN) == NULL) {
            printf("已取消创建。\n");
            DestroyGraph(G);
            return;
        }
        /* 输入 back 返回第1步 */
        if (strcmp(G->stationList[i].name, "back") == 0) {
            printf("  → 返回第1步\n");
            goto step1;
        }
        /* 空名称检查 */
        if (G->stationList[i].name[0] == '\0') {
            printf("  [错误] 站点名称不能为空，请重新输入\n");
            i--;
            continue;
        }
        /* 检查重复名称 */
        for (int j = 0; j < i; j++) {
            if (strcmp(G->stationList[i].name, G->stationList[j].name) == 0) {
                printf("  [错误] 站点名称【%s】已存在，请换一个名字\n",
                       G->stationList[i].name);
                i--;
                goto nextStation;
            }
        }

        /* 检测换乘站标记 */
        int len = (int)strlen(G->stationList[i].name);
        if (len > 0 && G->stationList[i].name[len - 1] == '*') {
            G->stationList[i].isTransfer = 1;
            G->stationList[i].name[len - 1] = '\0';
            G->transferNum++;
            printf("  → 已识别为换乘站：%s\n", G->stationList[i].name);
        } else {
            G->stationList[i].isTransfer = 0;
        }
        G->stationList[i].lineCount = 0;
        G->stationList[i].firstEdge = NULL;
        nextStation:;
    }

    /* 打印站点清单供用户参考 */
    printf("\n已录入的站点清单：\n");
    for (int i = 0; i < G->stationNum; i++) {
        printf("  %2d. %s%s\n", i + 1, G->stationList[i].name,
               G->stationList[i].isTransfer ? " [换乘站]" : "");
    }

    /* ===== 第3步：输入每条线路的站点序列 ===== */
    printf("\n--- 第3步：输入线路站点序列 ---\n");
    printf("说明：逐条输入每条线路依次经过的站点名称，用空格分隔\n");
    printf("示例：火车站 市政府 中心广场 人民医院 大学城\n");
    printf("提示：输入 back 可返回第2步重新设置站点名称\n\n");

    for (int line = 0; line < G->lineNum; line++) {
        int count;

    step3a:
        sprintf(prompt, "线路 %d 包含几个站点（输入 back 返回第2步）：",
                line + 1);
        ret = SafeReadInt(prompt, &count);
        if (ret == -1) {
            printf("已取消创建。\n");
            DestroyGraph(G);
            return;
        }
        if (ret == -2) {
            printf("  → 返回第2步\n");
            goto step2;
        }
        if (count <= 0) {
            printf("  [错误] 站点数必须大于 0\n");
            goto step3a;
        }

    step3b:
        printf("请输入线路 %d 的 %d 个站点名称（空格分隔）：\n", line + 1, count);
        printf("  示例：火车站 市政府 中心广场 人民医院 大学城\n");
        printf("  提示：输入 back 返回上一步重新设置站点数\n");
        printf("  → ");
        fflush(stdout);
        if (SafeReadLine(lineBuf, sizeof(lineBuf)) == NULL) {
            printf("已取消创建。\n");
            DestroyGraph(G);
            return;
        }
        /* 输入 back 返回 step3a */
        if (strcmp(lineBuf, "back") == 0) {
            printf("  → 返回上一步\n");
            goto step3a;
        }
        /* 空行拒绝 */
        if (lineBuf[0] == '\0') {
            printf("  [错误] 线路站点序列不能为空，请重新输入\n");
            goto step3b;
        }

        /* 解析站点名 */
        char *token = strtok(lineBuf, " \t");
        int prevIdx = -1;
        int actualCount = 0;
        int invalidStation = 0;
        int backToStep3b = 0;  /* 运行时间输入 back 时置1 */

        while (token != NULL && !backToStep3b) {
            actualCount++;
            int idx = LocateVertex(G, token);
            if (idx == -1) {
                printf("  [错误] 站点【%s】不存在，请重新输入线路 %d\n",
                       token, line + 1);
                invalidStation = 1;
                break;
            }

            /* 记录该站点经过的线路（避免重复记录） */
            int found = 0;
            for (int k = 0; k < G->stationList[idx].lineCount; k++) {
                if (G->stationList[idx].lines[k] == line) {
                    found = 1;
                    break;
                }
            }
            if (!found && G->stationList[idx].lineCount < MAX_LINE_NUM) {
                G->stationList[idx].lines[G->stationList[idx].lineCount++] = line;
            }

            /* 与前一站建立双向边 */
            if (prevIdx != -1) {
                int runTime;
                sprintf(prompt,
                    "  【%s】→【%s】运行时间（分钟）（输入 back 返回上一步）：",
                    G->stationList[prevIdx].name,
                    G->stationList[idx].name);
                ret = SafeReadInt(prompt, &runTime);
                if (ret == -1) {
                    printf("已取消创建。\n");
                    DestroyGraph(G);
                    return;
                }
                if (ret == -2) {
                    printf("  → 返回上一步，重新输入线路站点序列\n");
                    backToStep3b = 1;
                    break;
                }
                if (runTime <= 0) {
                    printf("  [错误] 运行时间必须大于 0\n");
                    sprintf(prompt,
                        "  【%s】→【%s】运行时间（分钟）（输入 back 返回上一步）：",
                        G->stationList[prevIdx].name,
                        G->stationList[idx].name);
                    ret = SafeReadInt(prompt, &runTime);
                    if (ret == -1) {
                        printf("已取消创建。\n");
                        DestroyGraph(G);
                        return;
                    }
                    if (ret == -2) {
                        printf("  → 返回上一步，重新输入线路站点序列\n");
                        backToStep3b = 1;
                        break;
                    }
                    if (runTime <= 0) {
                        printf("已取消创建。\n");
                        DestroyGraph(G);
                        return;
                    }
                }

                /* 创建双向边（头插法，O(1)） */
                ENode *e1 = (ENode *)malloc(sizeof(ENode));
                e1->index = idx;
                e1->runTime = runTime;
                e1->lineID = line;
                e1->next = G->stationList[prevIdx].firstEdge;
                G->stationList[prevIdx].firstEdge = e1;

                ENode *e2 = (ENode *)malloc(sizeof(ENode));
                e2->index = prevIdx;
                e2->runTime = runTime;
                e2->lineID = line;
                e2->next = G->stationList[idx].firstEdge;
                G->stationList[idx].firstEdge = e2;
            }

            prevIdx = idx;
            token = strtok(NULL, " \t");
        }

        /* 运行时间输入 back：清除本条线路已创建的边，回到 step3b */
        if (backToStep3b) {
            /* 清除本条线路的所有边 */
            for (int i = 0; i < G->stationNum; i++) {
                ENode *prev = NULL;
                ENode *e = G->stationList[i].firstEdge;
                while (e) {
                    if (e->lineID == line) {
                        ENode *tmp = e;
                        if (prev) prev->next = e->next;
                        else G->stationList[i].firstEdge = e->next;
                        e = e->next;
                        free(tmp);
                    } else {
                        prev = e;
                        e = e->next;
                    }
                }
                /* 清除线路记录 */
                for (int k = 0; k < G->stationList[i].lineCount; k++) {
                    if (G->stationList[i].lines[k] == line) {
                        for (int m = k; m < G->stationList[i].lineCount - 1; m++)
                            G->stationList[i].lines[m] = G->stationList[i].lines[m + 1];
                        G->stationList[i].lineCount--;
                        break;
                    }
                }
            }
            goto step3b;
        }

        /* 遇到不存在的站点：退回重新输入整条线路 */
        if (invalidStation) {
            line--;
            continue;
        }

        /* 未解析到任何有效站点：提示重新输入 */
        if (actualCount == 0) {
            printf("  [错误] 未识别到任何有效站点，请重新输入线路 %d\n", line + 1);
            line--;
            continue;
        }

        if (actualCount != count) {
            printf("  [提示] 实际输入了 %d 个站点（预期 %d 个）\n",
                   actualCount, count);
        }
    }

    /* ===== 完成 ===== */
    printf("\n╔═════════════════════════════════╗\n");
    printf("║  地铁线网图创建成功！          ║\n");
    printf("║  站点数：%2d  线路数：%2d       ║\n",
           G->stationNum, G->lineNum);
    printf("║  换乘站：%2d                    ║\n",
           G->transferNum);
    printf("╚═════════════════════════════════╝\n");
}

/* ================================================================
 * 函数：ShowGraph
 * 功能：以邻接矩阵形式展示地铁线网图
 * 说明：先将邻接表转换为邻接矩阵，再格式化输出
 * ================================================================ */
void ShowGraph(MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n[提示] 地铁线网图为空，请先选择「1」创建图！\n");
        return;
    }

    printf("\n========== 地铁线网图（邻接矩阵） ==========\n");
    printf("说明：数字 = 运行时间（分钟）， - = 无直接连通\n");
    printf("      带 * 为换乘站，换乘额外增加 %d 分钟\n\n", TRANSFER_PENALTY);

    /* 构建邻接矩阵 */
    int matrix[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
    for (int i = 0; i < G->stationNum; i++) {
        for (int j = 0; j < G->stationNum; j++) {
            matrix[i][j] = (i == j) ? 0 : INF;
        }
    }
    for (int i = 0; i < G->stationNum; i++) {
        const ENode *e = G->stationList[i].firstEdge;
        while (e) {
            matrix[i][e->index] = e->runTime;
            e = e->next;
        }
    }

    /* 表头 */
    printf("%-12s", "站点");
    for (int i = 0; i < G->stationNum; i++) {
        if (G->stationList[i].isTransfer) {
            printf("%8s*", G->stationList[i].name);
        } else {
            printf("%9s", G->stationList[i].name);
        }
    }
    printf("\n");

    printf("%-12s", "--------");
    for (int i = 0; i < G->stationNum; i++) printf("---------");
    printf("\n");

    /* 矩阵数据 */
    for (int i = 0; i < G->stationNum; i++) {
        printf("%-12s", G->stationList[i].name);
        for (int j = 0; j < G->stationNum; j++) {
            if (matrix[i][j] == INF) {
                printf("%8s", "-");
            } else {
                printf("%8d", matrix[i][j]);
            }
        }
        printf("\n");
    }
    printf("==============================================\n");
}

/* ================================================================
 * 函数：ShowStations
 * 功能：展示所有站点详细信息
 * ================================================================ */
void ShowStations(MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n[提示] 地铁线网图为空，请先选择「1」创建图！\n");
        return;
    }

    printf("\n========== 站点信息一览 ==========\n");
    printf("%-4s %-14s %-6s %s\n", "编号", "站点名", "换乘站", "所属线路");
    printf("------------------------------------\n");
    for (int i = 0; i < G->stationNum; i++) {
        printf("%-4d %-14s %-6s ",
               i + 1,
               G->stationList[i].name,
               G->stationList[i].isTransfer ? "是" : "否");
        for (int k = 0; k < G->stationList[i].lineCount; k++) {
            printf("L%d ", G->stationList[i].lines[k] + 1);
        }
        printf("\n");
    }
    printf("==================================\n");
}

/* ================================================================
 * 函数：ShowLineInfo 【新增优化】
 * 功能：逐条线路展示地铁线路详情
 * 说明：遍历每条线路，按顺序列出该线路经过的所有站点名称、
 *       运行时间及换乘站标记，帮助用户直观了解线路走向
 * ================================================================ */
void ShowLineInfo(const MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n[提示] 地铁线网图为空，请先选择「1」创建图！\n");
        return;
    }

    printf("\n========== 地铁线路详情 ==========\n");

    /* 逐条线路展示 */
    for (int line = 0; line < G->lineNum; line++) {
        printf("\n── 线路 %d ──\n", line + 1);

        /* 找出该线路的起始站点（只有一个线路邻居的站点，或任意站点） */
        int startIdx = -1;
        for (int i = 0; i < G->stationNum; i++) {
            int lineNeighborCount = 0;
            const ENode *e = G->stationList[i].firstEdge;
            while (e) {
                if (e->lineID == line) lineNeighborCount++;
                e = e->next;
            }
            if (lineNeighborCount == 1) {
                startIdx = i;
                break;
            }
        }
        /* 环形线路：找任意一个属于该线路的站点 */
        if (startIdx == -1) {
            for (int i = 0; i < G->stationNum; i++) {
                for (int k = 0; k < G->stationList[i].lineCount; k++) {
                    if (G->stationList[i].lines[k] == line) {
                        startIdx = i;
                        break;
                    }
                }
                if (startIdx != -1) break;
            }
        }
        if (startIdx == -1) {
            printf("  （无站点）\n");
            continue;
        }

        /* 沿该线路的边遍历，输出站点序列 */
        int visitedStations[MAX_VERTEX_NUM] = {0};
        int currIdx = startIdx;
        int stepCount = 0;
        int totalTime = 0;

        while (currIdx != -1 && !visitedStations[currIdx]) {
            visitedStations[currIdx] = 1;
            stepCount++;

            /* 输出站点名称和类型标记 */
            printf("  %2d. %s", stepCount, G->stationList[currIdx].name);
            if (G->stationList[currIdx].isTransfer) {
                printf(" [换乘站]");
            }
            printf("\n");

            /* 找该线路上 currIdx 的下一个未访问邻居 */
            int nextIdx = -1;
            int edgeTime = 0;
            const ENode *e = G->stationList[currIdx].firstEdge;
            while (e) {
                if (e->lineID == line && !visitedStations[e->index]) {
                    nextIdx = e->index;
                    edgeTime = e->runTime;
                    break;
                }
                e = e->next;
            }

            if (nextIdx != -1) {
                printf("       ↓ %d分钟\n", edgeTime);
                totalTime += edgeTime;
            }
            currIdx = nextIdx;
        }
        printf("  共 %d 站，全程 %d 分钟\n", stepCount, totalTime);
    }
    printf("\n==================================\n");
}

/* ================================================================
 * 函数：GraphStatistics 【新增优化】
 * 功能：展示地铁线网图统计信息
 * 说明：统计并输出图的基本属性，包括度数分布、密度、孤立站点等
 * ================================================================ */
void GraphStatistics(const MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n[提示] 地铁线网图为空，请先选择「1」创建图！\n");
        return;
    }

    int n = G->stationNum;
    int degree[MAX_VERTEX_NUM];
    int totalEdges = 0;
    int maxDegree = 0, minDegree = MAX_VERTEX_NUM;
    int maxDegIdx = 0, minDegIdx = 0;

    /* 计算每个站点的度（邻接边数） */
    for (int i = 0; i < n; i++) {
        degree[i] = 0;
        const ENode *e = G->stationList[i].firstEdge;
        while (e) {
            degree[i]++;
            e = e->next;
        }
        totalEdges += degree[i];

        /* 追踪最大/最小度 */
        if (degree[i] > maxDegree) {
            maxDegree = degree[i];
            maxDegIdx = i;
        }
        if (degree[i] < minDegree) {
            minDegree = degree[i];
            minDegIdx = i;
        }
    }
    totalEdges /= 2; /* 无向图每条边算了两次 */

    /* 图密度 = 2*E / (V*(V-1)) */
    double density = (n > 1) ? (2.0 * totalEdges) / (n * (n - 1)) : 0.0;

    printf("\n========== 地铁线网统计信息 ==========\n");
    printf("  站点总数    ：%d\n", n);
    printf("  线路总数    ：%d\n", G->lineNum);
    printf("  换乘站数    ：%d\n", G->transferNum);
    printf("  边总数      ：%d\n", totalEdges);
    printf("  平均度数    ：%.2f\n", (n > 0) ? (2.0 * totalEdges) / n : 0.0);
    printf("  图密度      ：%.4f\n", density);
    printf("  最大度数    ：%d（站点：%s）\n",
           maxDegree, G->stationList[maxDegIdx].name);
    printf("  最小度数    ：%d（站点：%s）\n",
           minDegree, G->stationList[minDegIdx].name);

    /* 度数分布 */
    printf("\n  度数分布：\n");
    int dist[10] = {0};
    for (int i = 0; i < n; i++) {
        if (degree[i] < 10) dist[degree[i]]++;
    }
    for (int d = 1; d < 10; d++) {
        if (dist[d] > 0) {
            printf("    度=%d：%d 个站点\n", d, dist[d]);
        }
    }

    /* 孤立站点检查 */
    int isolatedCount = 0;
    for (int i = 0; i < n; i++) {
        if (degree[i] == 0) {
            if (isolatedCount == 0) {
                printf("\n  ⚠ 孤立站点（无连接）：\n");
            }
            printf("    %s\n", G->stationList[i].name);
            isolatedCount++;
        }
    }
    if (isolatedCount == 0) {
        printf("\n  ✓ 无孤立站点\n");
    }

    printf("======================================\n");
}

/* ================================================================
 * 函数：DestroyGraph
 * 功能：销毁图，释放所有动态分配的内存
 * 说明：遍历每个站点的邻接表，逐个释放边结点
 * ================================================================ */
void DestroyGraph(MGraph *G) {
    for (int i = 0; i < G->stationNum; i++) {
        ENode *e = G->stationList[i].firstEdge;
        while (e) {
            ENode *tmp = e;
            e = e->next;
            free(tmp);
        }
        G->stationList[i].firstEdge = NULL;
    }
    G->stationNum = 0;
    G->lineNum = 0;
    G->transferNum = 0;
}