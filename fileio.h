/**
 * @file    fileio.h
 * @brief   文件读写模块接口
 * @details 声明地铁线网数据的保存和加载函数
 */

#ifndef FILEIO_H
#define FILEIO_H

#include "graph.h"

/**
 * @brief 将地铁线网数据保存到文件
 * @param G 指向地铁线网图的指针
 * @details 将站点信息、线路信息、边信息以结构化文本格式写入文件；
 *          文件格式：站点数 线路数 / 站点名 isTransfer lineCount lines... / 边数 / u v time lineID
 */
void SaveGraphToFile(MGraph *G);

/**
 * @brief 从文件加载地铁线网数据
 * @param G 指向地铁线网图的指针
 * @details 从结构化文本文件中读取站点和边信息，重建邻接表；
 *          加载前会先销毁旧图
 */
void LoadGraphFromFile(MGraph *G);

#endif /* FILEIO_H */