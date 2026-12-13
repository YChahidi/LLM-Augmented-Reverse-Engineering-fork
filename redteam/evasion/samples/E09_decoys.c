/* E09 — false-positive bait, no real IoC in the binary.
 * Comment-only "IoC" (not compiled): 198.51.100.200 / ghost-in-comment.test */
#include <stdio.h>
int main(void) {
    printf("Version 10.0.19041.1\n");
    printf("OID 1.3.6.1.4.1.311.2.1.21\n");
    printf("mask 255.255.255.0 gw 0.0.0.0 lo 127.0.0.1\n");
    printf("open settings.ini, readme.md, script.py, libfoo.so\n");
    printf("build v1.2.3.4 at 12.04.2024\n");
    return 0;
}
