#include <stdio.h>
#include <stdlib.h>

#include "platform.h"
#include "mpc.h"

#ifdef _WIN32
#include <string.h>

static char buffer[2048];

// fake readline from editline (unix & mac)
char *readline(char *prompt) {
  fputs(prompt, stdout);
  fgets(buffer, 2048, stdin);
  char *cpy = malloc(strlen(buffer) + 1);
  strcpy(cpy, buffer);
  return cpy;
}

void add_history(char *unused) {}

#else
#include <editline/readline.h>
#include <editline/history.h>
#endif

// buffer input size
static char input[2048];

int main(int argc, char **argv) {

  mpc_parser_t* Number   = mpc_new("number");
  mpc_parser_t* Operator = mpc_new("operator");
  mpc_parser_t* Expr     = mpc_new("expr");
  mpc_parser_t* QLispy    = mpc_new("qlispy");

  mpca_lang(MPCA_LANG_DEFAULT,
  "                                                      \
    number    : /-?[0-9]+/ ;                             \
    operator  : '+' | '-' | '*' | '/' ;                  \
    expr      : <number> | '(' <operator> <expr>+ ')' ;  \
    qlispy    : /^/ <operator> <expr>+ /$/ ;             \
  ",
  Number, Operator, Expr, QLispy);
  
  mpc_cleanup(4, Number, Operator, Expr, QLispy);  

  puts("QLispy Version 0.0.2");
  puts("Press Ctrl+c to Exit\n");

  while (1) {
    char *input = readline("QLispy> ");
    add_history(input);
    mpc_result_t r;
    
    if (mpc_parse("<stdin>", input, QLispy, &r)) {
      mpc_ast_print(r.output);
      mpc_ast_delete(r.output);
      
    } else {
      mpc_err_print(r.error);
      mpc_err_delete(r.error);
    }

    free(input);
  }
  
  return 0;

  }
