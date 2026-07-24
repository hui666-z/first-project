/**
 * @file    global.h
 * @brief   全局常量与数据类型定义
 * @details 定义地铁换乘导航系统中使用的所有全局常量、宏和通用头文件
 */

#ifndef GLOBAL_H
#define GLOBAL_H

/* ========== 标准库头文件 ========== */
#include <stdio.h>      /* 标准输入输出：printf, scanf, fgets, fopen 等 */
#include <stdlib.h>     /* 标准库函数：malloc, free, qsort, system 等 */
#include <string.h>     /* 字符串处理：strcmp, strcpy, strlen, strtok 等 */
#include <limits.h>     /* 整数类型限制：INT_MAX 等 */

/* ========== 全局常量定义 ========== */

/* 无穷大常量，用于邻接矩阵中表示两个站点之间没有直接连通 */
#define INF             32767

/* 地铁线网中允许的最大站点数量 */
#define MAX_VERTEX_NUM  50

/* 地铁线网中允许的最大线路数量 */
#define MAX_LINE_NUM    10

/* 站点名称字符串的最大长度（含结束符） */
#define MAX_NAME_LEN    20

/* 换乘惩罚时间（分钟）
 * 当 Dijkstra 算法路径经过换乘站时，额外增加此惩罚值，
 * 使算法在"最短用时"和"最少换乘"之间取得平衡 */
#define TRANSFER_PENALTY 5

#endif /* GLOBAL_H */