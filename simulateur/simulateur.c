#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define MEM_SIZE 512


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

unsigned int recover_mnemonique(unsigned int instr) {
   return (unsigned int) instr &0x1F; // On recupère les 5 derniers bits (correspondant au mnemonique)
}

unsigned int recover_symbol_value(unsigned int instr) {
    return (unsigned int) (instr >> 7) &0x1FF; // Décalage de 7 cases -> être niveau des val et récupéré les 9 bits correspondant a cette val
}

unsigned int recover_adressage(unsigned instr) {
    return (unsigned int) (instr >> 5) &0x3;
}

/* Charge un fichier binaire en mémoire 
 * Arguments : name_file (nom du fichier) et memory (tableur mémoire de taille MEM_SIZE = 512)
 * Valeur : nombre de mot chargé en mémoire = nombre d'instruction chargé dans la mémoire */
int read_binary_program_file(char *name_file, uint16_t memory[]) {
    FILE *f = fopen(name_file, "r");
    uint16_t word;
    int size = sizeof(uint16_t);
    int i = 0;

    if(f == NULL) {
        perror("Erreur ouverture fichier");
        return -1;
    }

    /* Tant qu'il est possible de lire un mot (4octets) on boucle*/
    while(fread(&word, size, 1, f) == 1) {
        if(i >= MEM_SIZE) {
            printf("Erreur, la taille du fichier est trop grande pour la mémoire");
            fclose(f);
            return -1;
        }
        memory[i] = word;
        i++;
    }

    fclose(f);
    return i;
}

mnemonique read_mnemonique(unsigned int code) {
    switch (code) {
        case 0: return LDA;
        case 1: return STA;
        case 2: return ADA;
        case 3: return SBA;
        case 4: return LDX;
        case 5: return STX;
        case 6: return ADX;
        case 7: return SBX;
        case 8: return CPA;
        case 9: return CPX;
        case 10: return BRI;
        case 11: return BZT;
        case 12: return BZF;
        case 13: return BNT;
        case 14: return BNF;
        case 15: return INP;
        case 16: return OUT;
        case 17: return STP;
        case 18: return NOP;
        default: return -1;
    }
}

bool check_validity_instruction(mnemonique me, unsigned int addr) {
    if((me == STA || me == STX) && addr == 0) {
        return false;
    } 
    else if((me == INP || me == OUT || me == STP) && addr != 0) {
        return false;
    }

    return true;
}

int main() {
    central_unit cpu = {0};

    unsigned int bin_instr = 0b1101010110110010;
    unsigned int me = recover_mnemonique(bin_instr);
    unsigned int adr = recover_adressage(bin_instr);
    unsigned int syb = recover_symbol_value(bin_instr);

    int nb_words = read_binary_program_file("addition.bin", cpu.memory);

    printf("0b1101010110110010\n");
    printf("mnemonique : %05b\n ", me);
    printf("adressage : %02b\n ", adr);
    printf("symbol : %09b\n ", syb);

    for (int i = 0; i < nb_words; i++) {
        uint16_t instr = cpu.memory[i];
        unsigned int me_bin = recover_mnemonique(instr);
        unsigned int addr_bin = recover_adressage(instr);
        unsigned int val_bin = recover_symbol_value(instr);

        mnemonique me_ass = read_mnemonique(me_bin);

        if((int)me_ass == -1) {
            printf("[%03d] brut=0x%04X | ERREUR CODE-OP (code=%u)\n", i, instr, me_bin);
        } 
        else if(!check_validity_instruction(me_ass, addr_bin)){
            printf("[%03d] brut=0x%04X | ERREUR ADDR-MODE (code=%u, adr=%u)\n", i, instr, me_bin, addr_bin);
        } 
        else {
            printf("[%03d] brut=0x%04X | mnemo=%u | adr=%u | val=%u\n", i, instr, me_bin, addr_bin, val_bin);
        }
    }
    
}