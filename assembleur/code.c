#include <stdio.h>
#include <stdlib.h>
#include "test.m2m"


enum mnemonique {
    LDA,
    STA,
    ADA,
    SBA,
    LDX,
    STX,
    ADX,
    SBX,
    CPA,
    CPX,
    BRI,
    BZT,
    BZF,
    BNT,
    BNF,
    INP,
    OUT,
    STP,
    NOP
};

enum operande {
    op_direct = '&',
    op_indexe = '#',
    op_indirect = '*',
    op_symbole = ' '
};

int adressage = '0';

typedef struct {
    enum mnemonique mn;
    enum operande op;
    int adressage;
} instruction;


typedef struct instruction *instructions;

void create_instruction(enum mnemonique a, enum operande b, int addr) {
    instruction *ins = malloc(sizeof(instruction));
    ins->mn = a;
    ins->op = b;
    ins->adressage = addr;
    return ins;
}

char recup_instruction(file f) {


}

int main() { 
    FILE *f = fopen("test.m2m", 'r');
    if (f == NULL) {
        perror("Erreur ouverture fichier");
        return EXIT_FAILURE;
    }

    fprintf(f, "Fichier ouvert");

    char ligne[256];
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        printf("%s", ligne);
    }

    if (fclose(f) != 0) {
        perror("Erreur fermeture fichier");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;

    instruction instruction;

    instruction.mn = LDA;
    instruction.op = op_symbole;
    instruction.adressage = 5;

    printf("Instruction %s %s %s", instruction.mn, instruction.op, instruction.adressage);

}