#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum {
    LDA = 'LDA',
    STA = 'STA',
    ADA = 'ADA',
    SBA = 'SBA',
    LDX = 'LDX',
    STX = 'STX',
    ADX = 'ADX',
    SBX = 'SBX',
    CPA = 'CPA',
    CPX = 'CPX',
    BRI = 'BRI',
    BZT = 'BZT',
    BZF = 'BZF',
    BNT = 'BNT',
    BNF = 'BNF',
    INP = 'INP',
    OUT = 'OUT',
    STP = 'STP',
    NOP = 'NOP'
} mnemonique;

typedef enum {
    op_direct = '&',
    op_indexe = '#',
    op_indirect = '*',
    op_symbole = ' '
} adressage;

char *label;

int symbol = '0';

typedef struct {
    adressage ad;
    int symbol;
} operande;

typedef struct {
    char *label;
    mnemonique mn;
    operande op;
} instruction;


typedef struct instruction *instructions;


instruction *create_instruction(char *l, mnemonique a, operande b) {
    instruction *ins = malloc(sizeof(instruction));

    if(ins == NULL) {
        return NULL;
    }

    if(l != NULL) {
        ins->label = l;
    }

    ins->mn = a;
    ins->op = b;
    return ins;
}

operande *create_operand(adressage a, int val) {
    operande *op = malloc(sizeof(operande));

    if(op == NULL) {
        return NULL;
    }

    op->ad = a;
    op->symbol = val;
    return op;
}

char read_assembler_file(char *name_file) {
    
    FILE *f = fopen(name_file, "r");
    if (f == NULL) {
        perror("Erreur ouverture fichier");
        return EXIT_FAILURE;
    }

    fprintf(f, "Fichier ouvert");

    char buffer[256];
    char label[4];
    char mnemonique[3];
    int valeur;

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        if(buffer[0] != '*') {
            if (isspace((unsigned char)buffer[0])) {
                if (sscanf(buffer, "%30s %d", mnemonique, &valeur) == 2) {
                    printf("Mnemonique : %s\n", mnemonique);
                    printf("Valeur : %d\n", valeur);
                }
            } else {
                if (sscanf(buffer, "%30s %s %s %d", label, mnemonique, &valeur) == 3) {
                    printf("Label : %s\n", label);
                    printf("Mnemonique : %s\n", mnemonique);
                    printf("Valeur : %d\n", valeur);
                }
            }
        }
        printf("Ligne : '%s'\n", buffer);
    }

    if (fclose(f) != 0) {
        perror("Erreur fermeture fichier");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

unsigned int convert_to_binary_op(adressage op) {
    switch (op) {
        case op_direct: return 01;
        case op_indexe: return 11;
        case op_indirect: return 10;
        case op_symbole: return 00;
    }
    return 0;

}

unsigned int convert_to_binary_mnemonique(mnemonique mn) {
    switch(mn) {
        case LDA: return 0b00000;
        case STA: return 0b00001;
        case ADA: return 0b00010;
        case SBA: return 0b00011;
        case LDX: return 0b00100;
        case STX: return 0b00101;
        case ADX: return 0b00110;
        case SBX: return 0b00111;
        case CPA: return 0b01000;
        case CPX: return 0b01001;
        case BRI: return 0b01010;
        case BZT: return 0b01011;
        case BZF: return 0b01100;
        case BNT: return 0b01101;
        case BNF: return 0b01110;
    }
    return 0;
}

void read_white_space() {}

void read_operand() {

}

void read_symbol() {

}

void read_symbol() {

}

int main() { 

    operande *op1 = create_operand(op_direct, 5);

    instruction *inst1 = create_instruction("", STA, *op1);

    printf("Instruction : %d %d %d", inst1->mn, inst1->op);

    read_assembler_file("test.m2m");
}