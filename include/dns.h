#ifndef DNS_H
#define DNS_H

typedef struct {
    int has_record;
    char ip[64];
    int ttl;
} DnsQueryResult;

DnsQueryResult query_a_record(const char *domain);

#endif
