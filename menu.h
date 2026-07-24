/**
 * @file    menu.h
 * @brief   菜单交互模块接口
 * @details 声明主菜单显示和用户交互循环函数
 */

#ifndef MENU_H
#define MENU_H

#include "graph.h"

void ShowMenu(void);
void MainLoop(MGraph *G);

#endif /* MENU_H */