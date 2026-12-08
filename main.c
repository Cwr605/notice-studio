/*
 * main.c —— 通知公告工作室（控制台版）
 *
 * 功能：发布公告 / 查看全部公告 / 删除公告 / 退出
 * 特点：主菜单循环，输入不合法时给出提示而不崩溃；数据只存在内存里，退出即清空。
 *
 * 编译（MinGW gcc）：
 *     gcc -std=c11 -Wall -Wextra -O2 main.c notice.c -o notice-studio.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "notice.h"

#define LINE_LEN 512   /* 一次读入的最大长度，比正文上限大一些 */

/* 输入遇到文件结束（Ctrl+Z / 管道读完）时置 1，主循环据此安全退出 */
static int g_input_eof = 0;

/* ---------------- 输入相关的小工具 ---------------- */

/* Windows 控制台默认用 GBK，源码是 UTF-8，这里统一切到 UTF-8 防止中文乱码 */
static void setup_console(void)
{
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
}

/*
 * 读入一整行，去掉行尾的换行和回车。
 * 返回读到的字符数；遇到 EOF 返回 -1。
 */
static int read_line(char *buf, int size)
{
    size_t len;

    if (fgets(buf, size, stdin) == NULL) {
        g_input_eof = 1;
        return -1;
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else {
        /* 这一行太长，把剩下的字符丢掉，避免影响下一次输入 */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* 丢弃 */
        }
    }

    /* 兼容 Windows 的 "\r\n" */
    while (len > 0 && (buf[len - 1] == '\r' || buf[len - 1] == '\n')) {
        buf[--len] = '\0';
    }

    return (int)len;
}

/* 打印提示并读一行；返回该行长度，EOF 返回 -1 */
static int prompt_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    fflush(stdout);
    return read_line(buf, size);
}

/* 等待用户按回车，避免输出一闪而过 */
static void wait_enter(void)
{
    char buf[16];
    printf("\n按回车键返回主菜单...");
    fflush(stdout);
    read_line(buf, sizeof(buf));
}

/* ---------------- 三个功能 ---------------- */

static void do_add(void)
{
    char title[TITLE_LEN];
    char content[CONTENT_LEN];
    int  id;

    printf("\n--- 发布新公告 ---\n");

    if (prompt_line("请输入公告标题（直接回车取消）：", title, sizeof(title)) < 0) {
        return;
    }
    if (title[0] == '\0') {
        printf("标题为空，已取消发布。\n");
        return;
    }

    if (prompt_line("请输入公告正文（直接回车取消）：", content, sizeof(content)) < 0) {
        return;
    }
    if (content[0] == '\0') {
        printf("正文为空，已取消发布。\n");
        return;
    }

    id = notice_add(title, content);
    if (id < 0) {
        printf("公告数量已达上限（%d 条），请先删除旧公告。\n", MAX_NOTICES);
        return;
    }

    printf("发布成功！新公告编号为 %d，当前共 %d 条公告。\n", id, notice_count());
}

static void do_list(void)
{
    int i;
    int n = notice_count();

    printf("\n--- 全部公告（共 %d 条）---\n", n);
    if (n == 0) {
        printf("暂无公告，请先发布一条。\n");
        return;
    }

    for (i = 0; i < n; i++) {
        const Notice *p = notice_get(i);
        if (p == NULL) {
            continue;
        }
        printf("[%d] %s\n", p->id, p->title);
        printf("    内容：%s\n", p->content);
    }
}

static void do_delete(void)
{
    char buf[32];
    char *end = NULL;
    long  id;
    int   n = notice_count();
    int   i;

    printf("\n--- 删除公告 ---\n");
    if (n == 0) {
        printf("暂无公告，没有可以删除的内容。\n");
        return;
    }

    printf("当前的公告编号：");
    for (i = 0; i < n; i++) {
        const Notice *p = notice_get(i);
        printf("%d ", p->id);
    }
    printf("\n");

    if (prompt_line("请输入要删除的公告编号（直接回车取消）：", buf, sizeof(buf)) < 0) {
        return;
    }
    if (buf[0] == '\0') {
        printf("已取消删除。\n");
        return;
    }

    id = strtol(buf, &end, 10);
    if (end == buf || *end != '\0' || id <= 0) {
        printf("编号不合法：“%s”，这次操作已取消。\n", buf);
        return;
    }

    if (notice_delete((int)id)) {
        printf("已删除编号为 %ld 的公告，当前还剩 %d 条。\n", id, notice_count());
    } else {
        printf("没有找到编号为 %ld 的公告，请核对后再试。\n", id);
    }
}

/* ---------------- 菜单与主循环 ---------------- */

static void print_menu(void)
{
    printf("\n========== 通知公告工作室 ==========\n");
    printf("  1. 发布公告\n");
    printf("  2. 查看全部公告\n");
    printf("  3. 删除公告\n");
    printf("  0. 退出程序\n");
    printf("====================================\n");
}

/*
 * 读取菜单选项。
 * 返回 1 表示读到合法选项并写入 *choice；
 * 返回 0 表示输入不合法（已给出提示，继续循环）；
 * 返回 -1 表示输入结束，应该退出程序。
 */
static int read_choice(int *choice)
{
    char  buf[32];
    char *end = NULL;
    long  value;

    if (prompt_line("请选择功能（0-3）：", buf, sizeof(buf)) < 0) {
        return -1;
    }
    if (buf[0] == '\0') {
        printf("输入不能为空，请重新选择。\n");
        return 0;
    }

    value = strtol(buf, &end, 10);
    if (end == buf || *end != '\0' || value < 0 || value > 3) {
        printf("无效的选项：“%s”，请输入 0 到 3 之间的数字。\n", buf);
        return 0;
    }

    *choice = (int)value;
    return 1;
}

int main(void)
{
    int running = 1;

    setup_console();
    notice_init();

    printf("欢迎使用通知公告工作室（控制台版）\n");

    while (running) {
        int choice = 0;
        int ret;

        print_menu();
        ret = read_choice(&choice);

        if (ret < 0 || g_input_eof) {
            printf("\n输入已结束，程序退出。\n");
            break;
        }
        if (ret == 0) {
            continue;  /* 选项不合法，重新显示菜单 */
        }

        switch (choice) {
        case 1:
            do_add();
            if (!g_input_eof) {
                wait_enter();
            }
            break;
        case 2:
            do_list();
            if (!g_input_eof) {
                wait_enter();
            }
            break;
        case 3:
            do_delete();
            if (!g_input_eof) {
                wait_enter();
            }
            break;
        case 0:
            running = 0;
            break;
        default:
            /* read_choice 已经拦住了非法选项，这里只是兜底 */
            break;
        }
    }

    printf("感谢使用，再见！\n");
    return 0;
}
