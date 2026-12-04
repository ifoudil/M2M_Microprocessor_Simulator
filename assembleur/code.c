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

typedef enum {
    space = ' ',
    tab = '\t'
} whitespace;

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

char read_adressage(char *buffer) {
    if (buffer[0] == '&') {
        return op_direct;
    } else if (buffer[0] == '#') {
        return op_indexe;
    } else if (buffer[0] == '*') {
        return op_indirect;
    } else {
        return op_symbole;
    }
}

int read_symbol(char *buffer) {
    int valeur;
    if (buffer[0] == '&' || buffer[0] == '#' || buffer[0] == '*') {
        buffer++; 
    }
    if (sscanf(buffer, "%d", &valeur) != 1) {
        return 0;
    }
    return valeur;
}

char read_assembler_file(char *name_file) {
    
    FILE *f = fopen(name_file, "r");
    if (f == NULL) {
        perror("Erreur ouverture fichier");
        return EXIT_FAILURE;
    }

    char buffer[256];
    char label[31];
    char mnemonique[31];
    char txt_op[31];

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        if(buffer[0] != '*') {
            if (isspace((unsigned char)buffer[0])) {
                if (sscanf(buffer, "%30s %30s", mnemonique, txt_op) == 2) {
                    adressage ad = read_adressage(txt_op);
                    int valeur = read_symbol(txt_op);
                    printf("Mnemonique : %s\n", mnemonique);
                    printf("Operande : %s\n", txt_op);
                    printf("Adressage : %c\n", ad);
                    printf("Valeur : %d\n", valeur);
                }
            } else {
                if (sscanf(buffer, "%30s %30s %30s", label, mnemonique, txt_op) == 3) {
                    adressage ad = read_adressage(txt_op);
                    int valeur = read_symbol(txt_op);
                    printf("Label : %s\n", label);
                    printf("Mnemonique : %s\n", mnemonique);
                    printf("Operande : %s\n", txt_op);
                    printf("Adressage : %c\n", ad);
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
        case op_direct: return 0b01;
        case op_indexe: return 0b11;
        case op_indirect: return 0b10;
        case op_symbole: return 0b00;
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

char *convert_to_binary_value(int val) {
    static char result[10];
    unsigned int n = (unsigned int)val;
    for (int i = 8; i >= 0; i--) {
        result[i] = (n & 1) + '0';
        n = n >> 1;
    }
    result[9] = '\0';
    return result;
}

char *convert_to_binary_instruction(instruction *inst) {
    static char result[17];
    char *val = convert_to_binary_value(inst->op.symbol);
    for (int i = 0; i < 9; i++) {
        result[i] = val[i];
    }
    unsigned int ad = convert_to_binary_op(inst->op.ad);
    for (int i = 0; i < 2; i++) {
        result[9 + i] = ((ad >> (1 - i)) & 1) + '0';
    }
    unsigned int mn = convert_to_binary_mnemonique(inst->mn);
    for (int i = 0; i < 5; i++) {
        result[11 + i] = ((mn >> (4 - i)) & 1) + '0';
    }
    result[16] = '\0';
    return result;
}

void read_white_space() {

}

int main() { 

    operande *op1 = create_operand(op_direct, 5);

    instruction *inst1 = create_instruction("", STA, *op1);

    printf("Instruction : %d %d %d", inst1->mn, inst1->op.ad, inst1->op.symbol);

    read_assembler_file("test.m2m");

    printf("Valeur binaire : %s\n", convert_to_binary_value(7));
    printf("Instruction binaire : %s\n", convert_to_binary_instruction(inst1));

}