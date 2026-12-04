#include <stdio.h>
#include <stdint.h>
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

typedef struct programme{
    instruction *instr;
    struct programme *next;
} programme;

programme *insert_queue_instruction_programme(programme *prog, instruction *new_instr) {
    programme *elt;
    programme *new_node;

    new_node = malloc(sizeof(programme));

    if(new_node == NULL) {
        return prog;
    }

    if(prog == NULL) {
        new_node->instr = new_instr;
        new_node->next = NULL;
        return new_node;
    }

    new_node->instr = new_instr;
    new_node->next = NULL;

    elt = prog;

    while(elt->next != NULL) {
        elt = elt->next;
    }

    elt->next = new_node;

    return prog;
}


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

mnemonique read_mnemonique(char *mn) {
    if (strcmp(mn, "LDA") == 0) {
        return LDA;
    }
    else if (strcmp(mn, "STA") == 0) {
        return STA;
    }
    else if (strcmp(mn, "ADA") == 0) {
        return ADA;
    } 
    else if (strcmp(mn, "SBA") == 0) {
        return SBA;
    }
    else if (strcmp(mn, "LDX") == 0) {
        return LDX;
    }
    else if (strcmp(mn, "STX") == 0) {
        return STX;
    }
    else if (strcmp(mn, "ADX") == 0) {
        return ADX;
    } 
    else if (strcmp(mn, "SBX") == 0) {
        return SBX;
    }
    else if (strcmp(mn, "CPA") == 0) {
        return CPA;
    }
    else if (strcmp(mn, "CPX") == 0) {
        return CPX;
    } 
    else if (strcmp(mn, "BRI") == 0) {
        return BRI;
    }
    else if (strcmp(mn, "BZT") == 0) {
        return BZT;
    }
    else if (strcmp(mn, "BZF") == 0) {
        return BZF;
    }
    else if (strcmp(mn, "BNT") == 0) {
        return BNT;
    } 
    else if (strcmp(mn, "BNF") == 0) {
        return BNF;
    }
    else if (strcmp(mn, "INP") == 0) {
        return INP;
    }
    else if (strcmp(mn, "OUT") == 0) {
        return OUT;
    }
    else if (strcmp(mn, "STP") == 0) {
        return STP;
    } 
    else if (strcmp(mn, "NOP") == 0) {
        return NOP;
    }

    return -1;
}

programme *read_assembler_file(char *name_file) {
    
    FILE *f = fopen(name_file, "r");
    if (f == NULL) {
        perror("Erreur ouverture fichier");
    }

    char buffer[256];
    char label[31];
    char txt_mnemonique[31];
    char txt_op[31];

    programme *prog = NULL;

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        if(buffer[0] != '*') {
            if (isspace((unsigned char)buffer[0])) {
                if (sscanf(buffer, "%30s %30s", txt_mnemonique, txt_op) == 2) {
                    adressage ad = read_adressage(txt_op);
                    int valeur = read_symbol(txt_op);
                    mnemonique mn = read_mnemonique(txt_mnemonique);
                    operande *op = create_operand(ad, valeur);
                    instruction *instr = create_instruction("", mn, *op);
                    prog = insert_queue_instruction_programme(prog, instr);
                    

                    printf("Mnemonique : %s\n", txt_mnemonique);
                    printf("Operande : %s\n", txt_op);
                    printf("Adressage : %c\n", ad);
                    printf("Valeur : %d\n", valeur);
                }
            } else {
                if (sscanf(buffer, "%30s %30s %30s", label, txt_mnemonique, txt_op) == 3) {
                    adressage ad = read_adressage(txt_op);
                    int valeur = read_symbol(txt_op);
                    mnemonique mn = read_mnemonique(txt_mnemonique);
                    operande *op = create_operand(ad, valeur);
                    instruction *instr = create_instruction(label, mn, *op);
                    prog = insert_queue_instruction_programme(prog, instr);

                    printf("Label : %s\n", label);
                    printf("Mnemonique : %s\n", txt_mnemonique);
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
    }

    return prog;
}

// unsigned int convert_to_binary_op(adressage op) {
//     switch (op) {
//         case op_direct: return 0b01;
//         case op_indexe: return 0b11;
//         case op_indirect: return 0b10;
//         case op_symbole: return 0b00;
//     }
//     return 0;

// }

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

// char *convert_to_binary_value(int val) {
//     static char result[10];
//     unsigned int n = (unsigned int)val;
//     for (int i = 8; i >= 0; i--) {
//         result[i] = (n & 1) + '0';
//         n = n >> 1;
//     }
//     result[9] = '\0';
//     return result;
// }

unsigned int convert_to_binary_value(int val) {
    return (unsigned int)val & 0x1FF;
}

// char *convert_to_binary_instruction(instruction *inst) {
//     static char result[17];
//     char *val = convert_to_binary_value(inst->op.symbol);
//     for (int i = 0; i < 9; i++) {
//         result[i] = val[i];
//     }
//     unsigned int ad = convert_to_binary_op(inst->op.ad);
//     for (int i = 0; i < 2; i++) {
//         result[9 + i] = ((ad >> (1 - i)) & 1) + '0';
//     }
//     unsigned int mn = convert_to_binary_mnemonique(inst->mn);
//     for (int i = 0; i < 5; i++) {
//         result[11 + i] = ((mn >> (4 - i)) & 1) + '0';
//     }
//     result[16] = '\0';
//     return result;
// }

unsigned int convert_to_binary_instruction(instruction *inst) {
    unsigned int result = 0;
    
    unsigned int val = convert_to_binary_value(inst->op.symbol);
    for (int i = 0; i < 9; i++) {
        result = (result << 1) | ((val >> (8 - i)) & 1);
    }

    unsigned int ad = convert_to_binary_op(inst->op.ad);
    for (int i = 0; i < 2; i++) {
        result = (result << 1) | ((ad  >> (1 - i)) & 1);
    }

    unsigned int mn = convert_to_binary_mnemonique(inst->mn);
    for (int i = 0; i < 5; i++) {
        result = (result << 1) | ((mn >> (4 - i)) & 1);
    }

    return result;
}

void read_white_space() {

}

void display_bin(unsigned int n, int nb_bit) {
    for(int i = nb_bit -1; i >= 0; i--) {
        putchar(((n >> i) & 1) + '0');
    }
}

int main() { 

    operande *op1 = create_operand(op_direct, 5);

    instruction *inst1 = create_instruction("", STA, *op1);

    printf("Instruction : %d %d %d", inst1->mn, inst1->op.ad, inst1->op.symbol);

    programme *p = read_assembler_file("test.m2m");

    while (p != NULL) {
        printf("Le programme - label : %s mnemo : %d adressage : %c symbol : %d\n",
            p->instr->label,
            (int)p->instr->mn,
            (char)p->instr->op.ad,
            p->instr->op.symbol);

        p = p->next;
    }
    
    read_assembler_file("test.m2m");

    printf("\nValeur binaire : ");
    display_bin(convert_to_binary_value(-7), 9);

    printf("\nValeur instruction : ");
    display_bin(convert_to_binary_instruction(inst1), 16);

}