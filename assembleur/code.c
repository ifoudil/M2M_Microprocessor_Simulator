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

typedef enum {
    type_inst,
    type_dir
} type_ligne;

typedef enum {
    dir_dat = 'DAT',
    dir_var = 'VAR',
    dir_con= 'CON'
} type_directive;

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
    char operand_txt[31];
} instruction;


typedef struct instruction *instructions;

typedef struct programme{
    instruction *instr;
    struct programme *next;
} programme;

typedef struct directive {
    char *label;
    type_directive dir;
    int nb;
    struct directive *next;
} directive;

typedef struct {
    programme *instructions;
    directive *directives;
} programme_directives;

typedef struct table_symboles {
    char *label;
    int valeur;
    struct table_symboles *next;
} table_symboles;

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

directive *insert_queue_directive(directive *liste, directive *new_dir) {

    if(new_dir == NULL) {
        return liste;
    }

    if (liste == NULL) {
        return new_dir;
    }

    directive *tmp = liste;

    while(tmp->next != NULL) {
        tmp = tmp->next;
    }

    tmp->next = new_dir;

    return liste;
}

table_symboles *insert_queue_table(table_symboles *t, table_symboles *new_t) {
    if (new_t == NULL) {
        return t;
    }
    if (t == NULL) {
        return new_t;
    }
    table_symboles *tmp = t;
    while (tmp->next != NULL) {
        tmp = tmp->next;
    }
    tmp->next = new_t;
    return t;
}

instruction *create_instruction(char *l, mnemonique a, operande b) {
    instruction *ins = malloc(sizeof(instruction));

    if(ins == NULL) {
        return NULL;
    }

    if(l != NULL) {
        ins->label = malloc(strlen(l) + 1);
        strcpy(ins->label, l);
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

directive *create_directive(char *l, type_directive type, int nb) {
    directive *dir = malloc(sizeof(directive));

    if(dir == NULL) {
        return NULL;
    }
    if (l != NULL) {
        dir->label = malloc(strlen(l) + 1);
        strcpy(dir->label, l);
    }
    dir->dir = type;
    dir->nb = nb;
    dir->next = NULL;

    return dir;
}

table_symboles *create_table(char *l, int valeur) {
    table_symboles *table = malloc(sizeof(table_symboles));
    if (table == NULL) {
        return NULL;
    }
    table->label = malloc(strlen(l) + 1);
    table->valeur = valeur;
    table->next = NULL;
    return table;
}

table_symboles *insert_queue_table_symboles(table_symboles *table, char *label, int valeur) {
    table_symboles *new = malloc(sizeof(table_symboles));
    if (new == NULL) {
        return table;
    }
    new->label = malloc(strlen(label) + 1);
    strcpy(new->label, label);
    new->valeur = valeur;
    new->next = NULL;

    if (table == NULL) {
        return new;
    }

    table_symboles *tmp = table;
    while (tmp->next != NULL) {
        tmp = tmp->next;
    }
    tmp->next = new;

    return table;
}

table_symboles *create_table_symboles(directive *liste) {
    table_symboles *table = NULL;
    while (liste != NULL) {
        table = insert_queue_table_symboles(table, liste->label, liste->nb);
        liste = liste->next;
    }
    return table;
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

type_directive read_type_directive(char *dir) {
    if (strcmp(dir, "DAT") == 0) {
        return dir_dat;
    }
    else if (strcmp(dir, "VAR") == 0) {
        return dir_var;
    }
    else if (strcmp(dir, "CON") == 0) {
        return dir_con;
    }

    return 0;
}

type_ligne read_ligne(char *buffer) {
    if (read_type_directive(buffer) != 0) {
        return type_dir;
    } 
    if (read_mnemonique(buffer) != -1) {
        return type_inst;
    }
    return -1;
}

table_symboles *in_table(table_symboles *table, char *label) {
    table_symboles *tmp = table;
    while (tmp != NULL) {
        if (strcmp(tmp->label, label) == 0) {
            return tmp;
        }
        tmp = tmp->next;
    }
    return NULL;
}

int lire_valeur_operande(char *buffer, table_symboles *table, int *valeur) {
    char *txt = buffer;
    if (txt[0] == '&' || txt[0] == '#' || txt[0] == '*') {
        txt++;
    }
    if (sscanf(txt, "%d", valeur) == 1) {
        return 1;
    } else {
        table_symboles *symbole = in_table(table, txt);
        if (symbole != NULL) {
            *valeur = symbole->valeur;
            return 1;
        } else {
            printf("Erreur : symbole '%s' non défini.\n", txt);
            return 0;
        }
    }
}

programme_directives read_assembler_file(char *name_file) {
    
    FILE *f = fopen(name_file, "r");
    if (f == NULL) {
        perror("Erreur ouverture fichier");
    }

    char buffer[256];
    char label[31];
    char txt[31];
    char txt_op[31];

    programme_directives resultat;
    resultat.instructions = NULL;
    resultat.directives = NULL;
    table_symboles *table = NULL;

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        if(buffer[0] != '*') {
            if (isspace((unsigned char)buffer[0])) {
                if (sscanf(buffer, "%30s %30s", txt, txt_op) == 2) {
                    type_ligne type = read_ligne(txt);
                    if (type == type_inst) {
                        mnemonique mn = read_mnemonique(txt);
                        adressage ad = read_adressage(txt_op);
                        int valeur = read_symbol(txt_op);
                        if (!lire_valeur_operande(txt_op, table, &valeur)) {
                                continue;
                        }

                        operande *op = create_operand(ad, valeur);
                        instruction *instr = create_instruction("", mn, *op);
                        strcpy(instr->operand_txt, txt_op);
                        resultat.instructions = insert_queue_instruction_programme(resultat.instructions, instr);

                        printf("Mnemonique : %s\n", txt);
                        printf("Operande : %s\n", txt_op);
                        printf("Adressage : %c\n", ad);
                        printf("Valeur : %d\n", valeur);
                    }
                }
            } else {
                if (sscanf(buffer, "%30s %30s %30s", label, txt, txt_op) == 3) {
                    type_ligne type = read_ligne(txt);
                    if (type == type_inst) {
                        adressage ad = read_adressage(txt_op);
                        int valeur = read_symbol(txt_op);
                        if (!lire_valeur_operande(txt_op, table, &valeur)) {
                            continue;
                        }

                        mnemonique mn = read_mnemonique(txt);
                        operande *op = create_operand(ad, valeur);
                        instruction *instr = create_instruction(label, mn, *op);
                        strcpy(instr->operand_txt, txt_op);
                        resultat.instructions = insert_queue_instruction_programme(resultat.instructions, instr);

                        printf("Label : %s\n", label);
                        printf("Mnemonique : %s\n", txt);
                        printf("Operande : %s\n", txt_op);
                        printf("Adressage : %c\n", ad);
                        printf("Valeur : %d\n", valeur);
                    } else if (type == type_dir) {
                        type_directive dir = read_type_directive(txt);
                        int valeur = read_symbol(txt_op);
                        directive *new_dir = create_directive(label, dir, valeur);
                        resultat.directives = insert_queue_directive(resultat.directives, new_dir);
                        table = insert_queue_table_symboles(table, label, valeur);

                        printf("Label : %s\n", label);
                        printf("Directive : %s\n", txt);
                        printf("Valeur : %d\n", valeur);
                    }
                }
            }
        }
        printf("Ligne : '%s'\n", buffer);
    }

    if (fclose(f) != 0) {
        perror("Erreur fermeture fichier");
    }

    return resultat;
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

unsigned int convert_to_binary_value(int val) {
    return (unsigned int)val & 0x1FF;
}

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

    programme_directives p = read_assembler_file("test.m2m");

    while (p.instructions != NULL) {
        printf("Le programme - label : %s mnemo : %d adressage : %c symbol : %d\n",
            p.instructions->instr->label,
            p.instructions->instr->mn,
            p.instructions->instr->op.ad,
            p.instructions->instr->op.symbol);

        p.instructions = p.instructions->next;
    }

    programme_directives p2 = read_assembler_file("/mnt/c/Users/el-ja/Desktop/Cours/FIP1AS5/INF150/M2M_Microprocessor_Simulator/examples2-le/examples2-le/addition_dir.m2m");

    while (p2.instructions != NULL) {
        printf("Le programme - label : %s mnemo : %d adressage : %c symbol : %d\n",
            p2.instructions->instr->label,
            p2.instructions->instr->mn,
            p2.instructions->instr->op.ad,
            p2.instructions->instr->op.symbol);

        p2.instructions = p2.instructions->next;
    }
    
    while (p2.directives != NULL) {
        printf("La directive - label : %s type : %d valeur : %d\n",
            p2.directives->label,
            p2.directives->dir,
            p2.directives->nb);

        p2.directives = p2.directives->next;
    }

    printf("\nValeur binaire : ");
    display_bin(convert_to_binary_value(-7), 9);

    printf("\nValeur instruction : ");
    display_bin(convert_to_binary_instruction(inst1), 16);
    printf("\n");

}