#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


// void read_binary_instruction() {

// }

unsigned int recover_mnemonique(unsigned int instr) {
   return (unsigned int) instr &0x1F; // on recupère les 5 derniers bits (correspondant au mnemonique)
}

unsigned int recover_symbol_value(unsigned int instr) {
    return (unsigned int) (instr >> 7) &0x1FF; // dacalage de 7 cases -> être niveau des val et récupéré les 9 bits correspondant a cette val
}

unsigned int recover_adressage(unsigned instr) {
    return (unsigned int) (instr >> 5) &0x3;
}

int main() {
    unsigned int bin_instr = 0b1101010110110010;
    unsigned int me = recover_mnemonique(bin_instr);
    unsigned int adr = recover_adressage(bin_instr);
    unsigned int syb = recover_symbol_value(bin_instr);

    printf("0b1101010110110010\n");
    printf("mnemonique : %05b\n ", me);
    printf("adressage : %02b\n ", adr);
    printf("symbol : %09b\n ", syb);
    
}