#ifndef INTERPRET_H_
#define INTERPRET_H_

#include "tree.h"

#include <string>
#include <vector>
#include <stack>

struct Var
{
	std::string name;
	Value value;
}

// this struct should be renamed to scope probably
struct Scope
{
	std::vector<Var> vars;
	Scope* parent;
	std::string name;

	Scope(Scope &s);
	Scope();
	~Scope();
};

struct Interpreter
{
	Scope global;
	std::stack<std::string> call_stack;
	Var eval(var v);
	bool cast_bool(var v);
	void err(const char* fmt, ...);
}

#endif
