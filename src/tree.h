#ifndef TREE_H_
#define TREE_H_

#include "lex.h"

enum Expr_kind
{
	EXPR_VALUE,
	EXPR_FUNCTION,
	EXPR_IF_ELSE,
	EXPR_WHILE,
	EXPR_FOR,
};

struct Expr
{
	Expr_kind kind;
}

struct Expr_value : Expr;
{

}

typedef struct Node Node;

typedef enum {
	NODE_NULL = 0,
	NODE_ATOM,
	NODE_BLOCK,
	NODE_CONTROL_FLOW,
} Node_kind;

typedef enum {
	ATOM_STRING,
	ATOM_NUMBER,
	ATOM_VAR,
} Atom_kind;

typedef struct
{
	Atom_kind kind;
	union {
		std::string str;
		ssize_t value;
	};
} Atom;

typedef struct
{
	std::string cmd;
	std::vector<Value>;
} Statement;

typedef var (*c_func)(pmd*, var_list);

typedef struct
{
	block_kind kind;
	union {
		struct {
			statement* sts_arr;
			size_t sts_len;
			size_t sts_cap;
			var_list args;
		} pmd;
		char* shell;
		c_func c;
	};

} var_block;

typedef struct var
{
	var_kind kind;
	union {
		var_atom atom;
		var_list list;
		var_block block;
	};
} var;

typedef struct
{
	lexer* lex;
	struct {
		token* arr;
		size_t len;
		size_t cap;
	} tokens;
	size_t current_token;

	bool err;
	bool eof;
} parser;

char* var_to_str(pmd* p, var v);
char* var_to_debug(var v);
void var_list_append(var_list* list, var v);

var create_tree(const char* source);

#endif
