#include "interpret.h"
#include "msg.h"

#include <sanitizer/lsan_interface.h>

int main(int argc, char** argv)
{
	msg_set_level(MSG_DEBUG);
	__lsan_disable();

	Interpreter i;

	Node ast("test.tau");
	bool exit = pmd_eval_bool(&p, source_tree);

	if (!exit)
	{
		warn("testfile failed");
	}

	pmd_free(&p);
	return !exit;
}
