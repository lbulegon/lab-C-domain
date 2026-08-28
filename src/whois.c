#include "whois.h"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int connect_whois(const char *host, int port) {
    struct hostent *he = gethostbyname(host);
    if (!he) return -1;

    int sock = (int)socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((unsigned short)port);
    memcpy(&addr.sin_addr, he->h_addr_list[0], (size_t)he->h_length);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
#ifdef _WIN32
        closesocket(sock);
#else
        close(sock);
#endif
        return -1;
    }
    return sock;
}

int lookup_whois(const char *query, char *out, size_t out_size) {
    if (!query || !out || out_size == 0) return 0;

    int sock = connect_whois("whois.iana.org", 43);
    if (sock < 0) return 0;

    char command[512];
    snprintf(command, sizeof(command), "%s\r\n", query);
    send(sock, command, (int)strlen(command), 0);

    size_t total = 0;
    char buffer[1024];
    int n;
    while ((n = recv(sock, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[n] = '\0';
        size_t remaining = out_size - total - 1;
        if (remaining == 0) break;
        size_t copy = (size_t)n < remaining ? (size_t)n : remaining;
        memcpy(out + total, buffer, copy);
        total += copy;
    }
    out[total] = '\0';

#ifdef _WIN32
    closesocket(sock);
#else
    close(sock);
#endif
    return (int)total > 0;
}

const char *extract_organization(const char *whois_text) {
    static char org[256];
    if (!whois_text) return NULL;

    const char *keys[] = {"org-name:", "orgname:", "owner:", "Registrant Organization:"};
    for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
        const char *pos = whois_text;
        while ((pos = strstr(pos, keys[i])) != NULL) {
            pos += strlen(keys[i]);
            while (*pos == ' ') pos++;
            size_t j = 0;
            while (*pos && *pos != '\r' && *pos != '\n' && j < sizeof(org) - 1) {
                org[j++] = *pos++;
            }
            org[j] = '\0';
            if (j > 0) return org;
        }
    }
    return NULL;
}
