#if !defined (CALC_PARSER_H)
#define CALC_PARSER_H

#define AST_NEW(tag, ...) \
	ast_new((AST){tag,{ .tag=(struct tag){__VA_ARGS__}}})

typedef struct AST AST;
struct AST {

	enum {
		AST_INT,
		AST_FLOAT,
		AST_ADD,
		AST_SUB,
		AST_MUL,
		AST_DIV,
		AST_MOD,
	} tag;

	union {
		struct AST_INT { long number; } AST_INT;
		struct AST_FLOAT { double number; } AST_FLOAT;
		struct AST_ADD { AST *lhs; AST *rhs; } AST_ADD;
		struct AST_SUB { AST *lhs; AST *rhs; } AST_SUB;
		struct AST_MUL { AST *lhs; AST *rhs; } AST_MUL;
		struct AST_DIV { AST *lhs; AST *rhs; } AST_DIV;
		struct AST_MOD { AST *lhs; AST *rhs; } AST_MOD;
	} data;

};

AST *ast_new(AST ast);

void ast_free(AST *ptr);

#endif
