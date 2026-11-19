/*
 * SVG parser
 * Copyright 2018-2026 The Embroidermodder Team and Josh Varga
 *
 * ------------------------------------------------------------------
 *
 * Based on "Scalable Vector Graphics (SVG) 1.1 (Second edition)":
 *     https://www.w3.org/TR/SVG11/REC-SVG11-20110816.pdf
 *
 * The theory in this file is from THE DRAGON BOOK:
 *     "Compilers: Principles, Techniques, and Tools"
 *     Alfred V. Aho, Ravi Sethi and Jeffery D. Ullman (1986)
 *
 * ------------------------------------------------------------------
 *
 * See the "SVG as an Intermediate Representation" section of
 * CONTRIBUTING.txt.
 */

#include <stdio.h>
#include <stdlib.h>

#include "embroidery.h"

#define SVG_PARSE_TEST              1

#define SYMBOL_CHARACTER            0
#define SYMBOL_INT                  1
#define SYMBOL_FLOAT                2
#define SYMBOL_INDEX                3
#define SYMBOL_PLUS                 4
#define SYMBOL_MINUS                5
#define SYMBOL_TIMES                6
#define SYMBOL_DIVIDE               7
#define SYMBOL_DIGIT                8

#define TOKEN_CHUNK                1000

/* These structs are only used in this file. */
typedef struct SVGToken_ {
	char c;
	int32_t i;
	float f;
	int32_t index;
	int8_t symbol_type;
} SVGToken;

typedef struct ASTNode_ {
	SVGToken token;
	int leaves[10];
	int n_leaves;
} ASTNode;

typedef struct SVGParser_ {
	SVGToken *tokens;
	ASTNode *ast;
	int root;
	int n_tokens;
	int max_tokens;
	int assigned_indices;
} SVGParser;

const char *token_labels[] = {
	"char",
	"int",
	"float",
	"index",
	"+",
	"-",
	"*",
	"/",
	"digit"
};

SVGParser *parser_create(void);
void parser_add(SVGParser *p, char *token);
void parser_free(SVGParser *p);

void svg_tokenizer(SVGParser *p, char *data);
void svg_lexer(SVGParser *p);
void print_token(SVGToken token);
void print_token_table(SVGParser *p);

SVGParser *parser_create(void)
{
	SVGParser *p = malloc(sizeof(SVGParser));
	p->tokens = malloc(sizeof(SVGToken) * TOKEN_CHUNK);
	p->ast = malloc(sizeof(ASTNode) * TOKEN_CHUNK);
	p->root = 0;
	p->n_tokens = 0;
	p->max_tokens = TOKEN_CHUNK;
	p->assigned_indices = 0;
	return p;
}

void parser_add(SVGParser *p, char *token)
{
	SVGToken *t = p->tokens + p->n_tokens;
	switch (token[0]) {
	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		t->i = token[0] - '0';
		t->symbol_type = SYMBOL_DIGIT;
		break;

	case '+':
		t->symbol_type = SYMBOL_PLUS;
		break;

	case '-':
		t->symbol_type = SYMBOL_MINUS;
		break;

	case '*':
		t->symbol_type = SYMBOL_TIMES;
		break;

	case '/':
		t->symbol_type = SYMBOL_DIVIDE;
		break;

	default:
		t->c = token[0];
		t->symbol_type = SYMBOL_CHARACTER;
		break;
	}
	p->n_tokens++;
}

void parser_free(SVGParser *p)
{
	free(p->tokens);
	free(p->ast);
	free(p);
}

void svg_tokenizer(SVGParser *p, char *data)
{
	int i;
	char inside_quote = 0;
	for (i=0; data[i]; i++) {
		parser_add(p, data+i);
	}
}

void svg_lexer(SVGParser *p)
{

}

void print_token(SVGToken token)
{
	const char *label = token_labels[token.symbol_type];
	switch (token.symbol_type) {
	case SYMBOL_DIGIT:
		printf("%s: %d\n", label, token.i);
		break;
	case SYMBOL_PLUS:
		printf("operator: +\n");
		break;
	case SYMBOL_MINUS:
		printf("operator: -\n");
		break;
	case SYMBOL_TIMES:
		printf("operator: *\n");
		break;
	case SYMBOL_DIVIDE:
		printf("operator: /\n");
		break;
	case SYMBOL_CHARACTER:
		printf("%s: %c\n", label, token.c);
		break;
	case SYMBOL_INT:
		printf("%s: %d\n", label, token.i);
		break;
	case SYMBOL_FLOAT:
		printf("%s: %f\n", label, token.f);
		break;
	case SYMBOL_INDEX:
		printf("%s: %d\n", label, token.index);
		break;
	default:
		break;
	}
}

void print_token_table(SVGParser *p)
{
	int i;
	printf("Token Table\n");
	printf("-----------\n");
	for (i=0; i<p->n_tokens; i++) {
		printf("%d ", i);
		print_token(p->tokens[i]);
	}
	printf("-----------\n\n");
}

void print_svg_ast(SVGParser *p)
{
	int i;
	printf("SVG Abstract Syntax Tree\n");
	printf("------------------------\n");
	for (i=0; i<p->n_tokens; i++) {
		printf("%d ", i);
		print_token(p->tokens[i]);
	}
	printf("------------------------\n\n");
}

int parser(char *string)
{
	SVGParser *p = parser_create();
	svg_tokenizer(p, string);
	print_token_table(p);
	svg_lexer(p);
	print_svg_ast(p);
	parser_free(p);
	return 0;
}

#if SVG_PARSE_TEST > 0
int main(int argc, char *argv[])
{
	if (argc < 2) {
		printf("Usage: parser [CODE_STRING]\n");
		return 0;
	}
	return parser(argv[1]);
}
#endif

