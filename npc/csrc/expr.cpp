#include "sdb.h"
#include "memory.h"
#include <assert.h>
#include <regex.h>
#include <stdlib.h>
#include <string.h>

static word_t isa_reg_str2val(const char *s, bool *success) {
    if (s[0] == '$') s++;
    if (strcmp(s, "pc") == 0) {
        *success = true;
        return sdb_read_pc();
    }
    for (int i = 0; i < 16; i++) {
        if (strcmp(reg_names[i], s) == 0) {
            *success = true;
            return sdb_read_reg(i);
        }
    }
    *success = false;
    return 0;
}

enum {
    TK_NOTYPE = 256,
    TK_EQ,
    TK_NEQ,
    TK_GT,
    TK_LT,
    TK_GE,
    TK_LE,
    TK_AND,
    TK_OR,
    TK_NEG,
    TK_POS,
    TK_DEREF,
    TK_NUM,
    TK_REG,
};

static bool is_type_in_array(int type, const int types[], int size) {
    for (int i = 0; i < size; i++) {
        if (type == types[i]) return true;
    }
    return false;
}

#define IS_TYPE_IN_ARRAY(type, types) is_type_in_array(type, types, ARRLEN(types))

static const int operator_boundary_types[] = {')', TK_NUM, TK_REG};
static const int non_operator_types[]      = {'(', ')', TK_NUM, TK_REG};

static struct rule {
    const char *regex;
    int         token_type;
} rules[] = {
    {" +",                               TK_NOTYPE},
    {"\\(",                              '('      },
    {"\\)",                              ')'      },
    {"\\+",                              '+'      },
    {"\\-",                              '-'      },
    {"\\*",                              '*'      },
    {"\\/",                              '/'      },
    {"<=",                               TK_LE    },
    {">=",                               TK_GE    },
    {"<",                                TK_LT    },
    {">",                                TK_GT    },
    {"==",                               TK_EQ    },
    {"!=",                               TK_NEQ   },
    {"&&",                               TK_AND   },
    {"\\|\\|",                           TK_OR    },
    {"(0[xX][0-9A-Fa-f]+|\\b[0-9]+\\b)", TK_NUM   },
    {"\\$[a-z0-9]+",                     TK_REG   },
};

#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {};

void init_regex() {
    char error_msg[128];
    for (int i = 0; i < NR_REGEX; i++) {
        int ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
        if (ret != 0) {
            regerror(ret, &re[i], error_msg, sizeof(error_msg));
            panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
        }
    }
}

struct Token {
    int  type;
    char str[32];
};

#define MAX_TOKENS 1024
static Token tokens[MAX_TOKENS] = {};
static int   nr_token           = 0;

static bool make_token(char *e) {
    int        position = 0;
    regmatch_t pmatch;
    nr_token = 0;

    while (e[position] != '\0') {
        if (nr_token >= MAX_TOKENS) {
            printf("Error: Too many tokens\n");
            return false;
        }

        int i;
        for (i = 0; i < NR_REGEX; i++) {
            if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0) {
                char *substr_start = e + position;
                int   substr_len   = pmatch.rm_eo;
                position += substr_len;

                if (rules[i].token_type == TK_NOTYPE) break;

                tokens[nr_token].type = rules[i].token_type;
                switch (rules[i].token_type) {
                    case TK_NUM:
                    case TK_REG:
                        if (substr_len >= (int)sizeof(tokens[nr_token].str)) {
                            printf("Error: Token too long\n");
                            return false;
                        }
                        strncpy(tokens[nr_token].str, substr_start, substr_len);
                        tokens[nr_token].str[substr_len] = '\0';
                        break;

                    case '*':
                    case '-':
                    case '+':
                        if (nr_token == 0 || !IS_TYPE_IN_ARRAY(tokens[nr_token - 1].type, operator_boundary_types)) {
                            if (rules[i].token_type == '-') tokens[nr_token].type = TK_NEG;
                            if (rules[i].token_type == '+') tokens[nr_token].type = TK_POS;
                            if (rules[i].token_type == '*') tokens[nr_token].type = TK_DEREF;
                        }
                        break;
                }
                nr_token++;
                break;
            }
        }

        if (i == NR_REGEX) {
            printf("Error at position %d\n%s\n%*.s^\n", position, e, position, "");
            return false;
        }
    }
    return true;
}

static bool check_parentheses(int p, int q) {
    if (tokens[p].type != '(' || tokens[q].type != ')') return false;
    int count = 0;
    for (int i = p; i <= q; i++) {
        if (tokens[i].type == '(') count++;
        else if (tokens[i].type == ')') {
            count--;
            if (count == 0) return (i == q);
        }
    }
    return false;
}

static int find_dominant_op(int p, int q) {
    int count           = 0;
    int lowest_prio     = 0;
    int lowest_prio_pos = -1;

    for (int i = p; i <= q; i++) {
        int type = tokens[i].type;
        if (type == '(') {
            count++;
            continue;
        } else if (type == ')') {
            if (count == 0) return -1;
            count--;
            continue;
        }

        if (count > 0 || IS_TYPE_IN_ARRAY(type, non_operator_types)) continue;

        int prio = 0;
        switch (type) {
            case TK_NEG: case TK_POS: case TK_DEREF:       prio = 1; break;
            case '*': case '/':                            prio = 2; break;
            case '+': case '-':                            prio = 3; break;
            case TK_GT: case TK_LT: case TK_GE: case TK_LE: prio = 4; break;
            case TK_EQ: case TK_NEQ:                       prio = 5; break;
            case TK_AND:                                   prio = 6; break;
            case TK_OR:                                    prio = 7; break;
            default: return -1;
        }

        // 一元运算符右结合（用 >），二元运算符左结合（用 >=）
        if (prio == 1 ? (prio > lowest_prio) : (prio >= lowest_prio)) {
            lowest_prio     = prio;
            lowest_prio_pos = i;
        }
    }
    return (count == 0) ? lowest_prio_pos : -1;
}

static word_t eval(int p, int q, bool *success) {
    *success = true;
    if (p > q) {
        *success = false;
        return 0;
    }
    if (p == q) {
        if (tokens[p].type == TK_NUM) {
            int base = (strncmp("0x", tokens[p].str, 2) == 0 || strncmp("0X", tokens[p].str, 2) == 0) ? 16 : 10;
            return (word_t)strtoul(tokens[p].str, nullptr, base);
        }
        if (tokens[p].type == TK_REG) {
            return isa_reg_str2val(tokens[p].str, success);
        }
        *success = false;
        return 0;
    }
    if (check_parentheses(p, q)) {
        return eval(p + 1, q - 1, success);
    }

    int op_idx = find_dominant_op(p, q);
    if (op_idx < 0) {
        *success = false;
        return 0;
    }

    int op_type = tokens[op_idx].type;
    if (op_type == TK_NEG || op_type == TK_POS || op_type == TK_DEREF) {
        bool   ok  = false;
        word_t val = eval(op_idx + 1, q, &ok);
        if (!ok) {
            *success = false;
            return 0;
        }
        if (op_type == TK_NEG)   return -val;
        if (op_type == TK_POS)   return val;
        if (op_type == TK_DEREF) return paddr_read(val, 4);
    }

    bool   ok_l = false, ok_r = false;
    word_t lhs  = eval(p, op_idx - 1, &ok_l);
    word_t rhs  = eval(op_idx + 1, q, &ok_r);
    if (!ok_l || !ok_r) {
        *success = false;
        return 0;
    }

    switch (op_type) {
        case '+':    return lhs + rhs;
        case '-':    return lhs - rhs;
        case '*':    return lhs * rhs;
        case '/':
            if (rhs == 0) { *success = false; return 0; }
            return lhs / rhs;
        case TK_EQ:  return lhs == rhs;
        case TK_NEQ: return lhs != rhs;
        case TK_GT:  return lhs > rhs;
        case TK_LT:  return lhs < rhs;
        case TK_GE:  return lhs >= rhs;
        case TK_LE:  return lhs <= rhs;
        case TK_AND: return lhs && rhs;
        case TK_OR:  return lhs || rhs;
        default:
            *success = false;
            return 0;
    }
}

word_t expr(char *e, bool *success) {
    if (e == nullptr || !make_token(e) || nr_token == 0) {
        *success = false;
        return 0;
    }
    return eval(0, nr_token - 1, success);
}
