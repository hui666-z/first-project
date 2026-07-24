/**
 * @file    menu.c
 * @brief   菜单交互模块实现
 * @details 实现系统主菜单显示、用户输入处理、功能分发，
 *          所有输入均使用 utils.h 中的安全读取函数，
 *          所有站点名等关键输入使用 SafeReadLineNonEmpty 拒绝空输入，
 *          所有暂停等待使用 SafePause 替代 getchar 避免残留污染
 */

#include "menu.h"
#include "metro.h"
#include "fileio.h"
#include "utils.h"      /* SafeReadLine, SafeReadLineNonEmpty, SafePause 等 */

/* ================================================================
 * 函数：ShowMenu
 * 功能：显示系统主菜单
 * 说明：按功能分组显示，共 17 个功能选项
 * ================================================================ */
void ShowMenu(void) {
    printf("\n");
    printf("=========================================\n");
    printf("   欢迎使用城市地铁换乘导航系统 v2.0\n");
    printf("=========================================\n");
    printf("  [图操作]\n");
    printf("   1. 创建地铁线网图\n");
    printf("   2. 展示邻接矩阵\n");
    printf("   3. 展示站点信息\n");
    printf("   4. 展示线路详情\n");
    printf("   5. 图统计信息\n");
    printf("  [遍历与分析]\n");
    printf("   6. DFS 遍历\n");
    printf("   7. 连通性检测\n");
    printf("  [最短路径]\n");
    printf("   8. Dijkstra 最短路径\n");
    printf("   9. Dijkstra 堆优化版\n");
    printf("  10. 双向Dijkstra\n");
    printf("  11. 最少换乘推荐\n");
    printf("  [全源最短路径]\n");
    printf("  12. Floyd 全源矩阵\n");
    printf("  13. Floyd 路径查询\n");
    printf("  [扩展规划]\n");
    printf("  14. Prim 最小生成树\n");
    printf("  15. Kruskal 最小生成树\n");
    printf("  [数据管理]\n");
    printf("  16. 保存到文件\n");
    printf("  17. 从文件加载\n");
    printf("  [系统]\n");
    printf("   0. 退出系统\n");
    printf("=========================================\n");
    printf("请输入选项编号：");
    fflush(stdout);  /* 确保提示立即显示，不因缓冲区延迟 */
}

/* ================================================================
 * 函数：MainLoop
 * 功能：主交互循环
 * 说明：所有站点名输入使用 SafeReadLineNonEmpty 拒绝空输入；
 *       所有暂停等待使用 SafePause 替代 getchar，避免残留字符
 *       污染后续 SafeReadLine 的读取
 * ================================================================ */
void MainLoop(MGraph *G) {
    char startName[MAX_NAME_LEN], endName[MAX_NAME_LEN];
    char buf[100];

    while (1) {
        ShowMenu();

        /* 使用 SafeReadLine 安全读取菜单选项 */
        if (SafeReadLine(buf, sizeof(buf)) == NULL) break;
        if (buf[0] == '\0') continue; /* 空行重试，重新显示菜单 */

        int choice;
        if (sscanf(buf, "%d", &choice) != 1) {
            printf("\n[错误] 请输入数字！\n");
            SafePause();  /* 使用 SafePause 替代 getchar */
            continue;
        }

        switch (choice) {
            case 0:
                printf("\n感谢使用城市地铁换乘导航系统，再见！\n");
                DestroyGraph(G);
                return;

            /* ── 图操作 ── */
            case 1: CreateGraph(G); break;
            case 2: ShowGraph(G); break;
            case 3: ShowStations(G); break;
            case 4: ShowLineInfo(G); break;
            case 5: GraphStatistics(G); break;

            /* ── 遍历与分析 ── */
            case 6: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起始站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (!canceled) MetroTraverse(G, startName);
                break;
            }
            case 7: ConnectivityCheck(G); break;

            /* ── 最短路径 ── */
            case 8: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (canceled) break;
                while (1) {
                    printf("请输入终点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(endName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(endName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (endName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, endName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", endName);
                }
                if (!canceled) DijkstraShortestPath(G, startName, endName, 1);
                break;
            }
            case 9: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (canceled) break;
                while (1) {
                    printf("请输入终点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(endName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(endName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (endName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, endName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", endName);
                }
                if (!canceled) DijkstraHeap(G, startName, endName, 1);
                break;
            }
            case 10: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (canceled) break;
                while (1) {
                    printf("请输入终点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(endName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(endName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (endName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, endName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", endName);
                }
                if (!canceled) BiDijkstra(G, startName, endName, 1);
                break;
            }
            case 11: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (canceled) break;
                while (1) {
                    printf("请输入终点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(endName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(endName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (endName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, endName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", endName);
                }
                if (!canceled) MinTransferPath(G, startName, endName);
                break;
            }

            /* ── 全源最短路径 ── */
            case 12: FloydAllPairs(G); break;
            case 13: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (canceled) break;
                while (1) {
                    printf("请输入终点站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(endName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(endName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (endName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, endName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", endName);
                }
                if (!canceled) FloydQuery(G, startName, endName);
                break;
            }

            /* ── 扩展规划 ── */
            case 14: {
                int canceled = 0;
                if (G->stationNum == 0) {
                    printf("\n[提示] 请先选择「1」创建地铁线网图！\n"); break;
                }
                while (1) {
                    printf("请输入起始站点名称（输入 back 返回菜单）：");
                    fflush(stdout);
                    if (SafeReadLine(startName, MAX_NAME_LEN) == NULL) break;
                    if (strcmp(startName, "back") == 0)
                        { printf("  → 返回主菜单\n"); canceled = 1; break; }
                    if (startName[0] == '\0')
                        { printf("  [错误] 站点名称不能为空\n"); continue; }
                    if (LocateVertex(G, startName) != -1) break;
                    printf("  [错误] 站点【%s】不存在，请重新输入\n", startName);
                }
                if (!canceled) PrimMST(G, startName);
                break;
            }
            case 15: KruskalMST(G); break;

            /* ── 数据管理 ── */
            case 16: SaveGraphToFile(G); break;
            case 17: LoadGraphFromFile(G); break;

            default:
                printf("\n[错误] 无效选项（0-17），请重新输入！\n");
                break;
        }

        /* 暂停等用户查看结果
         * 使用 SafePause 替代 getchar()：
         * SafePause 读取整行输入，彻底清空缓冲区，
         * 不会像 getchar 那样只读一个字符导致残留字符污染后续输入 */
        if (choice >= 1 && choice <= 17) {
            SafePause();
        }
    }
}