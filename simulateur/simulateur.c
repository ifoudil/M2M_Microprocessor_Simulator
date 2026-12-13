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


/* Isole le binaire de la mnemonique a partir de l'instruction binaire
 * Arguments : instr encodé sur 16bits (l'instruction en binaire récupéré par ligne de programme)
 * Valeur: binaire de la mnemonique */
unsigned int recover_mnemonique(unsigned int instr) {
   return (unsigned int) instr &0x1F; // On recupère les 5 derniers bits (correspondant au mnemonique)
}

/* Isole la valeur du symbole a partir de l'instruction binaire
 * Arguments : instr encodé sur 16bits (l'instruction en binaire récupéré par ligne de programme)
 * Valeur : binaire du symbol */
unsigned int recover_symbol_value(unsigned int instr) {
    return (unsigned int) (instr >> 7) &0x1FF; // Décalage de 7 cases -> être niveau des val et récupéré les 9 bits correspondant a cette val
}

/* Isole la valeur de l'adressage a partir de l'instruction binaire
 * Arguments : instr encodé sur 16bits (l'instruction en binaire récupéré par ligne de programme)
 * Valeur : binaire de l'adressage */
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

    /* Tant qu'il est possible de lire un mot (4octets) on boucle */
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

/* Traduit le binaire d'une mnemonique (lisible par process) en mnemonique assembleur (enum) 
 * Arguments : code (le code binaire d'une mnemonique)
 * Valeur : le mnemonique assembleur correspondant (enum structuré), -1 si invalide (erreur) */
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

/* Verifie si le mode d'adressage utilisé est valide
 * Arguments : me (mnemonique assembleur = enum) et addr (mode d'adressage)
 * Valeur : true si adressage/instruction valide et false si pas valide */
bool check_validity_instruction(mnemonique me, unsigned int addr) {
    if((me == STA || me == STX || me == BRI || me == BZT || me == BZF || me == BNT || me == BNF) && addr == 0) {
        return false;
    } 
    else if((me == INP || me == OUT || me == STP || me == NOP) && addr != 0) {
        return false;
    }

    return true;
}

/* Decode la valeur du symbol (= d'un immediat)
 * Arguments : syb (le binaire du symbol)
 * Valeur :  La vrai valeur lisible et comprehensible par l'humain (pour faire calcul) */
int16_t find_real_symbol_value(unsigned int syb) {
    if(syb & 0x100) { 
        return (int16_t)syb - 512;
    }
    return (int16_t)syb;
}

/* Calcul adresse memoire finale a partir du mode d'adressage
 * Arguments : cpu (etat du processeur), addr (mode d'adressage en binaire), syb (binaire du symbol)
 * Valeur :  adress memoire voulu, -1 si sort de la memoire */
int16_t find_real_adressage(central_unit *cpu, unsigned int addr, unsigned int syb){
    if(addr == 1) {
        return (int16_t)syb;
    }
    else if(addr == 2){
        if(cpu->memory[syb] >= MEM_SIZE){
            return -1;
        }
        return cpu->memory[syb];
    }
    else if(addr == 3) {
        int real_addr = (int)syb + cpu->xr;
        if(real_addr < 0 || real_addr >= MEM_SIZE){
            return -1;
        }
        return real_addr;
    }
    return -1;
}

/* Met a jour les codes conditions du process (N et Z) selon registre
 * Arguments : cpu (etat du processeur) et reg(val du registre a tester => ACC ou XR) */
void update_status(central_unit *cpu, int16_t reg) {
    if(reg == 0) {
        cpu->n = false;
        cpu->z = true;
    }
    else if(reg < 0) {
        cpu->n = true;
        cpu->z = false;
    } else {
        cpu->n = false;
        cpu->z = false;
    }
}

/* Execute instruction sur registres ou memoire en fonction de la mnemonique
 * Arguments : cpu (etat du processeur), me (mnemonique assembbleur), op_val (val de operande), addr_val (adresse memoire voulu)
 * Valeur : 0 si execution continue, 1 si arret programme (STP), -1 si erreur */
int do_operations(central_unit *cpu, mnemonique me, int16_t op_val, int16_t addr_val) {
    switch (me) {
        case LDA:
            cpu->acc = op_val;
            update_status(cpu, cpu->acc);
            break;
        case STA:
            cpu->memory[addr_val] = cpu->acc;
            break;
        case ADA:
            cpu->acc = cpu->acc + op_val;
            update_status(cpu, cpu->acc);
            break;
        case SBA:
            cpu->acc = cpu->acc - op_val;
            update_status(cpu, cpu->acc);
            break;
        case LDX:
            cpu->xr = op_val;
            update_status(cpu, cpu->xr);
            break;
        case STX:
            cpu->memory[addr_val] = cpu->xr;
            break;
        case ADX:
            cpu->xr = cpu->xr + op_val;
            update_status(cpu, cpu->xr);
            break;
        case SBX:
            cpu->xr = cpu->xr - op_val;
            update_status(cpu, cpu->xr);
            break;
        case CPA:
            update_status(cpu, cpu->acc - op_val);
            break;
        case CPX:
            update_status(cpu, cpu->xr - op_val);
            break;
        case BRI:
            cpu->pc = addr_val;
            break;
        case BZT:
            if(cpu->z == true){
                cpu->pc = addr_val;
            }
            break;
        case BZF:
            if(cpu->z == false){
                cpu->pc = addr_val;
            }
            break;
        case BNT:
            if(cpu->n == true){
                cpu->pc = addr_val;
            }
            break;
        case BNF:
            if(cpu->n ==  false){
                cpu->pc = addr_val;
            }
            break;
        case INP:
            if(scanf("%hd", &cpu->acc) != 1){
                fprintf(stderr, "Erreur INP");
                return -1;
            }
            update_status(cpu, cpu->acc);
            break;
        case OUT:
            printf("%d\n", cpu->acc);
            break;
        case STP:
            cpu->acc = op_val;
            return 1;
        case NOP:
            break;
        default:
            return -1;
    }
    return 0;
}

/* recupere, decode et execute instruction pointé par compteur (PC)
 * Arguments : cpu (etat du processeur)
 * Valeur : 0 si execution continue, 1 si arret programme (STP), -1 si erreur */
int execute_instruction(central_unit *cpu) {
    if(cpu->pc < 0 || cpu->pc > MEM_SIZE-1 ){
        printf("Erreur d'adress");
        return -1;
    }

    cpu->ir = cpu->memory[cpu->pc];

    unsigned int syb = recover_symbol_value(cpu->ir);
    unsigned int addr = recover_adressage(cpu->ir);
    unsigned int me = recover_mnemonique(cpu->ir);

    mnemonique me_ass = read_mnemonique(me);

    if((int)me_ass == -1){
        fprintf(stderr, "erreur code operande");
        return -1;
    }

    if(!check_validity_instruction(me_ass, addr)){
        fprintf(stderr, "erreur adressage mode");
        return -1;
    }

    cpu->pc++;

    int16_t op_val = 0;
    int16_t addr_val = -1;

    if(addr == 0) {
        op_val = find_real_symbol_value(syb);
    } else {
        addr_val = find_real_adressage(cpu, addr, syb);
        
        if(addr_val == -1) {
            return -1;
        }

        op_val = (int16_t)cpu->memory[addr_val];
    }

    return do_operations(cpu, me_ass, op_val, addr_val);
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