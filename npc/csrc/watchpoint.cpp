#include "sdb.h"
#include <assert.h>
#include <string.h>

#define NR_WP 32

struct WP {
    int   NO;
    WP   *next;
    char  expr[128];
    word_t old_val;
};

static WP  wp_pool[NR_WP] = {};
static WP *head           = nullptr;
static WP *free_          = nullptr;

void init_wp_pool() {
    for (int i = 0; i < NR_WP; i++) {
        wp_pool[i].NO      = i;
        wp_pool[i].next    = (i == NR_WP - 1) ? nullptr : &wp_pool[i + 1];
        wp_pool[i].expr[0] = '\0';
        wp_pool[i].old_val = 0;
    }
    head  = nullptr;
    free_ = wp_pool;
}

static WP *new_wp() {
    assert(free_ != nullptr && "No free watchpoint");
    WP *wp  = free_;
    free_   = free_->next;
    wp->next = head;
    head    = wp;
    return wp;
}

static void free_wp(WP *wp) {
    assert(wp != nullptr);
    if (head == wp) {
        head = wp->next;
    } else {
        WP *prev = head;
        while (prev != nullptr && prev->next != wp) {
            prev = prev->next;
        }
        assert(prev != nullptr && "Watchpoint not in active list");
        prev->next = wp->next;
    }
    wp->next = free_;
    free_    = wp;
}

void wp_watch(const char *expr_str) {
    bool   success  = false;
    word_t init_val = expr((char *)expr_str, &success);
    if (!success) {
        printf("Error: Invalid expression '%s'\n", expr_str);
        return;
    }
    WP *wp = new_wp();
    strncpy(wp->expr, expr_str, sizeof(wp->expr) - 1);
    wp->expr[sizeof(wp->expr) - 1] = '\0';
    wp->old_val = init_val;
    printf("Watchpoint %d: %s (initial = 0x%08x)\n", wp->NO, wp->expr, init_val);
}

void wp_remove(int no) {
    if (no < 0 || no >= NR_WP) {
        printf("Error: Watchpoint number %d out of range (0~%d)\n", no, NR_WP - 1);
        return;
    }
    WP *wp = head;
    while (wp != nullptr && wp->NO != no) {
        wp = wp->next;
    }
    if (wp == nullptr) {
        printf("Error: Watchpoint %d is not active\n", no);
        return;
    }
    free_wp(wp);
    printf("Deleted watchpoint %d: %s\n", no, wp->expr);
}

void wp_display() {
    if (head == nullptr) {
        printf("No active watchpoints\n");
        return;
    }
    printf("%-6s %-12s %s\n", "Num", "Value", "What");
    for (WP *wp = head; wp != nullptr; wp = wp->next) {
        printf("%-6d 0x%08x   %s\n", wp->NO, wp->old_val, wp->expr);
    }
}

bool check_watchpoints() {
    bool triggered = false;
    for (WP *wp = head; wp != nullptr; wp = wp->next) {
        bool   success = false;
        word_t new_val = expr(wp->expr, &success);
        if (!success) {
            printf("Warning: Failed to evaluate watchpoint %d: %s\n", wp->NO, wp->expr);
        } else if (new_val != wp->old_val) {
            printf("\nWatchpoint %d triggered: %s\n", wp->NO, wp->expr);
            printf("Old value = 0x%08x\n", wp->old_val);
            printf("New value = 0x%08x\n", new_val);
            wp->old_val = new_val;
            triggered   = true;
        }
    }
    return triggered;
}
