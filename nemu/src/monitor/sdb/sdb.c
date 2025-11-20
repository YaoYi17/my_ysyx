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
// 将十六进制字符串转换为地址值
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
  //nemu_state.state = NEMU_QUIT;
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
  // 跳过空格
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
  // 检查是否为十六进制地址格式
	if(args[0] == '0' && args[1] == 'x'){
		args = args + 2;// 跳过"0x"
		addr = read_address(args);

		while(num) {
			printf("address 0x%x:", addr);
      uint32_t data = vaddr_read(addr, 4);
      printf(" 0x%x", data);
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
static int cmd_test(char *args){
   int compile_result = system("gcc -o gen-expr tools/gen-expr/gen-expr.c");
  if(compile_result != 0) {
    printf("Failed to compile gen-expr.c\n");
    return 0;
  }

  int test_count = 100;  
  if (args != NULL) {
    int parsed_count = sscanf(args, "%d", &test_count);
    if (parsed_count <= 0 || test_count <= 0) {
      printf("Invalid argument, using default value 100\n");
      test_count = 100;
    }
  }
  
  char generate_command[100];
  sprintf(generate_command, "./gen-expr %d > input", test_count);
  int generate_result = system(generate_command);
  if (generate_result != 0) {
    printf("Failed to generate test expressions\n");
    return 0;
  }

  FILE *input_file = fopen("input", "r");
  if(input_file == NULL){
    printf("Cannot open input file\n");
    return 0;
  }
  
  char line_buffer[65536];
  int correct_count = 0; 
  int processed_count = 0;
  int total_lines = 0;

  // 先统计总行数
  FILE *count_file = fopen("input", "r");
  if (count_file) {
    while (fgets(line_buffer, sizeof(line_buffer), count_file) != NULL) {
      total_lines++;
    }
    fclose(count_file);
    printf("Total lines in input file: %d\n", total_lines);
  }

  for(int i = 0; i < test_count; i ++){
    if(fgets(line_buffer, sizeof(line_buffer), input_file) == NULL){
      printf("End of file reached after processing %d lines\n", i);
      break; 
    }
    
    char *newline_char = strchr(line_buffer, '\n');
    if (newline_char) *newline_char = '\0';

    char *expected_token = strtok(line_buffer, " ");
    if(expected_token == NULL){
      printf("Invalid pattern in line %d: %s\n", i+1, line_buffer);
      continue;
    }
    uint32_t expected_value = strtoul(expected_token, NULL, 0);

    char *expression = strtok(NULL, "\n");
    if (expression == NULL) {
      printf("Invalid pattern in line %d: %s\n", i+1, line_buffer);
      continue;
    }
    
    if (processed_count < 20) {  // 显示前20个测试用例
      printf("Test %d: expected=%u, expr=\"%s\"\n", processed_count+1, expected_value, expression);
    }
    
    bool evaluation_success = false;
    uint32_t actual_result = expr(expression, &evaluation_success);
    
    processed_count++;
    if(evaluation_success && actual_result == expected_value) {
      correct_count++;
      if (processed_count <= 20) {
        printf("  PASS: result=%u\n", actual_result);
      }
    } else {
      if (processed_count <= 20) {
        printf("  FAIL: result=%u (expected %u)", actual_result, expected_value);
        if (evaluation_success) {
          printf("\n");
        } else {
          printf(" [Evaluation failed]\n");
        }
      }
    }
  }
  
  /* Print summary */
  printf("\nThe correct rate is %d/%d (%.2f%%)\n", correct_count, processed_count, 
         processed_count > 0 ? (100.0 * correct_count / processed_count) : 0);
  fclose(input_file);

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
  { "test", "Test the expr",cmd_test}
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

void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();
  /* Initialize the watchpoint pool. */
  init_wp_pool();
}
