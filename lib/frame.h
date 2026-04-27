#ifndef FRAME_H
#define FRAME_H

#include <stdio.h>
#include <stdint.h>
#include "error.h"
#include "formats.h"

struct Frame {
    uint8_t matrix[8];            // tablica binarna matrycy 8x8
    uint8_t original_matrix[8];   // tablica binarna matrycy 8x8
};

void process_frame(struct Frame * frame); // funkcja przetwórz ramkę zautomatyzowane wykorzystanie poniższych funkcji
void init_frame(struct Frame * frame); // kopiuje matrix to original_matrix
void merge_gaps(struct Frame * frame); // skleja dziury między jedynkami
void remove_noise(struct Frame * frame); // usuwa pojedyncze jedynki
void print_frame(struct Frame * frame); // printuje ładnie tablicę
void switch_value(struct Frame * frame, uint8_t y, uint8_t x); // ustawia wartość w podanym indexie
uint8_t get_value(struct Frame * frame, uint8_t y, uint8_t x); // zwraca wartość dla y,x tak jakby była to tablica 2D

uint8_t get_neigbours(struct Frame * frame, uint8_t y, uint8_t x, uint8_t count_if_cross); // zwraca ilość sąsiadów dla wybranego elementu
uint8_t is_patchable_hole(struct Frame * frame, uint8_t y, uint8_t x); // zwraca czy pole da się załatać za pomocą merge_gaps() 

// analizuje ramkę znajduje największą wyspę i znajduje jej kierunek
// zwraca 1-góra; 2-lewo; 3-prawo; 4-X 
uint8_t analyze_frame(struct Frame * frame);

#endif