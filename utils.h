/**
 * @file    utils.h
 * @brief   公共工具函数接口
 * @details 提供安全输入读取、暂停等待等跨模块共享的辅助函数
 */

#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <string.h>

/**
 * @brief 安全读取一行字符串（允许空行）
 * @param buf  输出缓冲区
 * @param size 缓冲区大小
 * @return 成功返回 buf，EOF 返回 NULL
 * @details fgets 封装，自动去换行符，超长时清空缓冲区；允许空输入
 */
char *SafeReadLine(char *buf, int size);

/**
 * @brief 安全读取一行非空字符串（拒绝空行）【新增】
 * @param buf     输出缓冲区
 * @param size    缓冲区大小
 * @param prompt  重试提示（如 "站点名称"），用于错误消息
 * @return 成功返回 buf，EOF 返回 NULL
 * @details 循环读取直到用户输入非空内容，空行时提示"不能为空"并重试
 */
char *SafeReadLineNonEmpty(char *buf, int size, const char *prompt);

/**
 * @brief 安全读取一个整数（带重试和错误提示）
 * @param prompt 提示信息（可为空字符串 ""）
 * @param pValue 输出参数，存放读取的整数
 * @return 0=成功，-1=EOF，-2=用户输入 back 要求返回上一步
 * @details 输入 "back" 可返回上一步，空行和非数字均提示重试
 */
int SafeReadInt(const char *prompt, int *pValue);

/**
 * @brief 安全读取两个整数（带重试和错误提示）
 * @param prompt 提示信息
 * @param pA    输出参数1
 * @param pB    输出参数2
 * @return 0=成功，-1=EOF，-2=用户输入 back 要求返回上一步
 * @details 输入 "back" 可返回上一步，空行和格式错误均提示重试
 */
int SafeReadTwoInt(const char *prompt, int *pA, int *pB);

/**
 * @brief 暂停等待用户按回车继续【新增】
 * @details 使用 SafeReadLine 读取一整行（而非 getchar 读取单字符），
 *          彻底避免残留字符污染后续输入的问题
 */
void SafePause(void);

#endif /* UTILS_H */