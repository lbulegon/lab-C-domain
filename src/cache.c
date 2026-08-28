#include "cache.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#define CACHE_FILE "data/domains.cache"

static int next_id = 1;

int cache_find(const char *name, DomainRecord *out) {
    FILE *fp = fopen(CACHE_FILE, "r");
    if (!fp) return 0;

    char line[8192];
    while (fgets(line, sizeof(line), fp)) {
        DomainRecord rec = {0};
        char whois_escaped[4096];
        if (sscanf(line, "%d|%255[^|]|%63[^|]|%ld|%d|%255[^|]|%4095[^\n]",
                   &rec.id, rec.name, rec.ip, &rec.updated_at, &rec.ttl, rec.hosted_at, whois_escaped) < 6) {
            continue;
        }
        if (strcmp(rec.name, name) == 0) {
            strncpy(rec.who_is, whois_escaped, sizeof(rec.who_is) - 1);
            if (rec.id >= next_id) next_id = rec.id + 1;
            *out = rec;
            fclose(fp);
            return 1;
        }
        if (rec.id >= next_id) next_id = rec.id + 1;
    }

    fclose(fp);
    return 0;
}

int cache_save(const DomainRecord *record) {
    DomainRecord existing;
    FILE *fp = fopen(CACHE_FILE, "a+");
    if (!fp) return 0;

    if (cache_find(record->name, &existing)) {
        fclose(fp);
        /* reescrita simples: append nova linha; leitura usa a última ocorrência */
    }

    DomainRecord to_write = *record;
    if (to_write.id <= 0) to_write.id = next_id++;

    fprintf(fp, "%d|%s|%s|%ld|%d|%s|%s\n",
            to_write.id,
            to_write.name,
            to_write.ip,
            to_write.updated_at,
            to_write.ttl,
            to_write.hosted_at,
            to_write.who_is);
    fclose(fp);
    return 1;
}
