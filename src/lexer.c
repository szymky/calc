
#include "lexer.h"

#include <ctype.h>
#include <stdbool.h>

void lex_init(LexState *ls, FILE *fp) {

	ls->current = 0;

	size_t size = fsize(fp);
	ls->buffer_size = size;
	ls->buffer = (char *)malloc(size * sizeof(char) + 1);
	size_t nread = fread(ls->buffer, 1, size, fp);

	ls->buffer[nread] = '\0';

	vector_init(&ls->token_stream, sizeof(Token));
}

static inline bool isseperator(char c) {
	// . || ,
	return c == '.' || c == ',' ? true : false;
}

static inline size_t next(LexState *ls) {
	return ++ls->current;
}

Token parse_digit(LexState* ls) {
	size_t begin=ls->current, end=0;
	double value;

	TokenKind tokenKind = TK_INT;

	char *current = &ls->buffer[ls->current];

	while (isdigit(*current) || isseperator(*current)) {
		if (isseperator(*current)) {
			tokenKind = TK_FLOAT;
		}
		current = &ls->buffer[next(ls)];
	}

	end = ls->current;

	char saved = ls->buffer[end];
	ls->buffer[end] = '\0';
	value = strtod(&ls->buffer[begin], NULL);
	ls->buffer[end] = saved;

	SemInfo si = {};
	if (tokenKind == TK_FLOAT) {
		si.d = value;
	} else if (tokenKind == TK_INT) {
		si.l = (long)value;
	} 

	Token t = {si, tokenKind};
	return t;
}

void lex_parse(LexState *ls) {

	for (int i = 0; i < ls->buffer_size; i++) {
		char c = ls->buffer[i];

		if (isdigit(c)) {
			Token tk = parse_digit(ls);
			vector_push(&ls->token_stream, &tk);
			continue;
		}

		switch(c) {
		case '(':
			{
				Token tk = { {.c = c}, TK_BRACE_OPEN };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;
		case ')':
			{
				Token tk = { {.c = c}, TK_BRACE_CLOSE };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;


		case '+':
			{
				Token tk = { {.c = c}, TK_PLUS };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;

		case '-':
			{
				Token tk = { {.c = c}, TK_MINUS };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;


		case '*':
			{
				Token tk = { { .c = c }, TK_MULTIPLY };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;


		case '/':
			{
				Token tk = { { .c = c }, TK_DIVIDE };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;


		case '%':
			{
				Token tk = { { .c = c }, TK_MODULO };
				vector_push(&ls->token_stream, &tk);
				continue;
			}
			break;
		}
	}
}

void lex_next(LexState *ls) {
	(ls->current)++;
}

void lex_free(LexState *l) {
	free(l->buffer);
	vector_free(&l->token_stream);
}


