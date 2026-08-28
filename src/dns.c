#include "dns.h"

#ifdef _WIN32
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <netdb.h>
#include <sys/socket.h>
#endif

#include <stdio.h>
#include <string.h>

DnsQueryResult query_a_record(const char *domain) {
    DnsQueryResult result = {0};
    struct addrinfo hints;
    struct addrinfo *res = NULL;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(domain, NULL, &hints, &res) != 0 || !res) {
        return result;
    }

    char ip[64];
    void *addr = &((struct sockaddr_in *)res->ai_addr)->sin_addr;
    if (!inet_ntop(AF_INET, addr, ip, sizeof(ip))) {
        freeaddrinfo(res);
        return result;
    }

    result.has_record = 1;
    strncpy(result.ip, ip, sizeof(result.ip) - 1);
    result.ttl = 300; /* getaddrinfo não expõe TTL — valor conservador */
    freeaddrinfo(res);
    return result;
}
