#include "file.h"

int get_file_line_len(char * filepath)
{
	FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        perror("Can't open file");
        return -1;
    }

    int length = 1;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') length++;
    }

    fclose(file);
    return length;
}

