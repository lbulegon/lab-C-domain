#ifndef CACHE_H
#define CACHE_H

typedef struct {
    int id;
    char name[256];
    char ip[64];
    char who_is[4096];
    int ttl;
    char hosted_at[256];
    long updated_at;
} DomainRecord;

int cache_find(const char *name, DomainRecord *out);
int cache_save(const DomainRecord *record);

#endif
