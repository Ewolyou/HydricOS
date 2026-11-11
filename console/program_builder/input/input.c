#include "../../lib/api.h"

void _start(API *console)
{
	const char *input = console->get_input("Enter something: ");
	console->print_2("You typed: ", input);
	console->putc('\n');
	return;
}
