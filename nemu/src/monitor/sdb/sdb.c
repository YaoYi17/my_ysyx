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

#include <isa.h>
#include <cpu/cpu.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "sdb.h"
#include <memory/vaddr.h>

static int is_batch_mode = false;
uint32_t read_address(char *args){
	uint32_t address;
	address = 0;
	while(('0' <= args[0] && args[0] <= '9') || ('a' <= args[0] && args[0] <= 'f') || ('A' <= args[0] && args[0] <= 'F')){
				if('0' <= args[0] && args[0] <= '9'){ 
          address = (address<<4)+((args[0]-'0'));
        }
				if('a' <= args[0] && args[0] <= 'f'){ 
          address = (address<<4)+((args[0]-'a')+9);
        }
				if('A' <= args[0] && args[0] <= 'F'){ 
          address = (address<<4)+((args[0]-'A')+9);
        }
				++args;
			}
    return address;
}

void init_regex();
void init_wp_pool();

/* We use the `readline' library to provide more flexibility to read from stdin. */
static char* rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline("(nemu) ");

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}


static int cmd_q(char *args) {
  cpu_exec(NEMU_QUIT);
  return -1;
}

static int cmd_help(char *args);

static int cmd_si(char *args){
  uint64_t N = 0;
  if(args == NULL){
    N = 1;
  }
  else{
    int step = sscanf(args,"%lu",&N);
    if (step <= 0){
      printf("Error: Args error in cmd_si\n");
      return 0;
    }
  }
  cpu_exec(N);
  return 0;

};

static int cmd_info(char *args){
  char *arg = strtok(NULL," ");
  if (arg == NULL){
    printf("info r/w\n");
  }else if(strcmp(arg,"r") == 0){
    isa_reg_display();
  }else if(strcmp(arg,"w") == 0){
    wp_display();
  }else{
    printf("Invalid argument for 'info': '%s'\n",arg);
    printf("Valid arguments: 'r','w'\n");
  }
  return 0;
};

static int cmd_x(char* args){
	if(args == NULL) {
    return 0;
  }
	uint32_t num = 0, addr;
	while(args[0] == ' '){
    ++args;	
  }
	while('0' <= args[0] && args[0] <= '9'){
    num = num * 10 + (args[0] - '0');
    args++;
  }
	while(args[0] == ' '){
    ++args; 
  }
	if(args[0] == '0' && args[1] == 'x'){
		args = args + 2;
		addr = read_address(args);

		while(num) {
			printf("address 0x%x:", addr);
			int i;
			for(i = 0;i < 4; i++){
        printf(" 0x%x", vaddr_read(addr + i, 1));
      }
			printf("\n");
			addr += 4;
			--num;
		}
		return 0;
	}else{
		printf("Invalid expression\n");
		return 0;
	}
}

static int cmd_p(char* args){
  bool success;
  word_t expr_result = expr(args, &success);
  if (!success){
    puts("invalid expression");
  } else {
    printf("%u\n",expr_result);
  }
  return 0;
}
static int cmd_w(char* args){
  if(args == NULL){
    printf("w EXPR\n");
    return 0;
  }
  wp_watch(args);
  return 0;
}
static int cmd_d(char* args){
  if (args == NULL){
    printf("d N\n");
    return 0;
  }
  int no = strtol(args, NULL, 10);
  wp_remove(no);
  return 0;
}
static struct {
  const char *name;
  const char *description;
  int (*handler) (char *);
} cmd_table [] = {
  { "help", "Display information about all supported commands", cmd_help },
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },

  /* TODO: Add more commands */
  { "si","Single step execution", cmd_si },
  { "info", "Print program status", cmd_info },
  { "x", "Scan memory", cmd_x },
  { "p", "p EXPR. Calculate the expression, e.g. p $eax + 1", cmd_p},
  { "w", "w EXPR Set watchpoint",cmd_w},
  { "d", "Delete watchpoint",cmd_d},
};

#define NR_CMD ARRLEN(cmd_table)

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i ++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  }
  else {
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}

void sdb_set_batch_mode() {
  is_batch_mode = true;
}

void sdb_mainloop() {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  for (char *str; (str = rl_gets()) != NULL; ) {
    char *str_end = str + strlen(str);

    /* extract the first token as the command */
    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }

    /* treat the remaining string as the arguments,
     * which may need further parsing
     */
    char *args = cmd + strlen(cmd) + 1;
    if (args >= str_end) {
      args = NULL;
    }

#ifdef CONFIG_DEVICE
    extern void sdl_clear_event_queue();
    sdl_clear_event_queue();
#endif

    int i;
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) { return; }
        break;
      }
    }

    if (i == NR_CMD) { printf("Unknown command '%s'\n", cmd); }
  }
}
void test_expr() {
    // 1. 拼接路径并打印，确认路径正确
    const char *home = getenv("HOME");
    if (home == NULL) {
        perror("getenv(HOME) error");
        return;
    }
    char filepath[256];
    int ret = snprintf(filepath, sizeof(filepath), 
                      "%s/ysyx-workbench/nemu/tools/gen-expr/input", home);
    if (ret >= sizeof(filepath) || ret < 0) {
        perror("snprintf filepath error");
        return;
    }
    printf("[DEBUG] 拼接后的文件路径：%s\n", filepath);  // 打印路径，确认是否正确

    // 2. 打开文件并打印结果
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        perror("fopen input file error");  // 此时会显示具体错误（如权限问题？）
        return;
    }
    printf("[DEBUG] 文件打开成功！\n");  // 确认文件已打开

    char *e = NULL;
    word_t correct_res;
    size_t len = 0;
    ssize_t read;  // 必须是 ssize_t（有符号），否则无法识别 -1（失败）
    bool success = false;

    int line_count = 0;  // 计数，看读取了多少行
    while (true) {
        line_count++;
        // 3. 检查 fscanf 读取结果
        int scan_ret = fscanf(fp, "%u ", &correct_res);
        if (scan_ret == EOF) {
            printf("[DEBUG] 已读完所有内容，共处理 %d 行\n", line_count - 1);
            break;
        }
        if (scan_ret != 1) {
            printf("[DEBUG] 第 %d 行：fscanf 读取 correct_res 失败，返回值 %d\n", line_count, scan_ret);
            perror("fscanf error");
            break;
        }
        printf("[DEBUG] 第 %d 行：correct_res = %u\n", line_count, correct_res);

        // 4. 检查 getline 读取结果
        read = getline(&e, &len, fp);
        if (read == -1) {
            printf("[DEBUG] 第 %d 行：getline 读取表达式失败\n", line_count);
            perror("getline error");
            break;
        }
        // 去除换行符（处理 Windows/Linux 换行符差异：\r\n 或 \n）
        if (read > 0) {
            if (e[read - 1] == '\n') e[read - 1] = '\0';  // 去掉 \n
            if (read > 1 && e[read - 2] == '\r') e[read - 2] = '\0';  // 去掉 \r（Windows 格式）
        }
        printf("[DEBUG] 第 %d 行：表达式 = %s\n", line_count, e);

        // 5. 解析表达式
        word_t res = expr(e, &success);
        if (!success) {
            printf("[DEBUG] 第 %d 行：表达式解析失败\n", line_count);
            assert(0);
        }
        if (res != correct_res) {
            printf("[ERROR] 第 %d 行：表达式 %s\n", line_count, e);
            printf("Expected: %u, Got: %u\n", correct_res, res);
            assert(0);
        }
    }

    // 释放资源
    fclose(fp);
    if (e != NULL) free(e);
    Log("expr test pass");
}
void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();
  test_expr();
  /* Initialize the watchpoint pool. */
  init_wp_pool();
}
