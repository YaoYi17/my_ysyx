#include "sdb.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <cinttypes>

#define NR_WP 32

typedef struct watchpoint {
    int NO;
    struct watchpoint *next;
    char expr[128];
    word_t old_val;
} WP;

static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL;

/* 初始化监视点池 */
void init_wp_pool() {
    int i;
    for (i = 0; i < NR_WP; i++) {
        wp_pool[i].NO = i;
        wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]);
        wp_pool[i].expr[0] = '\0';
        wp_pool[i].old_val = 0;
    }
    head = NULL;
    free_ = wp_pool;
}

/* 分配一个新的监视点 */
static WP *new_wp() {
    assert(free_ != NULL && "No free watch point");
    WP *wp = free_;
    free_ = free_->next;
    wp->next = head;
    head = wp;
    return wp;
}

/* 释放一个监视点 */
static void free_wp(WP *wp) {
    assert(wp != NULL);
    if (head == wp) {
        head = wp->next;
    } else {
        WP *prev = head;
        while (prev != NULL && prev->next != wp) {
            prev = prev->next;
        }
        assert(prev != NULL && "Watch point not in use list");
        prev->next = wp->next;
    }
    wp->next = free_;
    free_ = wp;
}

/* 添加新的监视点 */
void wp_watch(const char *expr_str) {
    bool success;
    word_t init_val = expr((char *)expr_str, &success);
    if (!success) {
        printf("Error: Invalid expression '%s'\n", expr_str);
        return;
    }
    WP *wp = new_wp();
    strncpy(wp->expr, expr_str, sizeof(wp->expr) - 1);
    wp->expr[sizeof(wp->expr) - 1] = '\0';
    wp->old_val = init_val;
    printf("Watchpoint %d: %s\n", wp->NO, expr_str);
}

/* 删除指定编号的监视点 */
void wp_remove(int no) {
    if (no < 0 || no >= NR_WP) {
        printf("Error: Watchpoint number %d is invalid (range 0~%d)\n", no, NR_WP - 1);
        return;
    }
    WP *wp = head;
    while (wp != NULL && wp->NO != no) {
        wp = wp->next;
    }
    if (wp == NULL) {
        printf("Error: Watchpoint %d does not exist\n", no);
        return;
    }
    free_wp(wp);
    printf("Delete watchpoint %d: %s\n", no, wp->expr);
}

/* 显示所有活动的监视点 */
void wp_display(void) {
    if (head == NULL) {
        printf("No active watchpoints\n");
        return;
    }
    printf("%-8s%s\n", "Num", "What");
    WP *wp = head;
    while (wp != NULL) {
        printf("%-8d%s\n", wp->NO, wp->expr);
        wp = wp->next;
    }
}

/* 检查是否有监视点被触发 */
bool check_watchpoints(void) {
    bool triggered = false;
    WP *wp = head;
    while (wp != NULL) {
        bool success;
        word_t new_val = expr(wp->expr, &success);
        if (!success) {
            printf("Warning: Failed to evaluate watchpoint %d: %s\n", wp->NO, wp->expr);
        } else if (new_val != wp->old_val) {
            printf("\nWatchpoint %d triggered\n", wp->NO);
            printf("Expression: %s\n", wp->expr);
            printf("Old value: 0x%" PRIX32 "\n", wp->old_val);
            printf("New value: 0x%" PRIx32 "\n", new_val);
            wp->old_val = new_val;
            triggered = true;
        }
        wp = wp->next;
    }
    return triggered;
}