#ifndef __include_assembleur_enum_h__
#define __include_assembleur_enum_h__

/* Définition des enum/variables */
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

#endif