#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Définition des enum/variables */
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

/* définition des structures */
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
    int valeur_affectee;
    struct table_symboles *next;
} table_symboles;

/* Insertion des intructions via la structure programme pour avoir l'ensemble des instructions avec gestion des différents cas
 * Arguments : programme qui contient l'ensemble des instructions et new_instr qui représente la nouvelle instruction à ajouter
 * Valeur : retourne le programme complété ou seulement la nouvelle instruction si prog est vide */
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

/* Insertion des directives via la structure directive pour avoir l'ensemble des directives avec gestion des différents cas
 * Arguments : directive et new_dir qui représente la nouvelle directive à ajouter à la fin
 * Valeur : retourne la directive */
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

/* Creation d'une instruction
 * Arguments : un potentiel label, une mnemonique et une operande
 * Valeur : retourne la nouvelle instrution créée */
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

/* Creation d'une operande
 * Arguments : un adressage et une valeur
 * Valeur : retourne la nouvelle operande créée */
operande *create_operand(adressage a, int val) {
    operande *op = malloc(sizeof(operande));

    if(op == NULL) {
        return NULL;
    }

    op->ad = a;
    op->symbol = val;
    return op;
}

/* Creation d'une directive
 * Arguments : un label, un type de directive (VAR, CON, DAT) et une valeur
 * Valeur : retourne la nouvelle directive créée */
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

/* Creation d'un seul élément de la table des symboles
 * Arguments : un label et une valeur
 * Valeur : retourne la nouvelle table des symboles */
table_symboles *create_table(char *l, int valeur) {
    table_symboles *table = malloc(sizeof(table_symboles));
    if (table == NULL) {
        return NULL;
    }
    table->label = malloc(strlen(l) + 1);
    if (table->label == NULL) {
        free(table);
        return NULL;
    }
    strcpy(table->label, l);
    table->valeur = valeur;
    table->valeur_affectee = 0;
    table->next = NULL;
    return table;
}

/* Fonction pour vérification de la présence d'un symbole dans la table des symboles avec utilisation de la fonction strcmp
 * Arguments : la table et le label à retrouver dans la table
 * Valeur : retourne la valeur associée au label si trouvé, sinon rien */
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

/* Insertion des symboles via la structure table_symboles pour avoir l'ensemble des symboles
 * Arguments : table_symboles, le label et la valeur qui correspond à si oui (1) la valeur est affectée et 0 sinon (suite aux directives avec les labels)
 * Valeur : retourne la table_symboles complétée */
table_symboles *insert_queue_table_symboles(table_symboles *table, char *label, int valeur) {
    table_symboles *existe = in_table(table, label);
    if (existe != NULL) {
        existe->valeur = valeur;
        existe->valeur_affectee = 1;
        return table;
    }
    table_symboles *new = create_table(label, valeur);
    if (new == NULL) {
        return table;
    }
    new->valeur_affectee = 1;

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

/* Creation de la table des symboles
 * Arguments : une directive
 * Valeur : retourne la nouvelle table des symboles */
table_symboles *create_table_symboles(directive *liste) {
    table_symboles *table = NULL;
    int nomb = 3;
    while (liste != NULL) {
        if (liste->dir == dir_con) {
            table = insert_queue_table_symboles(table, liste->label, liste->nb);
        } else {
            if (liste->label[0] != '\0') {
                table = insert_queue_table_symboles(table, liste->label, nomb);
            }
            if (liste->dir == dir_var) {
                nomb++;
            } else if (liste->dir == dir_dat) {
                nomb = nomb + liste->nb;
            }
        }
        liste = liste->next;
    }
    return table;
}

/* Identifier le type d'adressage
 * Arguments : une chaine de caractère buffer
 * Valeur : retourne le type d'adressage */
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

/* Modification des mnemoniques en char pour l'affichage
 * Arguments : un mnemonique
 * Valeur : retourne la chaine de caractères associée */
char *mnemonique_to_string(mnemonique mn) {
    switch (mn) {
        case LDA: return "LDA";
        case STA: return "STA";
        case ADA: return "ADA";
        case SBA: return "SBA";
        case LDX: return "LDX";
        case STX: return "STX";
        case ADX: return "ADX";
        case SBX: return "SBX";
        case CPA: return "CPA";
        case CPX: return "CPX";
        case BRI: return "BRI";
        case BZT: return "BZT";
        case BZF: return "BZF";
        case BNT: return "BNT";
        case BNF: return "BNF";
        case INP: return "INP";
        case OUT: return "OUT";
        case STP: return "STP";
        case NOP: return "NOP";
    }
    return NULL;
}

/* Lire la valeur numérique d'une opérande
 * Arguments : une chaine de caractère buffer
 * Valeur : retourne la valeur numérique de l'opérande ou 0 si aucune valeur numérique n'est trouvée */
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

/* Lire le mnemonique
 * Arguments : une chaine de caractère mnemonique
 * Valeur : retourne le mnemonique associé */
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

/* Lire le type de directive
 * Arguments : une chaine de caractère directive
 * Valeur : retourne le type de directive */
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

/* Reconnaissance du type de ligne (directive ou instruction)
 * Arguments : une chaine de caractère
 * Valeur : retourne le type de ligne (directive ou instruction) */
type_ligne read_ligne(char *buffer) {
    if (read_type_directive(buffer) != 0) {
        return type_dir;
    } 
    if (read_mnemonique(buffer) != -1) {
        return type_inst;
    }
    return -1;
}

/* Récupérer la valeur d'une opérande
 * Arguments : une chaine de caractères (operande), une table des symboles et une valeur
 * Valeur : retourne 1 si valeur trouvée, 0 sinon */
int lire_valeur_operande(char *buffer, table_symboles *table, int *valeur) {
    char *txt = buffer;
    if (txt[0] == '&' || txt[0] == '#' || txt[0] == '*') {
        txt++;
    }
    if (sscanf(txt, "%d", valeur) == 1) {
        return 1;
    }
    table_symboles *symbole = in_table(table, txt);
    if (symbole == NULL) {
        return 0;
    }
    *valeur = symbole->valeur;
    return 1;
}

/* Lecture et analyse du fichier, récupère les instructions et directives, résoud les symboles grâce à la table des symboles
 * Arguments : nom du fichier à lire
 * Valeur : retourne une structure programme_directives avec les instructions et les directives */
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

    while (fgets(buffer, sizeof(buffer), f) != NULL) {
        if(buffer[0] != '*') {
            if (isspace((unsigned char)buffer[0])) {
                if (sscanf(buffer, "%30s %30s", txt, txt_op) == 2) {
                    type_ligne type = read_ligne(txt);
                    if (type == type_inst) {
                        mnemonique mn = read_mnemonique(txt);
                        adressage ad = read_adressage(txt_op);
                        int valeur = 0;

                        operande *op = create_operand(ad, valeur);
                        instruction *instr = create_instruction("", mn, *op);
                        strcpy(instr->operand_txt, txt_op);
                        resultat.instructions = insert_queue_instruction_programme(resultat.instructions, instr);

                        printf("Mnemonique : %s\n", txt);
                        printf("Operande : %s\n", txt_op);
                        printf("Adressage : %c\n", ad);
                        printf("Valeur : %d\n", valeur);
                    } else if (type == type_dir) {
                        type_directive dir = read_type_directive(txt);
                        int valeur = read_symbol(txt_op);

                        directive *new_dir = create_directive("", dir, valeur);
                        resultat.directives = insert_queue_directive(resultat.directives, new_dir);
                    }
                }
            } else {
                if (sscanf(buffer, "%30s %30s %30s", label, txt, txt_op) == 3) {
                    type_ligne type = read_ligne(txt);
                    if (type == type_inst) {
                        adressage ad = read_adressage(txt_op);
                        int valeur = 0;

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

    table_symboles *table = create_table_symboles(resultat.directives);
    programme *prog = resultat.instructions;

    while (prog != NULL) {
        int valeur = 0;
        if (lire_valeur_operande(prog->instr->operand_txt, table, &valeur)) {
            prog->instr->op.symbol = valeur;
        } else {
            printf("Erreur : symbole non trouvé %s\n", prog->instr->operand_txt);
        }
        prog = prog->next;
    }

    prog = resultat.instructions;
    while (prog != NULL) {
        printf("Instruction - Label : %s, Mnemonique : %s, Adressage : %c, Symbol : %d\n", prog->instr->label, mnemonique_to_string(prog->instr->mn), prog->instr->op.ad, prog->instr->op.symbol);
        prog = prog->next;
    }

    return resultat;
}

/* Conversion binaire pour l'adressage
 * Arguments : operande
 * Valeur : retourne le binaire de l'adressage associée */
unsigned int convert_to_binary_op(adressage op) {
    switch (op) {
        case op_direct: return 0b01;
        case op_indexe: return 0b11;
        case op_indirect: return 0b10;
        case op_symbole: return 0b00;
    }
    return 0;

}

/* Conversion binaire pour le mnemonique
 * Arguments : mnemonique
 * Valeur : retourne le binaire du mnemonique associé */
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
        case INP: return 0b01111;
        case OUT: return 0b10000;
        case STP: return 0b10001;
        case NOP: return 0b10010;
    }
    return 0;
}

/* Conversion binaire pour la valeur
 * Arguments : valeur
 * Valeur : retourne le binaire de la valeur associée */
unsigned int convert_to_binary_value(int val) {
    return (unsigned int)val & 0x1FF;
}

/* Conversion binaire pour l'instruction
 * Arguments : instruction
 * Valeur : retourne le binaire de l'instruction avec l'utilisation des autres fonctions de conversion binaire */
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

/* Ecriture dans le fichier
 * Arguments : programme avec les instructions et fichier
 * Valeur : Ecris dans le fichier le binaire */
void ecrire_fichier_binaire(programme *prog, char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "wb");
    if (f == NULL) {
        perror("Erreur ouverture fichier binaire");
        return;
    }

    while (prog != NULL) {
        uint16_t instruction = (uint16_t)convert_to_binary_instruction(prog->instr);
        fwrite(&instruction, sizeof(uint16_t), 1, f);
        prog = prog->next;
    }

    fclose(f);
}

void read_white_space() {

}

/* Représentation binaire
 * Arguments : nombre et un nombre de bit
 * Valeur : ne retourne rien, affiche le nombre en binaire */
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
        printf("Le programme - label : %s mnemo : %s adressage : %c symbol : %d\n",
            p.instructions->instr->label,
            mnemonique_to_string(p.instructions->instr->mn),
            p.instructions->instr->op.ad,
            p.instructions->instr->op.symbol);

        p.instructions = p.instructions->next;
    }

    programme_directives p2 = read_assembler_file("/mnt/c/Users/el-ja/Desktop/Cours/FIP1AS5/INF150/M2M_Microprocessor_Simulator/examples2-le/examples2-le/addition_dir.m2m");

    while (p2.instructions != NULL) {
        printf("Le programme - label : %s mnemo : %s adressage : %c symbol : %d\n",
            p2.instructions->instr->label,
            mnemonique_to_string(p2.instructions->instr->mn),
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

    programme_directives p3 = read_assembler_file("/mnt/c/Users/el-ja/Desktop/Cours/FIP1AS5/INF150/M2M_Microprocessor_Simulator/examples2-le/examples2-le/array2.m2m");
    while (p3.instructions != NULL) {
        printf("Le programme - label : %s mnemo : %s adressage : %c symbol : %d\n",
            p3.instructions->instr->label,
            mnemonique_to_string(p3.instructions->instr->mn),
            p3.instructions->instr->op.ad,
            p3.instructions->instr->op.symbol);

        p3.instructions = p3.instructions->next;
    }
    
    while (p3.directives != NULL) {
        printf("La directive - label : %s type : %d valeur : %d\n",
            p3.directives->label,
            p3.directives->dir,
            p3.directives->nb);

        p3.directives = p3.directives->next;
    }

    printf("\nValeur binaire : ");
    display_bin(convert_to_binary_value(-7), 9);

    printf("\nValeur instruction : ");
    display_bin(convert_to_binary_instruction(inst1), 16);
    printf("\n");

}