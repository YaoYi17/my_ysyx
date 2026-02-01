#include "sdb.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>

#define panic(format, ...) do { \
    printf("\33[1;31m" format "\33[0m\n", ##__VA_ARGS__); \
    exit(1); \
} while(0)
#define ARRLEN(arr) (sizeof(arr) / sizeof((arr)[0]))

extern const char *reg_names[];
extern uint32_t sdb_read_reg(int reg_idx);
extern uint32_t sdb_read_pc();

uint32_t isa_reg_str2val(const char *s, bool *success) {
    if (strcmp(s, "pc") == 0) {
        *success = true;
        return sdb_read_pc();
    }
    for (int i = 0; i < 16; i++) { // RV32E 只有 16 个
        if (strcmp(reg_names[i], s) == 0) {
            *success = true;
            return sdb_read_reg(i);
        }
    }
    *success = false;
    return 0;
}

#ifdef __cplusplus
extern "C" {
#endif

uint32_t pmem_read(uint32_t raddr);

#ifdef __cplusplus
}
#endif

enum {
  TK_NOTYPE = 256, TK_EQ,

  /* TODO: Add more token types */
  TK_NEG, TK_POS, TK_DEREF,                   
	TK_NEQ, TK_GT, TK_LT, TK_GE, TK_LE,  
	TK_AND, TK_OR,                              
	TK_NUM,	
	TK_REG,
};

static bool is_type_in_array(int type, const int types[], int size)
{
	if (size <= 0 || types == NULL ) {
		return false;
	}
	for (int i = 0; i < size; i++){
		if(type == types[i])return true;
	}
	return false;
}
#define IS_TYPE_IN_ARRAY(type, types)\
	is_type_in_array(type,types,sizeof(types)/ sizeof(types[0]))

static const int operator_boundary_types[] = {')',TK_NUM,TK_REG};
static const int non_operator_types[] = {'(',')',TK_NUM,TK_REG};

static struct rule {
  const char *regex;
  int token_type;
} rules[] = {

  /* TODO: Add more rules.
   * Pay attention to the precedence level of different rules.
   */

	{" +", TK_NOTYPE},    // spaces
	
	{"\\(", '('}, {"\\)", ')'},
	{"\\+", '+'},	{"\\-", '-'},
	{"\\*", '*'}, {"\\/", '/'},
	{"<", TK_LT}, {">", TK_GT}, {"<=", TK_LE}, {">=", TK_GE},
	{"==", TK_EQ}, {"!=", TK_NEQ},
	{"&&", TK_AND}, {"\\|\\|", TK_OR},

	{"(0[xX][0-9A-Fa-f]+|\\b[0-9]+\\b)", TK_NUM},
	
	{"\\$[a-z0-9]+", TK_REG},
};


#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i ++) {
    ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
} Token;

#define MAX_TOKENS 1024
static Token tokens[MAX_TOKENS] __attribute__((used)) = {};
static int nr_token __attribute__((used))  = 0;
//将表达式字符串分解为tokens序列
static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  printf("[make_token] start, input='%s'\n", e);
  fflush(stdout);

// 遍历表达式字符串，直到结束符'\0'
  while (e[position] != '\0') {

	printf("[make_token] pos=%d, char='%c' (0x%02x)\n", position, e[position] ? e[position] : ' ', (unsigned char)e[position]);
    fflush(stdout);

	if (nr_token >= MAX_TOKENS){
		printf("Error: Too many tokens\n");
		return false;
	}
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i ++) {
		
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

	

        position += substr_len;

        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */
				
		if(rules[i].token_type == 256) break;

		tokens[nr_token].type = rules[i].token_type;  
        switch (rules[i].token_type) {
			case TK_NUM:
			case TK_REG:
				strncpy(tokens[nr_token].str, substr_start, substr_len);
				tokens[nr_token].str[substr_len] = '\0';
				break;
				// 对于可能的一元操作符(*, -, +)，根据上下文判断是否为一元操作符
			case '*': case '-': case '+':
				if(nr_token == 0 || !IS_TYPE_IN_ARRAY(tokens[nr_token - 1].type, operator_boundary_types))
				{
					switch(rules[i].token_type)
					{
						case '-': tokens[nr_token].type = TK_NEG; break;
						case '+': tokens[nr_token].type = TK_POS; break;
						case '*': tokens[nr_token].type = TK_DEREF; break;
					}
				}				
				break;
        }
		nr_token++;
        break;
      }
    }

    if (i == NR_REGEX) {
      printf("Error position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  } 

  return true;
}


bool check_parentheses(int p, int q)
{
	assert(p <= q && "Invalid token range: p > q in check_parentheses");
	if(tokens[p].type != '(' || tokens[q].type != ')')
	{
		return false;
	}
	int parenthesis_count = 0;
	for (int i = p; i <= q; i++){
		if(tokens[i].type == '('){
			parenthesis_count++;
		}else if(tokens[i].type == ')'){
			parenthesis_count--;
			if(parenthesis_count == 0){
				return (i == q);
			}
		}
	}
	return false;
}
int find(int p, int q)//在指定范围内查找优先级最低的操作符
{
	int parenthesis_count = 0;
	int lowest_prio = 0;
	int lowest_prio_pos = 0;
	
	assert(p <= q && "Invalid token range: p > q in find()");

	for(int i = p; i <= q; i++)
	{ 
		Token curr_token = tokens[i];

		if(curr_token.type == '('){
			parenthesis_count++;
			continue;
		}else if(curr_token.type == ')'){
			if(parenthesis_count == 0){
				return -1;
			}
			parenthesis_count--;
			continue;
		}
		 // 跳过非操作符类型
		if(IS_TYPE_IN_ARRAY(curr_token.type, non_operator_types)){
			continue;
		}
		if(parenthesis_count > 0){
			continue;
		}
		int curr_prio;
		switch(curr_token.type){
			case TK_NEG: case TK_POS: case TK_DEREF:
				curr_prio = 1;
				break;
			case '*':case'/':
				curr_prio = 2;
				break;
			case '+': case '-':
				curr_prio = 3;
				break;
			case TK_GT: case TK_LT: case TK_GE:case TK_LE:
				curr_prio = 4;
				break;
			case TK_EQ: case TK_NEQ:
				curr_prio = 5;
				break;
			case TK_AND:
				curr_prio = 6;
				break;
			case TK_OR: 
				curr_prio = 7;
				break;
			default:
				assert(0 && "Unknown operator type in find()");
				curr_prio = 0;
		}
		if (curr_prio >= lowest_prio){
			lowest_prio = curr_prio;
			lowest_prio_pos = i;
		}
	}
	if (parenthesis_count != 0){
		return -1;
	}
	return lowest_prio_pos;
}
word_t eval(int p, int q, bool *success)//采用递归下降解析法，根据操作符优先级进行表达式求值。
{
	assert(success != NULL && "Invalid null pointer 'success' in eval()");
	*success = true;
	if(p > q)// 边界检查：左边界大于右边界，表达式非法
	{
		*success = false;
		return 0;
	}
	if(p == q)  // 单个token的情况：只能是数字或寄存器
	{
		Token curr_token = tokens[p];
		if(curr_token.type != TK_NUM && curr_token.type != TK_REG) 
		{
			*success = false;
			return 0;
		}
		if(curr_token.type == TK_NUM)
		{
			if(strncmp("0x", curr_token.str, 2) == 0 || strncmp("0X", curr_token.str, 2) == 0)   
			{
				return strtol(curr_token.str, NULL, 16);
			}
			else
			{
				return strtol(curr_token.str, NULL, 10);    
			}
		}
		else
		{
			word_t reg_val = isa_reg_str2val(curr_token.str, success);// 获取寄存器的值
			return reg_val;  
		}
	}
	if(check_parentheses(p, q))// 检查是否被括号完全包围，如果是则去掉括号递归处理
	{ 
		return eval(p + 1, q - 1, success);
	}

		int op_idx = find(p, q);// 查找优先级最低的操作符作为分割点
		if(op_idx < 0)
		{
			*success = false;
			return 0;
		}
		  // 递归计算左右子表达式的值
		bool success_left = false;
		bool success_right = false;
		word_t val_left = eval(p, op_idx - 1, &success_left);
		word_t val_right = eval(op_idx + 1, q, &success_right);
		
		if(!success_right)
		{
			*success = false;
			return 0;
		}
		if(!success_left)
		{
			Token op_token = tokens[op_idx];
			switch(op_token.type)
			{
				case TK_NEG: 
					return -val_right;
				case TK_POS:
					return val_right;
				case TK_DEREF: 
					return pmem_read(val_right);
				default:
				 *success = false;
				 return 0;
			}
		} 
		// 执行二元操作符运算
		Token op_token = tokens[op_idx];
		switch(op_token.type)
		{
			case '+':
				return val_left + val_right;
			case '-': 
				return val_left - val_right;
			case '*': 
				return val_left * val_right;
			case '/': 
				if(val_right == 0)
				{
					*success = false;
					return 0;
				}
				return val_left / val_right;
			case TK_EQ: 
				return val_left == val_right;
			case TK_NEQ: 
				return val_left != val_right;
			case TK_GT: 
				return val_left > val_right;
			case TK_LT: 
				return val_left < val_right;
			case TK_GE:	
				return val_left >= val_right;
			case TK_LE: 
				return val_left <= val_right;
			case TK_AND: 
				return val_left && val_right;
			case TK_OR: 
				return val_left || val_right;
			default: 
				*success = false; 
				return 0;
		}
		*success = false;
		return 0;
}
	


word_t expr(char *e, bool *success) {
	printf("[EXPR DEBUG] input='%s'\n", e ? e : "(null)");
    fflush(stdout);

    if (e == NULL || *e == '\0') {
        *success = false;
        return 0;
	}
  	if (!make_token(e)) {
		printf("[EXPR] make_token failed\n");
		fflush(stdout);
   	 	*success = false;
    	return 0;
  	}

	printf("[EXPR] nr_token = %d\n", nr_token);
    fflush(stdout);
    for (int i = 0; i < nr_token; i++) {
        printf("  token %2d: type=%3d '%s'\n", i, tokens[i].type, tokens[i].str);
    }
    fflush(stdout);

  	return eval(0,nr_token-1,success);
  
}