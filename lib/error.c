#include "error.h"

void throw_error(char * error_message)
{	
	fprintf(stderr, "%sERROR:\n\t%s%s\n", RED, error_message, CLS);
	exit(EXIT_FAILURE);
}

void e_assert(uint8_t bool_expression, char * error_message)
{
	if (bool_expression) return;
	throw_error(error_message);
}