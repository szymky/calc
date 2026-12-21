
#include "lexer.h"

#include <ctype.h>
#include <stdbool.h>

#define MATCH_ADD_TOKEN(C, IDENT) \
				case C: \
					{ \
						Token tk = { { .c = c }, IDENT }; \
						vector_push(&ls->token_stream, &tk); \
						continue; \
					} \
					break; \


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
	return c == '.' ? true : false;
}

static inline size_t next(LexState *ls) {
	return ++ls->current;
}

Token parse_digit(LexState* ls) {
	size_t begin=ls->current, end=0;
	double value;

	TokenKind tokenKind = TK_INT;

	char *current = &ls->buffer[ls->current];

	for (;;) {
		char c = *current;

		if (isseperator(c)) {
			if (tokenKind != TK_FLOAT) {	
				tokenKind = TK_FLOAT;
			} else {
				break;
			}
		} else if (isdigit((unsigned char)c)) {
		
		} else {
			break;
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

	while (ls->current < ls->buffer_size) {
		char c = ls->buffer[ls->current];

		if (isdigit(c)) {
			Token tk = parse_digit(ls);
			vector_push(&ls->token_stream, &tk);
			continue;
		}

		next(ls);
		switch(c) {
			MATCH_ADD_TOKEN('(', TK_BRACE_OPEN);
			MATCH_ADD_TOKEN(')', TK_BRACE_CLOSE);
			MATCH_ADD_TOKEN('+', TK_PLUS);
			MATCH_ADD_TOKEN('-', TK_MINUS);
			MATCH_ADD_TOKEN('*', TK_MULTIPLY);
			MATCH_ADD_TOKEN('/', TK_DIVIDE);
			MATCH_ADD_TOKEN('%', TK_MODULO);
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


