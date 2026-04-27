#ifndef FRAME_H
#define FRAME_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "formats.h"

void throw_error(char * error_message);
void e_assert(uint8_t bool_expression, char * error_message);

#endif