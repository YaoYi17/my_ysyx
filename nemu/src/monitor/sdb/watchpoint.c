/***************************************************************************************
 * Copyright (c) 2014-2024 Zihao Yu, Nanjing University
 *
 * NEMU is licensed under Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan PSL v2.
 * You may obtain a copy of Mulan PSL v2 at:
 *          http://license.coscl.org.cn/MulanPSL2
 *
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
 * EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
 * MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 *
 * See the Mulan PSL v2 for more details.
 ***************************************************************************************/

#include "sdb.h"
#include <inttypes.h>
#define NR_WP 32

typedef struct watchpoint
{
  int NO;
  struct watchpoint *next;// 指向下一个监视点的指针，形成链表

  /* TODO: Add more members if necessary */
  char expr[128];
  word_t old_val;

} WP;

static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL;// head指向正在使用的监视点链表头，free_指向空闲监视点链表头
/* 初始化监视点池 */
void init_wp_pool()
{
  int i;
  for (i = 0; i < NR_WP; i++)
  {
    wp_pool[i].NO = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]);
    wp_pool[i].expr[0] = '\0';
    wp_pool[i].old_val = 0;
  }

  head = NULL;// 使用中的监视点链表初始为空
  free_ = wp_pool;
}

/* TODO: Implement the functionality of watchpoint */
static WP *new_wp()//分配一个新的监视点
{
  assert(free_ != NULL && "No free watch point");
  WP *wp = free_;
  free_ = free_->next;
  wp->next = head;
  head = wp;
  return wp;
}
static void free_wp(WP *wp)//释放一个监视点
{
  assert(wp != NULL);
  if (head == wp)
  {
    head = wp->next;
  }
  else
  {
    WP *prev = head;// 查找要释放节点的前驱节点
    while (prev != NULL && prev->next != wp)
    {
      prev = prev->next;
    }
    assert(prev != NULL && "Watch point not in use list");
    prev->next = wp->next;
  }
  wp->next = free_;
  free_ = wp;
}
void wp_watch(const char *expr_str)//添加新的监视点
{
  bool success;
  word_t init_val = expr((char *)expr_str, &success);
  if (!success)
  {
    printf("Error: Invalid expression '%s'\n", expr_str);
    return;
  }
  WP *wp = new_wp();
  strncpy(wp->expr, expr_str, sizeof(wp->expr) - 1);
  wp->expr[sizeof(wp->expr) - 1] = '\0';
  wp->old_val = init_val;
  printf("Watchpoint %d: %s\n", wp->NO, expr_str);
}
void wp_remove(int no)
{
  if (no < 0 || no >= NR_WP)
  {
    printf("Error: Watchpoint number %d is invalid(range 0~%d)\n", no, NR_WP - 1);
    return;
  }
  WP *wp = head;
  while (wp != NULL && wp->NO != no)
  {
    wp = wp->next;
  }
  if (wp == NULL)
  {
    printf("Error: Watchpoint %d does not exist\n", no);
    return;
  }
  free_wp(wp);
  printf("Delete watchpoint %d: %s\n", no, wp->expr);
}
void wp_display(void)
{
  if (head == NULL)
  {
    printf("No active watchpoints\n");
    return;
  }
  printf("%-8s%s\n", "Num", "What");
  WP *wp = head;
  while (wp != NULL)
  {
    printf("%-8d%s\n", wp->NO, wp->expr);
    wp = wp->next;
  }
}
bool check_watchpoints(void)
{
  bool triggered = false;
  WP *wp = head;
  while (wp != NULL)
  {
    bool success;
    word_t new_val = expr(wp->expr, &success);
    if (!success)
    {
      printf("Warning: Failed to evaluate watchpoint %d: %s\n", wp->NO, wp->expr);
    }
    else if (new_val != wp->old_val)
    {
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
void wp_difftest()
{
  //printf("Debug: wp_difftest called, head=%p\n", head); // 调试输出
  bool has_triggered = false;
  WP *h = head;

  while (h != NULL)
  {
    bool success;
    word_t new_val = expr(h->expr, &success);
    //printf("Debug: Checking watchpoint %d (%s), old=0x%x, new=0x%x, success=%d\n", h->NO, h->expr, h->old_val, new_val, success); // 调试输出
    
    if (!success)
    {
      printf("Warning: Failed to evaluate watchpoint %d: %s\n", h->NO, h->expr);
      h = h->next;
      continue;
    }
    if (h->old_val != new_val)
    {
      printf("\n[Watchpoint %d Triggered]\n", h->NO);
      printf("Expression:%s\n", h->expr);
      printf("Old value (decimal): %" PRIu32 "(hex: 0x%" PRIx32 ")\n", h->old_val, h->old_val);
      printf("New value (decimal): %" PRIu32 "(hex:0x%" PRIx32 ")\n", new_val, new_val);
      h->old_val = new_val;
      has_triggered = true;
    }
    h = h->next;
  }
  if (has_triggered)
  {
    //printf("Debug: Watchpoint triggered, setting NEMU_STOP\n"); // 调试输出
    nemu_state.state = NEMU_STOP; // 如果有监视点触发，则停止程序执行
  }
  //printf("Debug: wp_difftest finished, has_triggered=%d\n", has_triggered); // 调试输出
}