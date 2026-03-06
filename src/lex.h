#ifndef LEX_H_
#define LEX_H_

#include <string>

typedef enum token_kind
{
	TOK_EOF,
	TOK_BEGIN_LIST,
	TOK_CLOSE_LIST,
	TOK_BEGIN_BLOCK,
	TOK_CLOSE_BLOCK,
	TOK_BEGIN_PAREN,
	TOK_CLOSE_PAREN,
	TOK_SEMI,
	TOK_SLITERAL,
	TOK_NLITERAL,
	TOK_ID,
} token_kind;

typedef struct location
{
	int line;
	int col;
} location;

struct Token
{
	token_kind kind;
	union {
		char* str;
		double number;
	};
	location loc;

	std::string view();
};

#define TOKEN(KIND, ...) ((token){.kind = TOK_##KIND ,##__VA_ARGS__})

struct Lexer
{
	const char* source;

	char* buffer;
	size_t ptr;
	size_t sz;

	location loc;

	bool err;

	Lexer(const char* source);
	Token get_token();
	Token peek_token();
};

#endif
