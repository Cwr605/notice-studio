/*
 * notice.c —— 公告数据的存放与增删操作
 *
 * 数据用一个定长数组保存，g_count 记录当前有多少条，g_next_id 负责发编号。
 * 这样删除中间某条以后，剩下的公告编号不会乱，界面上的编号也一直唯一。
 */

#include <stdio.h>
#include <string.h>

#include "notice.h"

static Notice g_notices[MAX_NOTICES];  /* 公告数组 */
static int    g_count   = 0;           /* 当前公告条数 */
static int    g_next_id = 1;           /* 下一条公告的编号 */

void notice_init(void)
{
    memset(g_notices, 0, sizeof(g_notices));
    g_count   = 0;
    g_next_id = 1;
}

int notice_add(const char *title, const char *content)
{
    Notice *p;

    if (g_count >= MAX_NOTICES) {
        return -1;  /* 数组满了，不再接收新公告 */
    }

    p = &g_notices[g_count];
    p->id = g_next_id++;

    /* 用 snprintf 限制长度，防止输入过长把数组写坏 */
    snprintf(p->title, sizeof(p->title), "%s", title);
    snprintf(p->content, sizeof(p->content), "%s", content);

    g_count++;
    return p->id;
}

int notice_count(void)
{
    return g_count;
}

const Notice *notice_get(int index)
{
    if (index < 0 || index >= g_count) {
        return NULL;
    }
    return &g_notices[index];
}

int notice_delete(int id)
{
    int i;

    for (i = 0; i < g_count; i++) {
        if (g_notices[i].id == id) {
            /* 后面的公告整体往前挪一位，把空出来的位置盖掉 */
            memmove(&g_notices[i],
                    &g_notices[i + 1],
                    sizeof(Notice) * (size_t)(g_count - i - 1));
            g_count--;
            memset(&g_notices[g_count], 0, sizeof(Notice));
            return 1;
        }
    }

    return 0;  /* 没有这个编号 */
}
