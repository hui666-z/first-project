/**
 * @file    utils.c
 * @brief   公共工具函数实现
 * @details 实现安全输入读取、非空校验、暂停等待等辅助函数，
 *          所有输入均使用 fgets+sscanf 方式，避免 scanf 残留问题
 */

#include "utils.h"

/* ================================================================
 * 函数：SafeReadLine
 * 功能：安全读取一行字符串（允许空行）
 * 说明：fgets 封装，自动去换行符，超长时清空缓冲区防止残留
 * ================================================================ */
char *SafeReadLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) return NULL;

    /* 查找并去除末尾换行符 */
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        len--;
    }

    /* 若输入超长（缓冲区满但未遇到换行），清空剩余内容 */
    if (len == size - 1 && buf[len - 1] != '\n') {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* 丢弃缓冲区溢出的字符 */
        }
    }
    return buf;
}

/* ================================================================
 * 函数：SafeReadLineNonEmpty 【新增】
 * 功能：安全读取一行非空字符串
 * 说明：循环读取直到用户输入非空内容；
 *       空行时提示"不能为空，请重新输入"并重试；
 *       解决了用户直接回车导致后续逻辑异常的问题
 * ================================================================ */
char *SafeReadLineNonEmpty(char *buf, int size, const char *prompt) {
    while (1) {
        if (SafeReadLine(buf, size) == NULL) return NULL;
        /* 检查是否为空输入 */
        if (buf[0] != '\0') return buf;
        /* 空行：提示并重试 */
        printf("  [错误] %s不能为空，请重新输入：", prompt);
    }
}

/* ================================================================
 * 函数：SafeReadInt
 * 功能：安全读取一个整数
 * 说明：循环读取直到获得有效整数，非数字输入会提示并重试
 * ================================================================ */
int SafeReadInt(const char *prompt, int *pValue) {
    char buf[100];
    while (1) {
        printf("%s", prompt);
        if (SafeReadLine(buf, sizeof(buf)) == NULL) return -1;
        /* 空行拒绝：给出明确提示后重试 */
        if (buf[0] == '\0') {
            printf("  [错误] 输入不能为空，请输入数字！（输入 back 返回上一步）\n");
            continue;
        }
        /* 输入 back 返回上一步 */
        if (strcmp(buf, "back") == 0) return -2;
        /* 尝试解析整数 */
        if (sscanf(buf, "%d", pValue) == 1) return 0;
        printf("  [错误] 请输入数字！（输入 back 返回上一步）\n");
    }
}

/* ================================================================
 * 函数：SafeReadTwoInt
 * 功能：安全读取两个整数
 * 说明：循环读取直到获得两个有效整数
 * ================================================================ */
int SafeReadTwoInt(const char *prompt, int *pA, int *pB) {
    char buf[100];
    while (1) {
        printf("%s", prompt);
        if (SafeReadLine(buf, sizeof(buf)) == NULL) return -1;
        /* 空行拒绝：给出明确提示后重试 */
        if (buf[0] == '\0') {
            printf("  [错误] 输入不能为空，请输入两个数字（如：25 5）！（输入 back 返回上一步）\n");
            continue;
        }
        /* 输入 back 返回上一步 */
        if (strcmp(buf, "back") == 0) return -2;
        if (sscanf(buf, "%d %d", pA, pB) == 2) return 0;
        printf("  [错误] 请输入两个数字，用空格分隔！（如：25 5）（输入 back 返回上一步）\n");
    }
}

/* ================================================================
 * 函数：SafePause 【新增】
 * 功能：暂停等待用户按回车继续
 * 说明：使用 SafeReadLine 读取一整行，而非 getchar 读单字符
 *       优点：即使缓冲区有残留字符，也会被整行清空，
 *       不会像 getchar 那样只读一个字符导致后续输入错乱
 * ================================================================ */
void SafePause(void) {
    char dummy[10];
    printf("\n按回车键继续...");
    SafeReadLine(dummy, sizeof(dummy)); /* 读取整行（包括残留），直接丢弃 */
}