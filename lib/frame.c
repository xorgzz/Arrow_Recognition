#include "frame.h"
#define DEBUG 0

void init_frame(struct Frame * frame)
{	
	for (int i=0; i<8; i++)
		frame->original_matrix[i] = frame->matrix[i];
	return;
}


uint8_t get_value(struct Frame * frame, uint8_t y, uint8_t x)
{	
	e_assert(x <= 7 && y <= 7,
		"Przedział indexów x,y busi być liczbą całkowitą między 0 a 7 włącznie!");

	uint8_t vector = frame->matrix[y];
	vector >>= (7-x);
	return vector & 1;
}

void switch_value(struct Frame * frame, uint8_t y, uint8_t x)
{
	e_assert(x <= 7 && y <= 7, 
		"Przedział indexów x,y busi być liczbą całkowitą między 0 a 7 włącznie!");

	uint8_t mask = 1 << (7-x);
	frame->matrix[y] ^= mask;
}

uint8_t get_neigbours(struct Frame * frame, uint8_t y, uint8_t x, uint8_t count_if_cross)
{
	uint8_t neigbours = 0;

	if (y > 0)
		if (get_value(frame, y-1, x))
			neigbours+=1;

	if (y < 7)
		if (get_value(frame, y+1, x))
			neigbours+=1;

	if (x > 0)
		if (get_value(frame, y, x-1))
			neigbours+=1;

	if (x < 7)
		if (get_value(frame, y, x+1))
			neigbours+=1;

	if (count_if_cross == 0)
		return neigbours;

	if (y>0 && x < 7)
		if (get_value(frame, y-1, x+1))
			neigbours+=1;

	if (y < 7 && x < 7)
		if (get_value(frame, y+1, x+1))
			neigbours+=1;

	if (y < 7 && x > 0)
		if (get_value(frame, y+1, x-1))
			neigbours+=1;

	if (y > 0 && x > 0)
		if (get_value(frame, y-1, x-1))
			neigbours+=1;

	return neigbours;
}

uint8_t is_patchable_hole(struct Frame * frame, uint8_t y, uint8_t x)
{
	if (!(x > 0 && y > 0 && x < 7 && y < 7))
		return 0;
	
	if (get_value(frame, y, x+1) && get_value(frame, y, x-1)) return 1;
	if (get_value(frame, y+1, x) && get_value(frame, y-1, x)) return 1;

	return 0;
}

void remove_noise(struct Frame * frame)
{
	for (int i=0; i<8; i++) {
		for (int j=0; j<8; j++) {
			if (get_value(frame, i, j)==1 && get_neigbours(frame, i, j, 0)==0) {
				switch_value(frame, i, j);
			}
		}
	}
}

void merge_gaps(struct Frame * frame)
{
	for (int i=0; i<8; i++) {
		for (int j=0; j<8; j++) {
			if (get_value(frame, i, j)==0 && is_patchable_hole(frame, i, j)) {
				switch_value(frame, i, j);
			}
		}
	}
}

void print_frame(struct Frame * frame)
{
	for (int i=0; i<8; i++) {
		for (int j=0; j<8; j++) {
			if (get_value(frame, i, j) == 1)
				printf("%s#%s ", CYAN, CLS);
			else
				printf(". ");

		}
		printf("\n");
	}
}

void process_frame(struct Frame * frame)
{
	init_frame(frame);	
	printf("Macierz wejściowa:\n");
	print_frame(frame);
	printf("---------------\n");
	merge_gaps(frame);
    remove_noise(frame);
}

// pomocniczy typ do wyznaczania strzałki
typedef struct {
    uint8_t r;
    uint8_t c;
} Point;

uint8_t analyze_frame(struct Frame * frame)
{
    uint8_t visited[8] = {0}; 
    
    uint8_t max_size = 0;
    uint8_t second_max_size = 0;
    float best_diff_r = 0.0f;
    float best_diff_c = 0.0f;

    float best_weighted_center_r = 0.0f;
    float best_weighted_center_c = 0.0f;
    uint8_t best_min_r = 0, best_max_r = 0;
    uint8_t best_min_c = 0, best_max_c = 0;

    for (uint8_t r = 0; r < 8; r++) {
        for (uint8_t c = 0; c < 8; c++) {
            
            if (get_value(frame, r, c) == 1 && !(visited[r] & (1 << (7 - c)))) {
                
                Point stack[64];
                uint8_t top = 0;

                visited[r] |= (1 << (7 - c));
                stack[top++] = (Point){r, c};

                uint8_t island_size = 0;
                float sum_weighted_r = 0.0f;
                float sum_weighted_c = 0.0f;
                uint8_t total_weight = 0;

                uint8_t min_r = r, max_r = r;
                uint8_t min_c = c, max_c = c;

                while (top > 0) {
                    Point curr = stack[--top];
                    uint8_t curr_r = curr.r;
                    uint8_t curr_c = curr.c;

                    if (curr_r < min_r) min_r = curr_r;
                    if (curr_r > max_r) max_r = curr_r;
                    if (curr_c < min_c) min_c = curr_c;
                    if (curr_c > max_c) max_c = curr_c;

                    uint8_t weight = 1 + get_neigbours(frame, curr_r, curr_c, 1);

                    sum_weighted_r += (curr_r * weight);
                    sum_weighted_c += (curr_c * weight);
                    total_weight += weight;
                    island_size++;

                    uint8_t dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
                    uint8_t dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

                    for (uint8_t i = 0; i < 8; i++) {
                        uint8_t nr = curr_r + dr[i];
                        uint8_t nc = curr_c + dc[i];

                        if (nr < 8 && nc < 8) {
                            if (get_value(frame, nr, nc) == 1 && !(visited[nr] & (1 << (7 - nc)))) {
                                visited[nr] |= (1 << (7 - nc));
                                stack[top++] = (Point){nr, nc};
                            }
                        }
                    }
                }

                // liczy środek największej wyspy
                if (island_size > max_size) {
                    second_max_size = max_size;
                    max_size = island_size;
                    
                   float weighted_center_r = sum_weighted_r / total_weight;
                    float weighted_center_c = sum_weighted_c / total_weight;
                    float midpoint_r = (min_r + max_r) / 2.0f;
                    float midpoint_c = (min_c + max_c) / 2.0f;

                    best_diff_r = weighted_center_r - midpoint_r;
                    best_diff_c = weighted_center_c - midpoint_c;
                    if (DEBUG) {
	                    best_weighted_center_r = weighted_center_r;
	                    best_weighted_center_c = weighted_center_c;
	                    best_min_r = min_r;
	                    best_max_r = max_r;
	                    best_min_c = min_c;
	                    best_max_c = max_c;
                    }

                } else if (island_size > second_max_size) {
                    second_max_size = island_size; 
                }
            }
        }
    }

    if (max_size == 0) return 4; // nie ma "wyspy" zwróć X

    if (second_max_size > 0 && (max_size - second_max_size) <= 1) {
        if (DEBUG) printf("Wykryto dwie wyspy o podobnej wielkosci (Wyspa 1: %d, Wyspa 2: %d). Zwracam X.\n", max_size, second_max_size);
        return 4;
    }

    if (DEBUG) {
	    printf("Brzegi nawiększej wyspy - wiersze: [%d, %d] | Kolumny: [%d, %d]\n", best_min_r, best_max_r, best_min_c, best_max_c);
	    printf("Środek ciężkości nawiększej wyspy - (y, x): (%.2f, %.2f)\n", best_weighted_center_r, best_weighted_center_c);
    }

    // determinuje kierunek wyspy
    if (max_size == 0) return 4; // nie ma "wyspy" zwróć X

    float abs_r = best_diff_r < 0 ? -best_diff_r : best_diff_r;
    float abs_c = best_diff_c < 0 ? -best_diff_c : best_diff_c;

    if (abs_r < 0.1f && abs_c < 0.1f) return 4; 

    if (abs_r > abs_c) { 
        if (best_diff_r < 0) return 1; // Punkt ciężkości w górze
        else return 4; // Punkt ciężkości w dole - zróć X
    } else { 
        if (best_diff_c < 0) return 2; // Punkt ciężkości w lewo
        else return 3; // Punkt ciężkości w prawo
    }
}