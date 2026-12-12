#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MEM_SIZE 512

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
int read_binary_program_file(char *name_file, unsigned int memory[]) {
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

int main() {
    unsigned int memory[MEM_SIZE] = {0};
    unsigned int bin_instr = 0b1101010110110010;
    unsigned int me = recover_mnemonique(bin_instr);
    unsigned int adr = recover_adressage(bin_instr);
    unsigned int syb = recover_symbol_value(bin_instr);

    int nb_words = read_binary_program_file("addition.bin", memory);

    printf("0b1101010110110010\n");
    printf("mnemonique : %05b\n ", me);
    printf("adressage : %02b\n ", adr);
    printf("symbol : %09b\n ", syb);

    for (int i = 0; i < nb_words; i++) {
        unsigned int instr = memory[i];
        printf("[%03d] brut=0x%04X | mnemo=%u | adr=%u | val=%u\n",
               i,
               instr,
               recover_mnemonique(instr),
               recover_adressage(instr),
               recover_symbol_value(instr));
    }
    
}