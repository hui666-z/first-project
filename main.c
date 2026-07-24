/**
 * @file    main.c
 * @brief   程序主入口
 * @details 城市地铁换乘导航系统 v1.0 主程序：
 *          1. 设置 Windows 控制台为 UTF-8 编码（解决中文乱码问题）
 *          2. 初始化地铁线网图
 *          3. 显示系统启动横幅
 *          4. 进入主交互循环
 *
 *          v2.0 新增：堆优化 Dijkstra、双向 Dijkstra、
 *          线路详情展示、图统计信息
 */

#include "menu.h"
#include <windows.h>    /* Windows API：SetConsoleOutputCP, SetConsoleCP */

/**
 * @brief 程序入口函数
 * @return 0 表示正常退出
 */
int main(void) {
    /* ===== 设置控制台编码为 UTF-8 ===== */
    /* 解决 Windows 控制台中文乱码问题的关键步骤。
     * 65001 是 UTF-8 代码页，设置后 printf 和 fgets 均能正确处理中文。 */
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    /* ===== 初始化地铁线网图 ===== */
    MGraph G;
    InitGraph(&G);

    /* ===== 显示系统启动横幅 ===== */
    printf("\n");
    printf("  ╔══════════════════════════════════════╗\n");
    printf("  ║   城市地铁换乘导航系统 v2.0         ║\n");
    printf("  ║   Metro Transfer Navigation System   ║\n");
    printf("  ║                                      ║\n");
    printf("  ║  基于图数据结构的智能出行导航方案    ║\n");
    printf("  ║  算法：DFS | Dijkstra(堆优化/双向)   ║\n");
    printf("  ║        Floyd | Prim | Kruskal        ║\n");
    printf("  ║                                      ║\n");
    printf("  ║  使用说明：                           ║\n");
    printf("  ║  1. 先选择「1」创建地铁线网图         ║\n");
    printf("  ║  2. 换乘站名称后加 * 号标记           ║\n");
    printf("  ║  3. 使用各功能查询路径与规划方案      ║\n");
    printf("  ║  4. 新增：堆优化Dijkstra、双向搜索    ║\n");
    printf("  ║     线路详情、统计信息                ║\n");
    printf("  ╚══════════════════════════════════════╝\n");

    /* ===== 进入主交互循环 ===== */
    MainLoop(&G);

    return 0;
}