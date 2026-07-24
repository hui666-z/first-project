/**
 * @file    metro.c
 * @brief   地铁换乘导航算法实现
 * @details 实现 DFS 深度优先遍历、Dijkstra 最短路径（线性扫描+堆优化+双向）、
 *          Floyd 全源最短路径、Prim 和 Kruskal 最小生成树等核心算法
 */

#include "metro.h"
#include "utils.h"      /* SafeReadInt 等公共工具函数 */
#include <stdlib.h>     /* malloc, free */

/* ================================================================
 * 函数：PrintPath
 * 功能：递归输出从起点到终点的完整路径
 * 说明：从终点递归回溯到起点，换乘站后标注 "*"
 * ================================================================ */
void PrintPath(MGraph *G, int path[], int start, int end) {
    if (start == end) {
        printf("%s", G->stationList[start].name);
        return;
    }
    if (path[end] == -1) {
        printf("无路径");
        return;
    }
    PrintPath(G, path, start, path[end]);
    printf(" -> %s", G->stationList[end].name);
    if (G->stationList[end].isTransfer) printf("*");
}

/* ================================================================
 * 函数：DFS（静态辅助函数）
 * 功能：深度优先遍历递归核心
 * 说明：递归访问 v，再遍历 v 的所有未访问邻接点
 * ================================================================ */
static void DFS(MGraph *G, int v, int visited[], int path[], int *pathLen) {
    visited[v] = 1;
    path[(*pathLen)++] = v;
    const ENode *e = G->stationList[v].firstEdge;
    while (e) {
        if (!visited[e->index]) {
            DFS(G, e->index, visited, path, pathLen);
        }
        e = e->next;
    }
}

/* ================================================================
 * 函数：MetroTraverse
 * 功能：从指定站点出发进行 DFS 遍历
 * 说明：调用 DFS 递归函数完成遍历，检测不可达站点
 * ================================================================ */
void MetroTraverse(MGraph *G, const char *startName) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空，请先创建图！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    if (start == -1) {
        printf("\n站点【%s】不存在！\n", startName);
        return;
    }

    int visited[MAX_VERTEX_NUM] = {0};
    int path[MAX_VERTEX_NUM];
    int pathLen = 0;

    printf("\n========== 地铁线路遍历（DFS） ==========\n");
    printf("从【%s】出发的遍历序列：\n", G->stationList[start].name);
    DFS(G, start, visited, path, &pathLen);

    for (int i = 0; i < pathLen; i++) {
        if (i > 0) printf(" -> ");
        printf("%s", G->stationList[path[i]].name);
        if (G->stationList[path[i]].isTransfer) printf("*");
    }
    printf("\n");

    int unvisited = 0;
    for (int i = 0; i < G->stationNum; i++) {
        if (!visited[i]) {
            if (!unvisited) {
                printf("\n以下站点无法从【%s】到达：\n",
                       G->stationList[start].name);
            }
            printf("  %s%s\n", G->stationList[i].name,
                   G->stationList[i].isTransfer ? "*" : "");
            unvisited++;
        }
    }
    if (!unvisited) {
        printf("\n所有站点均可从【%s】到达，线网连通！\n",
               G->stationList[start].name);
    }
    printf("==========================================\n");
}

/* ================================================================
 * 函数：ConnectivityCheck
 * 功能：检测地铁线网的连通性
 * 说明：对每个未访问顶点启动DFS，每启动一次为一个连通分量
 * ================================================================ */
void ConnectivityCheck(MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }

    int visited[MAX_VERTEX_NUM] = {0};
    int componentCount = 0;

    printf("\n========== 线路连通性检测 ==========\n");
    for (int i = 0; i < G->stationNum; i++) {
        if (!visited[i]) {
            componentCount++;
            int path[MAX_VERTEX_NUM];
            int pathLen = 0;
            DFS(G, i, visited, path, &pathLen);

            printf("\n连通分量 %d（%d个站点）：\n", componentCount, pathLen);
            for (int j = 0; j < pathLen; j++) {
                printf("  %s", G->stationList[path[j]].name);
                if (G->stationList[path[j]].isTransfer) printf("*");
                if ((j + 1) % 5 == 0) printf("\n");
            }
            printf("\n");
        }
    }
    if (componentCount == 1) {
        printf("\n结论：地铁线网完全连通，无孤立站点。\n");
    } else {
        printf("\n结论：地铁线网不连通，共有 %d 个连通分量。\n", componentCount);
    }
    printf("========================================\n");
}

/* ================================================================
 * 函数：DijkstraShortestPath
 * 功能：Dijkstra最短路径（线性扫描版，O(n²)）
 * 说明：经典实现，每次线性扫描找最小 dis 顶点
 * ================================================================ */
void DijkstraShortestPath(MGraph *G, const char *startName,
                          const char *endName, int penaltyMode) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    int end = LocateVertex(G, endName);
    if (start == -1) { printf("\n站点【%s】不存在！\n", startName); return; }
    if (end == -1)   { printf("\n站点【%s】不存在！\n", endName);   return; }

    int n = G->stationNum;
    int dis[MAX_VERTEX_NUM];
    int visit[MAX_VERTEX_NUM] = {0};
    int path[MAX_VERTEX_NUM];
    int transferCount[MAX_VERTEX_NUM] = {0};

    for (int i = 0; i < n; i++) {
        dis[i] = INF;
        path[i] = -1;
    }
    dis[start] = 0;

    int penalty = (penaltyMode == 1) ? TRANSFER_PENALTY : 0;

    /* 主循环：每次确定一个顶点的最短路径 */
    for (int i = 0; i < n; i++) {
        /* 线性扫描找最小 dis 顶点 */
        int u = -1, minDis = INF;
        for (int j = 0; j < n; j++) {
            if (!visit[j] && dis[j] < minDis) {
                minDis = dis[j];
                u = j;
            }
        }
        if (u == -1 || u == end) break;
        visit[u] = 1;

        /* 松弛邻接边 */
        const ENode *e = G->stationList[u].firstEdge;
        while (e) {
            int v = e->index;
            if (!visit[v]) {
                int extra = (penaltyMode == 1 && G->stationList[u].isTransfer)
                            ? penalty : 0;
                int newDis = dis[u] + e->runTime + extra;
                if (newDis < dis[v]) {
                    dis[v] = newDis;
                    path[v] = u;
                    transferCount[v] = transferCount[u] +
                        (G->stationList[u].isTransfer ? 1 : 0);
                }
            }
            e = e->next;
        }
    }

    if (dis[end] == INF) {
        printf("\n【%s】到【%s】之间没有可达路径！\n", startName, endName);
        return;
    }

    printf("\n========== 路径规划结果（Dijkstra 线性版）==========\n");
    printf("从【%s】到【%s】：\n", startName, endName);
    printf("最短路径：");
    PrintPath(G, path, start, end);
    printf("\n最短用时：%d分钟\n", dis[end]);
    if (penaltyMode == 1) printf("换乘次数：%d次\n", transferCount[end]);
    printf("==================================================\n");
}

/* ================================================================
 * 二叉最小堆数据结构（用于堆优化 Dijkstra）
 * 堆结点存储 (距离, 顶点索引) 对
 * ================================================================ */
typedef struct {
    int dist;   /* 距离（排序键） */
    int vertex; /* 顶点索引 */
} HeapNode;

/* 堆结构：动态数组 + 当前大小 */
typedef struct {
    HeapNode *data;     /* 堆数据数组 */
    int size;           /* 当前堆大小 */
    int capacity;       /* 堆容量 */
} MinHeap;

/* 创建最小堆 */
static MinHeap *HeapCreate(int capacity) {
    MinHeap *h = (MinHeap *)malloc(sizeof(MinHeap));
    h->data = (HeapNode *)malloc(sizeof(HeapNode) * capacity);
    h->size = 0;
    h->capacity = capacity;
    return h;
}

/* 销毁堆 */
static void HeapDestroy(MinHeap *h) {
    free(h->data);
    free(h);
}

/* 堆是否为空 */
static int HeapEmpty(const MinHeap *h) { return h->size == 0; }

/* 上浮操作：将索引 i 处的结点向上调整 */
static void HeapSiftUp(MinHeap *h, int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (h->data[i].dist >= h->data[parent].dist) break;
        /* 交换 */
        HeapNode tmp = h->data[i];
        h->data[i] = h->data[parent];
        h->data[parent] = tmp;
        i = parent;
    }
}

/* 下沉操作：将索引 i 处的结点向下调整 */
static void HeapSiftDown(MinHeap *h, int i) {
    while (1) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < h->size && h->data[left].dist < h->data[smallest].dist)
            smallest = left;
        if (right < h->size && h->data[right].dist < h->data[smallest].dist)
            smallest = right;
        if (smallest == i) break;
        /* 交换 */
        HeapNode tmp = h->data[i];
        h->data[i] = h->data[smallest];
        h->data[smallest] = tmp;
        i = smallest;
    }
}

/* 插入结点 */
static void HeapPush(MinHeap *h, int dist, int vertex) {
    h->data[h->size].dist = dist;
    h->data[h->size].vertex = vertex;
    HeapSiftUp(h, h->size);
    h->size++;
}

/* 弹出最小结点 */
static HeapNode HeapPop(MinHeap *h) {
    HeapNode top = h->data[0];
    h->size--;
    h->data[0] = h->data[h->size];
    HeapSiftDown(h, 0);
    return top;
}

/* ================================================================
 * 函数：DijkstraHeap 【新增优化】
 * 功能：Dijkstra最短路径（堆优化版，O((V+E)logV)）
 * 说明：使用二叉最小堆作为优先队列，避免每次线性扫描 O(n) 找最小值；
 *       在稀疏大图上性能显著优于线性扫描版
 * ================================================================ */
void DijkstraHeap(MGraph *G, const char *startName,
                  const char *endName, int penaltyMode) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    int end = LocateVertex(G, endName);
    if (start == -1) { printf("\n站点【%s】不存在！\n", startName); return; }
    if (end == -1)   { printf("\n站点【%s】不存在！\n", endName);   return; }

    int n = G->stationNum;
    int dis[MAX_VERTEX_NUM];
    int visit[MAX_VERTEX_NUM] = {0};
    int path[MAX_VERTEX_NUM];
    int transferCount[MAX_VERTEX_NUM] = {0};

    for (int i = 0; i < n; i++) {
        dis[i] = INF;
        path[i] = -1;
    }
    dis[start] = 0;

    int penalty = (penaltyMode == 1) ? TRANSFER_PENALTY : 0;

    /* 创建最小堆，插入起点 */
    MinHeap *heap = HeapCreate(MAX_VERTEX_NUM * 2);
    HeapPush(heap, 0, start);

    while (!HeapEmpty(heap)) {
        /* 弹出距离最小的顶点 */
        HeapNode top = HeapPop(heap);
        int u = top.vertex;

        /* 跳过已处理的顶点（可能有旧记录） */
        if (visit[u]) continue;
        if (u == end) break;
        visit[u] = 1;

        /* 轻柔邻接边 */
        const ENode *e = G->stationList[u].firstEdge;
        while (e) {
            int v = e->index;
            if (!visit[v]) {
                int extra = (penaltyMode == 1 && G->stationList[u].isTransfer)
                            ? penalty : 0;
                int newDis = dis[u] + e->runTime + extra;
                if (newDis < dis[v]) {
                    dis[v] = newDis;
                    path[v] = u;
                    transferCount[v] = transferCount[u] +
                        (G->stationList[u].isTransfer ? 1 : 0);
                    HeapPush(heap, newDis, v);  /* 插入新距离 */
                }
            }
            e = e->next;
        }
    }

    HeapDestroy(heap);

    if (dis[end] == INF) {
        printf("\n【%s】到【%s】之间没有可达路径！\n", startName, endName);
        return;
    }

    printf("\n========== 路径规划结果（Dijkstra 堆优化版）==========\n");
    printf("从【%s】到【%s】：\n", startName, endName);
    printf("最短路径：");
    PrintPath(G, path, start, end);
    printf("\n最短用时：%d分钟\n", dis[end]);
    if (penaltyMode == 1) printf("换乘次数：%d次\n", transferCount[end]);
    printf("======================================================\n");
}

/* ================================================================
 * 函数：BiDijkstra 【新增优化】
 * 功能：双向Dijkstra最短路径
 * 说明：同时从起点向终点、从终点向起点搜索，在中间相遇时停止；
 *       搜索空间约为单向Dijkstra的一半，点对点查询效率更高
 * 算法流程：
 *   1. 维护两个方向的前向disF和反向disR
 *   2. 每轮交替从两个方向扩展一个顶点
 *   3. 当某个顶点在两个方向都被访问过时，检查是否找到最短路径
 *   4. 输出完整路径：正向部分 + 反向部分（倒序）
 * ================================================================ */
void BiDijkstra(MGraph *G, const char *startName,
                const char *endName, int penaltyMode) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    int end = LocateVertex(G, endName);
    if (start == -1) { printf("\n站点【%s】不存在！\n", startName); return; }
    if (end == -1)   { printf("\n站点【%s】不存在！\n", endName);   return; }
    if (start == end) {
        printf("\n起点和终点相同：%s，用时 0 分钟\n", startName);
        return;
    }

    int n = G->stationNum;

    /* 正向搜索：从起点出发 */
    int disF[MAX_VERTEX_NUM];       /* 正向距离 */
    int visitF[MAX_VERTEX_NUM];     /* 正向访问标记 */
    int pathF[MAX_VERTEX_NUM];      /* 正向前驱 */

    /* 反向搜索：从终点出发 */
    int disR[MAX_VERTEX_NUM];       /* 反向距离 */
    int visitR[MAX_VERTEX_NUM];     /* 反向访问标记 */
    int pathR[MAX_VERTEX_NUM];      /* 反向后继（反向搜索中的前驱） */

    for (int i = 0; i < n; i++) {
        disF[i] = disR[i] = INF;
        visitF[i] = visitR[i] = 0;
        pathF[i] = pathR[i] = -1;
    }
    disF[start] = 0;
    disR[end] = 0;

    int penalty = (penaltyMode == 1) ? TRANSFER_PENALTY : 0;

    /* 使用两个堆分别管理正向和反向搜索 */
    MinHeap *heapF = HeapCreate(MAX_VERTEX_NUM * 2);
    MinHeap *heapR = HeapCreate(MAX_VERTEX_NUM * 2);
    HeapPush(heapF, 0, start);
    HeapPush(heapR, 0, end);

    int meetingVertex = -1;     /* 相遇顶点 */
    int bestDist = INF;         /* 当前最优距离 */

    while (!HeapEmpty(heapF) || !HeapEmpty(heapR)) {
        /* 正向搜索一步 */
        if (!HeapEmpty(heapF)) {
            HeapNode top = HeapPop(heapF);
            int u = top.vertex;
            if (!visitF[u] && disF[u] < bestDist) {
                visitF[u] = 1;

                /* 若 u 在反向搜索中已被访问，检查是否找到更优路径 */
                if (visitR[u]) {
                    int total = disF[u] + disR[u];
                    if (total < bestDist) {
                        bestDist = total;
                        meetingVertex = u;
                    }
                }

                /* 松弛正向邻接边 */
                const ENode *e = G->stationList[u].firstEdge;
                while (e) {
                    int v = e->index;
                    if (!visitF[v]) {
                        int extra = (penaltyMode == 1 &&
                                     G->stationList[u].isTransfer) ? penalty : 0;
                        int newDis = disF[u] + e->runTime + extra;
                        if (newDis < disF[v]) {
                            disF[v] = newDis;
                            pathF[v] = u;
                            HeapPush(heapF, newDis, v);
                        }
                    }
                    e = e->next;
                }
            }
        }

        /* 反向搜索一步 */
        if (!HeapEmpty(heapR)) {
            HeapNode top = HeapPop(heapR);
            int u = top.vertex;
            if (!visitR[u] && disR[u] < bestDist) {
                visitR[u] = 1;

                /* 若 u 在正向搜索中已被访问，检查是否找到更优路径 */
                if (visitF[u]) {
                    int total = disF[u] + disR[u];
                    if (total < bestDist) {
                        bestDist = total;
                        meetingVertex = u;
                    }
                }

                /* 松弛反向邻接边（向终点方向搜索） */
                const ENode *e = G->stationList[u].firstEdge;
                while (e) {
                    int v = e->index;
                    if (!visitR[v]) {
                        int extra = (penaltyMode == 1 &&
                                     G->stationList[u].isTransfer) ? penalty : 0;
                        int newDis = disR[u] + e->runTime + extra;
                        if (newDis < disR[v]) {
                            disR[v] = newDis;
                            pathR[v] = u;
                            HeapPush(heapR, newDis, v);
                        }
                    }
                    e = e->next;
                }
            }
        }
    }

    HeapDestroy(heapF);
    HeapDestroy(heapR);

    if (meetingVertex == -1) {
        printf("\n【%s】到【%s】之间没有可达路径！\n", startName, endName);
        return;
    }

    /* 输出路径：正向部分(start→meeting) + 反向部分(meeting→end)倒序 */
    printf("\n========== 路径规划结果（双向Dijkstra）==========\n");
    printf("从【%s】到【%s】：\n", startName, endName);
    printf("最短路径：");

    /* 正向部分：start → meetingVertex，使用递归输出 */
    PrintPath(G, pathF, start, meetingVertex);

    /* 反向部分：meetingVertex → end，需要从 meetingVertex 沿 pathR 走到 end */
    /* 先收集反向路径 */
    int reversePath[MAX_VERTEX_NUM];
    int rLen = 0;
    int curr = meetingVertex;
    while (curr != end && pathR[curr] != -1) {
        curr = pathR[curr];
        reversePath[rLen++] = curr;
    }
    /* 输出反向路径（已经是正向顺序） */
    for (int i = 0; i < rLen; i++) {
        printf(" -> %s", G->stationList[reversePath[i]].name);
        if (G->stationList[reversePath[i]].isTransfer) printf("*");
    }

    printf("\n最短用时：%d分钟\n", bestDist);
    printf("==================================================\n");
}

/* ================================================================
 * 函数：MinTransferPath
 * 功能：最少换乘推荐算法
 * 说明：基于Dijkstra，换乘站惩罚权重设为100，优先减少换乘次数
 * ================================================================ */
void MinTransferPath(MGraph *G, const char *startName, const char *endName) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    int end = LocateVertex(G, endName);
    if (start == -1) { printf("\n站点【%s】不存在！\n", startName); return; }
    if (end == -1)   { printf("\n站点【%s】不存在！\n", endName);   return; }

    int n = G->stationNum;
    int dis[MAX_VERTEX_NUM];
    int visit[MAX_VERTEX_NUM] = {0};
    int path[MAX_VERTEX_NUM];
    int transferCount[MAX_VERTEX_NUM] = {0};

    for (int i = 0; i < n; i++) {
        dis[i] = INF;
        path[i] = -1;
    }
    dis[start] = 0;

    for (int i = 0; i < n; i++) {
        int u = -1, minDis = INF;
        for (int j = 0; j < n; j++) {
            if (!visit[j] && dis[j] < minDis) {
                minDis = dis[j];
                u = j;
            }
        }
        if (u == -1 || u == end) break;
        visit[u] = 1;

        const ENode *e = G->stationList[u].firstEdge;
        while (e) {
            int v = e->index;
            if (!visit[v]) {
                /* 换乘站惩罚极大(100)，优先选择不换乘的路径 */
                int extra = G->stationList[u].isTransfer ? 100 : 0;
                int newDis = dis[u] + e->runTime + extra;
                if (newDis < dis[v]) {
                    dis[v] = newDis;
                    path[v] = u;
                    transferCount[v] = transferCount[u] +
                        (G->stationList[u].isTransfer ? 1 : 0);
                }
            }
            e = e->next;
        }
    }

    if (dis[end] == INF) {
        printf("\n【%s】到【%s】之间没有可达路径！\n", startName, endName);
        return;
    }

    /* 回溯计算实际运行时间（去掉换乘惩罚） */
    int realTime = 0;
    int curr = end;
    while (curr != start && path[curr] != -1) {
        const ENode *e = G->stationList[path[curr]].firstEdge;
        while (e && e->index != curr) e = e->next;
        if (e) realTime += e->runTime;
        curr = path[curr];
    }

    printf("\n========== 最少换乘推荐 ==========\n");
    printf("从【%s】到【%s】：\n", startName, endName);
    printf("推荐路径：");
    PrintPath(G, path, start, end);
    printf("\n换乘次数：%d次\n", transferCount[end]);
    printf("总用时：%d分钟（此方案优先保证换乘次数最少）\n", realTime);
    printf("==================================\n");
}

/* ================================================================
 * 函数：FloydAllPairs
 * 功能：使用 Floyd 算法计算并输出全源最短路径矩阵
 * 说明：三重循环 O(n³)，动态规划思想
 * ================================================================ */
void FloydAllPairs(MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }

    int n = G->stationNum;
    int dis[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
    int path[MAX_VERTEX_NUM][MAX_VERTEX_NUM];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dis[i][j] = (i == j) ? 0 : INF;
            path[i][j] = -1;
        }
    }
    for (int i = 0; i < n; i++) {
        const ENode *e = G->stationList[i].firstEdge;
        while (e) {
            dis[i][e->index] = e->runTime;
            path[i][e->index] = i;
            e = e->next;
        }
    }

    /* Floyd 三重循环核心 */
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dis[i][k] != INF && dis[k][j] != INF &&
                    dis[i][k] + dis[k][j] < dis[i][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                    path[i][j] = path[k][j];
                }

    printf("\n========== 全源最短路径矩阵（Floyd） ==========\n");
    printf("注：- 表示无路径，* 为换乘站\n\n");
    printf("%-12s", "站点");
    for (int i = 0; i < n; i++) printf("%7s", G->stationList[i].name);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%-12s", G->stationList[i].name);
        for (int j = 0; j < n; j++) {
            if (dis[i][j] == INF) printf("%7s", "-");
            else printf("%7d", dis[i][j]);
        }
        printf("\n");
    }
    printf("================================================\n");
}

/* ================================================================
 * 函数：FloydQuery
 * 功能：使用 Floyd 算法查询任意两站间最短路径
 * ================================================================ */
void FloydQuery(MGraph *G, const char *startName, const char *endName) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    int end = LocateVertex(G, endName);
    if (start == -1) { printf("\n站点【%s】不存在！\n", startName); return; }
    if (end == -1)   { printf("\n站点【%s】不存在！\n", endName);   return; }

    int n = G->stationNum;
    int dis[MAX_VERTEX_NUM][MAX_VERTEX_NUM];
    int path[MAX_VERTEX_NUM][MAX_VERTEX_NUM];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dis[i][j] = (i == j) ? 0 : INF, path[i][j] = -1;
    for (int i = 0; i < n; i++) {
        const ENode *e = G->stationList[i].firstEdge;
        while (e) {
            dis[i][e->index] = e->runTime;
            path[i][e->index] = i;
            e = e->next;
        }
    }

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dis[i][k] != INF && dis[k][j] != INF &&
                    dis[i][k] + dis[k][j] < dis[i][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                    path[i][j] = path[k][j];
                }

    if (dis[start][end] == INF) {
        printf("\n【%s】到【%s】之间没有可达路径！\n", startName, endName);
        return;
    }

    int route[MAX_VERTEX_NUM], routeLen = 0;
    int curr = end;
    route[routeLen++] = curr;
    while (curr != start && path[start][curr] != -1) {
        curr = path[start][curr];
        route[routeLen++] = curr;
    }

    printf("\n========== Floyd路径查询 ==========\n");
    printf("从【%s】到【%s】：\n", startName, endName);
    printf("最短路径：");
    for (int i = routeLen - 1; i >= 0; i--) {
        if (i < routeLen - 1) printf(" -> ");
        printf("%s", G->stationList[route[i]].name);
        if (G->stationList[route[i]].isTransfer) printf("*");
    }
    printf("\n最短用时：%d分钟\n", dis[start][end]);
    printf("=================================\n");
}

/* ================================================================
 * 函数：PrimMST
 * 功能：使用 Prim 算法计算地铁线网最低成本连通方案
 * 说明：贪心策略，逐步扩展生成树
 * ================================================================ */
void PrimMST(MGraph *G, const char *startName) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }
    int start = LocateVertex(G, startName);
    if (start == -1) { printf("\n站点【%s】不存在！\n", startName); return; }

    int n = G->stationNum;
    int lowCost[MAX_VERTEX_NUM];
    int adjVex[MAX_VERTEX_NUM];
    int visited[MAX_VERTEX_NUM] = {0};

    for (int i = 0; i < n; i++) { lowCost[i] = INF; adjVex[i] = start; }
    visited[start] = 1;
    const ENode *e = G->stationList[start].firstEdge;
    while (e) { lowCost[e->index] = e->runTime; e = e->next; }

    printf("\n========== 地铁线路最低成本连通方案（Prim算法）==========\n");
    printf("从【%s】开始扩展：\n\n", G->stationList[start].name);

    int totalCost = 0, edgeCount = 0;
    for (int i = 1; i < n; i++) {
        int minCost = INF, k = -1;
        for (int j = 0; j < n; j++)
            if (!visited[j] && lowCost[j] < minCost)
                { minCost = lowCost[j]; k = j; }
        if (k == -1) break;

        edgeCount++;
        totalCost += minCost;
        printf("%d. %s -- %s (%d分钟)\n",
               edgeCount, G->stationList[adjVex[k]].name,
               G->stationList[k].name, minCost);

        visited[k] = 1;
        const ENode *e2 = G->stationList[k].firstEdge;
        while (e2) {
            if (!visited[e2->index] && e2->runTime < lowCost[e2->index]) {
                lowCost[e2->index] = e2->runTime;
                adjVex[e2->index] = k;
            }
            e2 = e2->next;
        }
    }
    printf("\n%d条边，总成本：%d分钟\n", edgeCount, totalCost);
    if (edgeCount < n - 1) printf("警告：线网不连通！\n");
    printf("========================================================\n");
}

/* ================================================================
 * Kruskal 算法辅助结构：边结构体、并查集
 * ================================================================ */
typedef struct { int u, v, weight; } Edge;

static int findParent(int parent[], int x) {
    while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
    return x;
}

static void unionSet(int parent[], int rank[], int x, int y) {
    int rx = findParent(parent, x), ry = findParent(parent, y);
    if (rx == ry) return;
    if (rank[rx] < rank[ry]) parent[rx] = ry;
    else if (rank[rx] > rank[ry]) parent[ry] = rx;
    else { parent[ry] = rx; rank[rx]++; }
}

static int cmpEdge(const void *a, const void *b) {
    return ((Edge *)a)->weight - ((Edge *)b)->weight;
}

/* ================================================================
 * 函数：KruskalMST
 * 功能：使用 Kruskal 算法计算地铁线网最低成本连通方案
 * 说明：边排序 + 并查集判环，适用于稀疏图
 * ================================================================ */
void KruskalMST(MGraph *G) {
    if (G->stationNum == 0) {
        printf("\n地铁线网图为空！\n");
        return;
    }

    int n = G->stationNum;
    Edge edges[MAX_VERTEX_NUM * MAX_VERTEX_NUM];
    int edgeCount = 0;

    for (int i = 0; i < n; i++) {
        const ENode *e = G->stationList[i].firstEdge;
        while (e) {
            if (i < e->index) {
                edges[edgeCount].u = i;
                edges[edgeCount].v = e->index;
                edges[edgeCount].weight = e->runTime;
                edgeCount++;
            }
            e = e->next;
        }
    }

    qsort(edges, edgeCount, sizeof(Edge), cmpEdge);

    int parent[MAX_VERTEX_NUM], rank[MAX_VERTEX_NUM] = {0};
    for (int i = 0; i < n; i++) parent[i] = i;

    printf("\n========== 地铁线路最低成本连通方案（Kruskal算法）==========\n\n");

    int totalCost = 0, mstEdgeCount = 0;
    for (int i = 0; i < edgeCount; i++) {
        int u = edges[i].u, v = edges[i].v;
        if (findParent(parent, u) != findParent(parent, v)) {
            unionSet(parent, rank, u, v);
            mstEdgeCount++;
            totalCost += edges[i].weight;
            printf("%d. %s -- %s (%d分钟)\n",
                   mstEdgeCount, G->stationList[u].name,
                   G->stationList[v].name, edges[i].weight);
        }
    }
    printf("\n%d条边，总成本：%d分钟\n", mstEdgeCount, totalCost);
    if (mstEdgeCount < n - 1) printf("警告：线网不连通！\n");
    printf("==========================================================\n");
}