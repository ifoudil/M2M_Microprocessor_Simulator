#ifndef __include_simulateur_struct_h__
#define __include_simulateur_struct_h__
#define MEM_SIZE 512

#include <stdint.h>
#include <stdbool.h>

/* Définition des enum/variables */
typedef struct {
    uint16_t memory[MEM_SIZE];
    int16_t ir;
    int16_t acc;
    int16_t xr;
    int16_t sr;
    int16_t pc;
    bool n;
    bool z;
} central_unit;

#endif