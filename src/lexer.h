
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
