/**
 * @file    metro.h
 * @brief   地铁换乘导航算法模块接口
 * @details 声明所有与地铁线路分析相关的算法函数，
 *          包括 DFS 遍历、Dijkstra 最短路径（含堆优化与双向搜索）、
 *          Floyd 全源最短路径、Prim 和 Kruskal 最小生成树等
 */

#ifndef METRO_H
#define METRO_H

#include "graph.h"

/* ========== DFS 深度优先遍历 ========== */

void MetroTraverse(MGraph *G, const char *startName);
void ConnectivityCheck(MGraph *G);

/* ========== Dijkstra 最短路径算法 ========== */

/**
 * @brief Dijkstra最短路径（线性扫描版，O(n²)）
 * @param G           地铁线网图
 * @param startName   起点站点名称
 * @param endName     终点站点名称
 * @param penaltyMode 换乘惩罚模式：0=不启用，1=启用 TRANSFER_PENALTY
 * @details 经典实现，适合小规模图（n≤50），代码简洁易理解
 */
void DijkstraShortestPath(MGraph *G, const char *startName,
                          const char *endName, int penaltyMode);

/**
 * @brief Dijkstra最短路径（堆优化版，O((V+E)logV)）【新增优化】
 * @param G           地铁线网图
 * @param startName   起点站点名称
 * @param endName     终点站点名称
 * @param penaltyMode 换乘惩罚模式
 * @details 使用二叉最小堆作为优先队列，在稀疏大图上性能显著优于线性扫描版；
 *          当 V>30 时推荐使用此版本
 */
void DijkstraHeap(MGraph *G, const char *startName,
                  const char *endName, int penaltyMode);

/**
 * @brief 双向Dijkstra最短路径（O(2*(V/2+E/2)log(V/2))）【新增优化】
 * @param G           地铁线网图
 * @param startName   起点站点名称
 * @param endName     终点站点名称
 * @param penaltyMode 换乘惩罚模式
 * @details 同时从起点和终点向对方搜索，在中间相遇时停止；
 *          搜索空间约为单向Dijkstra的一半，点对点查询效率更高
 */
void BiDijkstra(MGraph *G, const char *startName,
                const char *endName, int penaltyMode);

void MinTransferPath(MGraph *G, const char *startName, const char *endName);

/* ========== Floyd 全源最短路径算法 ========== */

void FloydAllPairs(MGraph *G);
void FloydQuery(MGraph *G, const char *startName, const char *endName);

/* ========== 最小生成树算法 ========== */

void PrimMST(MGraph *G, const char *startName);
void KruskalMST(MGraph *G);

/* ========== 辅助函数 ========== */

void PrintPath(MGraph *G, int path[], int start, int end);

#endif /* METRO_H */