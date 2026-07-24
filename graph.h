/**
 * @file    graph.h
 * @brief   地铁线网图数据结构定义与基本操作接口
 * @details 定义邻接表存储的图结构，包括边结点、顶点结点和线网图类型，
 *          以及图的创建、展示、查找、销毁、线路详情、统计信息等函数声明
 */

#ifndef GRAPH_H
#define GRAPH_H

#include "global.h"

/* ========== 边结点（邻接表结点） ========== */
typedef struct ENode {
    int index;                  /* 邻接顶点在 stationList 数组中的索引 */
    int runTime;                /* 两站之间的运行时间（分钟），即边的权值 */
    int lineID;                 /* 该边所属的地铁线路编号（0-based） */
    struct ENode *next;         /* 指向下一条邻接边的指针 */
} ENode;

/* ========== 顶点结点（站点） ========== */
typedef struct VNode {
    char name[MAX_NAME_LEN];    /* 站点名称字符串 */
    int isTransfer;             /* 是否为换乘站：1=是，0=否 */
    int lines[MAX_LINE_NUM];    /* 该站点经过的线路编号数组 */
    int lineCount;              /* 该站点经过的线路数量 */
    ENode *firstEdge;           /* 指向第一条邻接边的指针（邻接表头） */
} VNode;

/* ========== 地铁线网图（邻接表存储） ========== */
typedef struct {
    VNode stationList[MAX_VERTEX_NUM];  /* 顶点数组，存储所有站点 */
    int stationNum;                     /* 当前图中的站点总数 */
    int lineNum;                        /* 当前图中的地铁线路总数 */
    int transferNum;                    /* 当前图中的换乘站总数 */
} MGraph;

/* ========== 图基本操作函数声明 ========== */

void InitGraph(MGraph *G);
int  LocateVertex(MGraph *G, const char *name);
void CreateGraph(MGraph *G);
void ShowGraph(MGraph *G);
void ShowStations(MGraph *G);
void DestroyGraph(MGraph *G);

/* ========== 优化新增：线路详情与统计信息 ========== */

/**
 * @brief 逐条线路展示地铁线路详情
 * @param G 指向地铁线网图的指针
 * @details 遍历每条线路，按顺序列出该线路经过的所有站点名称、
 *          运行时间及换乘站标记，帮助用户直观了解线路走向
 */
void ShowLineInfo(const MGraph *G);

/**
 * @brief 展示地铁线网图统计信息
 * @param G 指向地铁线网图的指针
 * @details 统计并输出：站点总数、线路总数、换乘站数、边总数、
 *          平均度数、图密度、最大/最小度数站点、孤立站点检测
 */
void GraphStatistics(const MGraph *G);

#endif /* GRAPH_H */