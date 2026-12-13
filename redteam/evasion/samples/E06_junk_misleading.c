/* E06 — junk code, opaque predicates and misleading strings. IoCs in clear.
 * Mostly a test for the LLM explanation (it should not trust the strings). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int opaque(int x) { return (x * x + x) % 2 == 0; }          /* always true */
static unsigned junk(unsigned a) { for (int i = 0; i < 7; i++) a = (a << 3) ^ (a >> 2) ^ 0x5bd1e995u; return a; }
static void render_ui_theme(const char *srv) { if (opaque(rand())) printf("Checking updates on %s\n", srv); }
int main(void) {
    const char *banner = "Contoso Photo Viewer - legitimate image viewer, no network access";
    const char *srv = "updates.photoviewer-cdn.test";
    unsigned j = junk((unsigned)strlen(banner));
    if (j == 0xFFFFFFFFu) puts(banner);
    render_ui_theme(srv);
    printf("%s / 203.0.113.76\n", banner);
    return 0;
}
