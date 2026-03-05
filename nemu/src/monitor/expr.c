#include "nemu.h"
#include "cpu/reg.h"
#include "memory/memory.h"

#include <stdlib.h>

/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <sys/types.h>
#include <regex.h>

enum {
	NOTYPE = 256,
	EQ,
	AND, OR,
	NUM,
	REG,
	SYMB,
	DEREF,
	NEG,
	LNOT

	/* TODO: Add more token types */

};

static struct rule {
	char *regex;
	int token_type;
} rules[] = {

	/* TODO: Add more rules.
	 * Pay attention to the precedence level of different rules.
	 */

	{" +", NOTYPE}, // white space
	{"\\(", '('},
	{"\\)", ')'},
	{"==", EQ},
	{"&&", AND},
	{"\\|\\|", OR},
	{"\\+", '+'},
	{"\\-", '-'},
	{"\\*", '*'},
	{"\\/", '/'},
	{"!", LNOT},
	{"0[xX][0-9a-fA-F]+", NUM}, //HEX
	{"[0-9]+", NUM}, // DEC
	{"\\$[a-zA-Z]+[0-9]*", REG},
	{"[a-zA-Z_][a-zA-Z0-9_]*", SYMB}
	
};

#define NR_REGEX (sizeof(rules) / sizeof(rules[0]))

static regex_t re[NR_REGEX];

/* Rules are used for more times.
 * Therefore we compile them only once before any usage.
 */
void init_regex()
{
	int i;
	char error_msg[128];
	int ret;

	for (i = 0; i < NR_REGEX; i++) {
		ret = regcomp(&re[i], rules[i].regex, REG_EXTENDED);
		if (ret != 0) {
			regerror(ret, &re[i], error_msg, 128);
			assert(ret != 0);
		}
	}
}

typedef struct token
{
	int type;
	char str[32];
} Token;

Token tokens[32];
int nr_token;

static bool check_parentheses(int p, int q) {
    if(tokens[p].type != '(' || tokens[q].type != ')')
        return false;
    int cnt = 0;
    for(int i = p; i <= q; i++) {
        // balanced brackets
        if(tokens[i].type == '(') cnt++;
        else if(tokens[i].type == ')') {
            cnt--;
            if((cnt == 0 && i != q) || cnt < 0)
                return false;
        }
    }
    return cnt == 0;
}

static int find_main_op(int p, int q) {
    int pos = -1;
    int min_prec = 1e9;
    int cnt = 0;
    for(int i = p; i <= q; i++) {
        int tp = tokens[i].type;
        if(tp == '(') {cnt++; continue;}
        if(tp == ')') {cnt--; continue;}
        if(cnt > 0) continue; // not outer layer
        int prec = -1;
        switch(tp) {
            case OR:
                prec = 1; break;
            case AND:
                prec = 2; break;
            case EQ:
                prec = 3; break;
            case '+':
            case '-':
                prec = 4; break;
            case '*':
            case '/':
                prec = 5; break;
            default:
                break;
        }
        // printf("%d %d %d\n", i, prec, tp);
        if(prec != -1 && prec < min_prec) { // left associative
            min_prec = prec; pos = i;
        }
    }
    return pos;
}

extern CPU_STATE cpu;
static uint32_t read_reg_val(const char* name, bool* success) {
    *success = true;
    const char *n = name[0] == '$' ? name + 1: name;
    if(!strcmp(n, "eax")) return cpu.eax;
    if(!strcmp(n, "ecx")) return cpu.ecx;
    if(!strcmp(n, "edx")) return cpu.edx;
    if(!strcmp(n, "ebx")) return cpu.ebx;
    if (!strcmp(n,"esp")) return cpu.esp;
    if (!strcmp(n,"ebp")) return cpu.ebp;
    if (!strcmp(n,"esi")) return cpu.esi;
    if (!strcmp(n,"edi")) return cpu.edi;
    if (!strcmp(n,"eip")) return cpu.eip;
    *success = false;
    printf("Unknown register: %s!!!\n", n);
    return 0;
}

static bool make_token(char *e) {
	int position = 0;
	int i;
	regmatch_t pmatch;

	nr_token = 0;

	while (e[position] != '\0')
	{
		/* Try all rules one by one. */
		for (i = 0; i < NR_REGEX; i++)
		{
			if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 && pmatch.rm_so == 0)
			{
				char *substr_start = e + position;
				int substr_len = pmatch.rm_eo;

				printf("match regex[%d] at position %d with len %d: %.*s\n", i, position, substr_len, substr_len, substr_start);
				position += substr_len;

				/* TODO: Now a new token is recognized with rules[i]. 
				 * Add codes to perform some actions with this token.
				 */

				switch (rules[i].token_type)
				{
				case NOTYPE:
				    break;
				case NUM:
				case REG:
				case SYMB: {
				    if(substr_len >= (int)sizeof(tokens[nr_token].str)) {
				        printf("Token too long!\n");
				        return false;
				    }
				    tokens[nr_token].type = rules[i].token_type;
				    memcpy(tokens[nr_token].str, substr_start, substr_len); // caution!
				    tokens[nr_token].str[substr_len] = '\0';
				    nr_token++;
				    break;
				}
				case '-': {
				    int prev = (nr_token == 0) ? 0 : tokens[nr_token - 1].type;
				    int is_unary = (nr_token == 0) || !(prev == NUM || prev == REG || prev == SYMB || prev == ')');
				    tokens[nr_token].type = is_unary ? NEG : '-';
				    nr_token++;
				    break;
				}
				case '*': {
				    int prev = (nr_token == 0) ? 0 : tokens[nr_token - 1].type;
				    int is_unary = (nr_token == 0) || !(prev == NUM || prev == REG || prev == SYMB || prev == ')');
				    tokens[nr_token].type = is_unary ? DEREF : '*';
				    nr_token++;
				    break;
				}
				default:
				    // printf("%d %d\n", nr_token, rules[i].token_type);
					tokens[nr_token].type = rules[i].token_type;
					nr_token++;
					break;
				}
				break;
			}
		}

		if (i == NR_REGEX)
		{
			printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
			return false;
		}
	}

	return true;
}

extern uint32_t look_up_symtab(char *sym, bool *success);

static uint32_t eval(int p, int q, bool *success) {
    // printf("interval: %d %d\n", p, q);
    if(!*success) return 0;
    if(p > q) {
        *success = false;
        return 0;
    }
    if(p == q) {
        struct token *t = &tokens[p];
        if(t->type == NUM) {
            if(t->str[0] == '0' && (t->str[1] == 'x' || t->str[1] == 'X')) { // hex numbers
                return (uint32_t)strtoul(t->str, NULL, 16);
            }
            return (uint32_t)strtoul(t->str, NULL, 10);
        }
        if(t->type == REG) {
            return read_reg_val(t->str, success);
        }
        if(t->type == SYMB) {
            uint32_t addr = look_up_symtab(t->str, success);
            if (!*success) {
                printf("Unknown symbol: %s\n", t->str);
                return 0;
            }
            return addr;
        }
        *success = false;
        return 0;
    }
    if(check_parentheses(p, q)) {
        return eval(p + 1, q - 1, success);
    }
    int op = find_main_op(p, q);
    // printf("main operator: %d\n", op);
    if(op >= 0) {
        uint32_t x = eval(p, op - 1, success);
        if(!*success)
            return 0;
        switch(tokens[op].type) {
            case OR: {
                if(x) return 1;
                uint32_t y = eval(op + 1, q, success);
                return !!y;
            }
            case AND: {
                if(!x) return 0;
                uint32_t y = eval(op + 1, q, success);
                return !!y;
            }
            case EQ: {
                uint32_t y = eval(op + 1, q, success);
                return x == y;
            }
            case '+': {
                uint32_t y = eval(op + 1, q, success);
                printf("%d %d\n", x, y);
                return x + y;
            }
            case '-': {
                uint32_t y = eval(op + 1, q, success);
                return x - y;
            }
            case '*': {
                uint32_t y = eval(op + 1, q, success);
                return x * y;
            }
            case '/': {
                uint32_t y = eval(op + 1, q, success);
                if(y == 0) {
                    printf("Divide by zero!\n");
                    *success = false;
                    return 0;
                }
                return x / y;
            }
            default:
                *success = false;
                return 0;
        }
    }
    int i = p;
    while(i <= q && (tokens[i].type == LNOT || tokens[i].type == NEG || tokens[i].type == DEREF))
        i++;
    if(i == p || i > q) {
        *success = false;
        return 0;
    }
    uint32_t x = eval(i, q, success);
    if(!*success) {
        return 0;
    }
    for(i--; i >= p; i--) {
        int tp = tokens[i].type;
        if(tp == LNOT) {
            x = !x;
        }
        else if(tp == NEG) {
            x = -x;
        }
        else if(tp == DEREF) {
            x = vaddr_read(x, SREG_DS, 4);
        }
        else {
            *success = false;
            return 0;
        }
    }
    return x;
}

uint32_t expr(char *e, bool *success) {
	if (!make_token(e)) {
		*success = false;
		return 0;
	}

	/*printf("\nPlease implement expr at expr.c\n");
	fflush(stdout);
	assert(0);*/
	
	*success = true;
	return eval(0, nr_token - 1, success);
}
