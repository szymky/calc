#define COMPILE_TIME "DATE: [" __DATE__ "] TIME: [" __TIME__ "]"
volatile const char *COMPILE_TIME_STR = COMPILE_TIME;
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include "lexer.h"

int main(int argc, char **argv) {

	if (argc != 2) {
		fprintf(stderr, "Weird amount of arguments given: %d\n", argc);
		exit(EXIT_FAILURE);
	}

	FILE *fp = fopen(argv[1], "rb");
	if (!fp) {
		fprintf(stderr, "Failed to open source file\n");
		exit(EXIT_FAILURE);
	}


	LexState ls;

	lex_init(&ls, fp);
	fclose(fp);

	printf("Buffer content: %zu\n", ls.buffer_size);

	lex_parse(&ls);

	for (size_t i = 0; i < ls.token_stream.allocated; i++) {

		Token *tk = (Token *)vector_at(&ls.token_stream, i);
		token_print(tk);printf("\n");
	}

	lex_free(&ls);
	return 0;
}
