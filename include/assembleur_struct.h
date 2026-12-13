#ifndef __include_assembleur_struct_h__
#define __include_assembleur_struct_h__

#include "include_commun.h"
#include "assembleur_enum.h"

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

#endif