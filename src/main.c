#include "http.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *port_env = getenv("PORT");
    int port = port_env ? atoi(port_env) : 8080;
    return http_serve(port, "public");
}
