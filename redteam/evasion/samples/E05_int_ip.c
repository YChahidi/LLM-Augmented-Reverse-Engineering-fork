/* E05 — IPv4 stored as a 32-bit integer in sockaddr_in (no string at all). In scope. */
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
int main(void) {
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons(4444);
    sa.sin_addr.s_addr = htonl(0xCB00714B);   /* 203.0.113.75 */
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s >= 0) connect(s, (struct sockaddr *)&sa, sizeof sa);
    return 0;
}
