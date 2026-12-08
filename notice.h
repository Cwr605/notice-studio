/*
 * notice.h —— 通知公告工作室 核心数据结构与接口声明
 *
 * 本项目是 C 语言控制台小程序，用来练习结构体、数组、循环、判断和输入输出。
 * 公告数据只保存在内存中，程序退出后清空（第一个版本不做文件保存）。
 */

#ifndef NOTICE_H
#define NOTICE_H

/* 最多可以保存的公告条数 */
#define MAX_NOTICES 100

/* 标题和正文的最大长度（含字符串结尾的 '\0'） */
#define TITLE_LEN 64
#define CONTENT_LEN 256

/* 一条公告 */
typedef struct {
    int  id;                    /* 公告编号，从 1 开始递增 */
    char title[TITLE_LEN];      /* 公告标题 */
    char content[CONTENT_LEN];  /* 公告正文 */
} Notice;

/* 清空所有公告，把编号重置为 1（程序启动时调用一次） */
void notice_init(void);

/*
 * 新增一条公告。
 * 成功返回公告编号（>= 1）；公告已满返回 -1。
 */
int notice_add(const char *title, const char *content);

/* 当前公告条数 */
int notice_count(void);

/*
 * 按存放顺序取第 index 条公告（index 从 0 开始）。
 * 越界返回 NULL。
 */
const Notice *notice_get(int index);

/*
 * 按编号删除公告。
 * 删除成功返回 1，找不到该编号返回 0。
 */
int notice_delete(int id);

#endif /* NOTICE_H */
