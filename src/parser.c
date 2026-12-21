#include "parser.h"

#include <stdlib.h>

AST *ast_new(AST ast) {
	AST *ptr = malloc(sizeof(AST));
	if (ptr) *ptr = ast;
	return ptr;
}

#define AST_FREE_CASE(tag) \
	case tag: { \
		struct tag data = ast.data.tag; \
		ast_free(data.lhs); \
		ast_free(data.rhs); \
		break; \
	} 

void ast_free(AST *ptr) {
	if (!ptr) return;
	AST ast = *ptr;

	switch (ast.tag) {
		case AST_FLOAT: {
			struct AST_FLOAT data = ast.data.AST_FLOAT;
			break;
		}
		case AST_INT: {
			struct AST_INT data = ast.data.AST_INT;
			break;
		}

		AST_FREE_CASE(AST_ADD);
		AST_FREE_CASE(AST_SUB);
		AST_FREE_CASE(AST_MUL);
		AST_FREE_CASE(AST_DIV);
		AST_FREE_CASE(AST_MOD);
	}

	free(ptr);

}



