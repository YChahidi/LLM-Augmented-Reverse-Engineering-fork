/* E03 — strings split in the source.
 * Domain: adjacent literals, merged by the COMPILER -> in scope.
 * IP: pieces joined at RUNTIME with strcat -> out of scope (needs emulation). */
#include <stdio.h>
#include <string.h>
int main(int argc, char **argv) {
    const char *dom = "c2." "split-literals" ".test";
    char ip[32] = {0};
    strcat(ip, argc > 5 ? "10.9." : "203.0.");
    strcat(ip, argv[0][0] == 'x' ? "1.1" : "113.73");
    printf("%s %s\n", dom, ip);
    return 0;
}
