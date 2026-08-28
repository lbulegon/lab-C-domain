#include "http.h"
#include "domain_service.h"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <stdio.h>
#include <string.h>

static void send_all(int client, const char *data) {
    size_t total = 0;
    size_t len = strlen(data);
    while (total < len) {
        int sent = send(client, data + total, (int)(len - total), 0);
        if (sent <= 0) break;
        total += (size_t)sent;
    }
}

static void send_file(int client, const char *path, const char *content_type) {
    FILE *fp = fopen(path, "rb");
    if (!fp) {
        send_all(client, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char header[256];
    snprintf(header, sizeof(header),
             "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n",
             content_type, size);
    send_all(client, header);

    char buffer[1024];
    size_t n;
    while ((n = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
        send(client, buffer, (int)n, 0);
    }
    fclose(fp);
}

static const char *content_type_for(const char *path) {
    if (strstr(path, ".css")) return "text/css";
    if (strstr(path, ".js")) return "application/javascript";
    if (strstr(path, ".html")) return "text/html; charset=utf-8";
    return "text/plain";
}

static void handle_request(int client, const char *public_dir, const char *request) {
    char method[16] = {0};
    char path[512] = {0};
    sscanf(request, "%15s %511s", method, path);

    if (strcmp(method, "GET") != 0) {
        send_all(client, "HTTP/1.1 405 Method Not Allowed\r\nContent-Length: 0\r\n\r\n");
        return;
    }

    if (strncmp(path, "/api/domain/", 12) == 0) {
        const char *domain = path + 12;
        char json[8192];
        get_domain_json(domain, json, sizeof(json));

        int is_error = strstr(json, "\"error\"") != NULL;
        char response[9000];
        snprintf(response, sizeof(response),
                 "HTTP/1.1 %s\r\nContent-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n%s",
                 is_error ? "400 Bad Request" : "200 OK",
                 strlen(json),
                 json);
        send_all(client, response);
        return;
    }

    char file_path[640];
    if (strcmp(path, "/") == 0) {
        snprintf(file_path, sizeof(file_path), "%s/index.html", public_dir);
    } else {
        snprintf(file_path, sizeof(file_path), "%s%s", public_dir, path);
    }

    send_file(client, file_path, content_type_for(file_path));
}

int http_serve(int port, const char *public_dir) {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;
#endif

    int server = (int)socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) return 1;

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons((unsigned short)port);

    if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
#ifdef _WIN32
        closesocket(server);
        WSACleanup();
#else
        close(server);
#endif
        return 1;
    }

    if (listen(server, 8) != 0) return 1;

    printf("lab-C-domain em http://127.0.0.1:%d\n", port);

    for (;;) {
        int client = (int)accept(server, NULL, NULL);
        if (client < 0) continue;

        char request[4096] = {0};
        recv(client, request, sizeof(request) - 1, 0);
        handle_request(client, public_dir, request);

#ifdef _WIN32
        closesocket(client);
#else
        close(client);
#endif
    }

#ifdef _WIN32
    closesocket(server);
    WSACleanup();
#else
    close(server);
#endif
    return 0;
}
