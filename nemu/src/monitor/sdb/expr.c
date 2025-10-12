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

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>
#include <memory/vaddr.h>

enum {
  TK_NOTYPE = 256, TK_EQ,

  /* TODO: Add more token types */
  TK_NEG, TK_POS, TK_DEREF,                   // + - *
	TK_NEQ, TK_GT, TK_LT, TK_GE, TK_LE,  // == != > < >= <= 
	TK_AND, TK_OR,                              //&& ||
	TK_NUM,	
	TK_REG,
};
#define OFTYPES(type, types) oftypes(type, types, ARRLEN(types))

static int bound_types[] = {')', TK_NUM, TK_REG};
static int nop_types[] = {'(', ')', TK_NUM, TK_REG};
//static int uo_types[] = {TK_NEG, TK_POS, TK_DEREF}; //Unary operator

static bool oftypes(int type, int types[], int size)
{
	for(int i = 0; i < size; i++)
		if(type == types[i]) return true;
	return false;
}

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
	//{"(0x)?[0-9]+", TK_NUM},
	{"\\${1,2}\\w+", TK_REG},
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

static Token tokens[32] __attribute__((used)) = {};
static int nr_token __attribute__((used))  = 0;

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i ++) {
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

		//用于显示匹配信息
        //Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
        //    i, rules[i].regex, position, substr_len, substr_len, substr_start);

        position += substr_len;

        /* TODO: Now a new token is recognized with rules[i]. Add codes
         * to record the token in the array `tokens'. For certain types
         * of tokens, some extra actions should be performed.
         */
				
		if(rules[i].token_type == 256) break;

		tokens[nr_token].type = rules[i].token_type;  //在前面已经匹配过
        switch (rules[i].token_type) {
			case TK_NUM:
			case TK_REG:
				strncpy(tokens[nr_token].str, substr_start, substr_len);
				tokens[nr_token].str[substr_len] = '\0';
				break;
			case '*': case '-': case '+':
				if(nr_token == 0 || !OFTYPES(tokens[nr_token - 1].type, bound_types))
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
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  } 

  return true;
}


bool check_parentheses(int p, int q)
{
	if(tokens[p].type == '(' && tokens[q].type == ')')
	{
		int par = 0;
		for(int i = p; i <= q; i++)
		{
			if(tokens[i].type == '(') par++;
			else if(tokens[i].type == ')') par--;
			if(par == 0) return i == q;
		}
	}
	return false;
}
int find(int p, int q)
{
	int par = 0, op_type = 0, pos = 0;
	//printf("1\n");
	for(int i = p; i <= q; i++)
	{ 
		if(tokens[i].type == TK_NUM)
			continue;
		else if(tokens[i].type == '(')
			par++;
		else if(tokens[i].type == ')')
		 {
			if(par == 0) return -1;
			par--;
		}
		else if(OFTYPES(tokens[i].type, nop_types))
			continue;
		else
		{ 
			if(par > 0) continue;
			int tmp_type;    //是主运算符的优先级
			switch(tokens[i].type)
			{
				case TK_NEG: case TK_POS: case TK_DEREF: tmp_type = 1; break;
				case '*': case '/': tmp_type = 2; break;
				case '+': case '-': tmp_type = 3; break;
				case TK_GT: case TK_LT: case TK_GE: case TK_LE: tmp_type = 4; break;
				case TK_EQ: case TK_NEQ: tmp_type = 5; break;
				case TK_AND: tmp_type = 6; break;
				case TK_OR: tmp_type = 7; break;
				default: assert(0);	
			 }
			if(tmp_type > op_type)
			{
				op_type = tmp_type;
				pos = i;
			} 
		}

	}
	if(par != 0) return -1;
  //printf("%d\n", pos);
	return pos;
}
word_t eval(int p, int q, bool *success)
{
	*success = true;
	if(p > q)
	{
		*success = false;
		return 0;
	}
	else if(p == q)
	{
		if(tokens[p].type != TK_NUM && tokens[p].type != TK_REG) //&&误写为||，debug了好久
		{
			*success = false;
			return 0;
		}
		if(tokens[p].type == TK_NUM)
		{
			if(strncmp("0x", tokens[p].str, 2) == 0 || strncmp("0X", tokens[p].str, 2) == 0)   //16
				return strtol(tokens[p].str, NULL, 16);
			else
				return strtol(tokens[p].str, NULL, 10);    //10
		}
		else
		{
			return isa_reg_str2val(tokens[p].str, success);  //reg
		}
	}
	else if(check_parentheses(p, q) == true)
	{ 
		return eval(p + 1, q - 1, success);
	}
	else
	{
		int op = find(p, q);
		if(op < 0)
		{
			*success = false;
			return 0;
		}
		//printf("2\n");
		bool success1, success2;
		word_t val1 = eval(p, op - 1, &success1);
		//if(!*success) return 0;
		word_t val2 = eval(op + 1, q, &success2);
		//if(!*success) return 0;
		
		if(!success2)
		{
			//printf("4\n");
			*success = false;
			return 0;
		}
		if(!success1)
		{
			//printf("2\n");
			switch(tokens[op].type)
			{
				case TK_NEG: return -val2;
				case TK_POS: return val2;
				case TK_DEREF: return vaddr_read(val2, 4);
				default: *success = false;
								 return 0;
			}
		}
		else
		{
			//printf("3\n");
			switch(tokens[op].type)
			{
				case '+': return val1 + val2;
				case '-': return val1 - val2;
				case '*': return val1 * val2;
				case '/': if(val2 == 0)
									{
										*success = false;
										return 0;
									}
									return (sword_t)val1 / (sword_t)val2;
				case TK_EQ: return val1 == val2;
				case TK_NEQ: return val1 != val2;
				case TK_GT: return val1 > val2;
				case TK_LT: return val1 < val2;
				case TK_GE:	return val1 >= val2;
				case TK_LE: return val1 <= val2;
				case TK_AND: return val1 && val2;
				case TK_OR: return val1 || val2;
				default: *success = false; return 0;
			}
		}
	}
	return 0; //without it, then will error
}


word_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    return 0;
  }

  return eval(0,nr_token-1,success);
  
}