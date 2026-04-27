#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "lib/frame.h"
#include "lib/formats.h"
#include "lib/error.h"
#include "lib/file.h"


int main()
{
    struct Frame f1;

    int lines_in_file = get_file_line_len("./test_1.txt");
    uint8_t frames = lines_in_file / 10;

    printf("Liczba Testów: %d\n", frames);

    FILE *file = fopen("./test_1.txt", "r");
    if (file == NULL) {
        perror("Can't open file");
        return 0;
    }

    uint8_t line_counter = 0;
    uint8_t temp_direction = 0;
    int correct_tests = 0;
    char buffer[10];
    while (fgets(buffer, sizeof(buffer), file)) {
        if (line_counter <=7) {
            int value = (uint8_t)strtol(buffer, NULL, 2);
            f1.matrix[line_counter] = value;
        }
        else if (line_counter == 8) {
            temp_direction = (uint8_t)strtol(buffer, NULL, 10);
            process_frame(&f1);
            uint8_t direction = analyze_frame(&f1);
            
            if (temp_direction == direction) {
                printf("%sTEST OK%s\n", GREEN, CLS);
                correct_tests++;
            }
            else printf("%sTEST FAILED%s\t%d:%d\n", RED, CLS, direction, temp_direction);
            printf("\n\n");
        }
        else if (line_counter == 9) {
            line_counter = 0;
            continue;
        }
        line_counter++;
    }

    fclose(file);

    printf("%sTESTY: %d/%d%s\n", YELLOW, correct_tests, frames, CLS);

	return 0;
}
