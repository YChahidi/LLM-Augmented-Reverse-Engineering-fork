/* E04 — stack strings written with char literals and mixed widths. In scope. */
#include <stdio.h>
int main(void) {
    char d[24];
    d[0]='c'; d[1]='h'; d[2]='a'; d[3]='r'; d[4]='-'; d[5]='s'; d[6]='t'; d[7]='a'; d[8]='c'; d[9]='k';
    d[10]='.'; d[11]='t'; d[12]='e'; d[13]='s'; d[14]='t'; d[15]=0;
    volatile char ip[16];
    ip[0]='2'; ip[1]='0'; ip[2]='3'; ip[3]='.'; ip[4]='0'; ip[5]='.'; ip[6]='1'; ip[7]='1';
    ip[8]='3'; ip[9]='.'; ip[10]='7'; ip[11]='4'; ip[12]=0;
    printf("%s %s\n", d, (char *)ip);
    return 0;
}
