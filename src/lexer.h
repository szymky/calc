
#if !defined (CALC_LEXER_H)
#define CALC_LEXER_H

#include <stdlib.h>

#include "utils.h"
#include "vector.h"

typedef enum {

	TK_PLUS, TK_MINUS, TK_MULTIPLY, TK_DIVIDE, TK_MODULO, 
	TK_BRACE_OPEN, TK_BRACE_CLOSE, 
	TK_INT, TK_FLOAT, 

} TokenKind;

typedef union {
	long l;
	double d;
	char c;
} SemInfo;


typedef struct Token Token;
struct Token {
	SemInfo semInfo;
	TokenKind tokenKind;
};

static inline void token_print(Token *t) {

	switch (t->tokenKind) {

	case TK_BRACE_OPEN:
	case TK_BRACE_CLOSE:
	case TK_PLUS:
	case TK_MINUS:
	case TK_MULTIPLY:
	case TK_DIVIDE:
	case TK_MODULO:
		printf("%c", t->semInfo.c);
		break;	

	case TK_INT:
		printf("%ld", t->semInfo.l);
		break;
	case TK_FLOAT:
		printf("%f", t->semInfo.d);
		break;
	}

}

typedef struct {
	size_t 	current;
	char   *buffer;
	size_t 	buffer_size;
	vector 	token_stream;
} LexState;

void lex_init(LexState *, FILE *);
void lex_parse(LexState *);
void lex_next(LexState *);
void lex_free(LexState *); 
#endif
