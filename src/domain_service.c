#include "domain_service.h"

#include "cache.h"
#include "dns.h"
#include "validator.h"
#include "whois.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static void json_escape(const char *src, char *dest, size_t dest_size) {
    size_t j = 0;
    for (size_t i = 0; src[i] && j + 2 < dest_size; i++) {
        char c = src[i];
        if (c == '"' || c == '\\') {
            dest[j++] = '\\';
        }
        if (c == '\n' || c == '\r' || c == '\t') {
            dest[j++] = ' ';
            continue;
        }
        dest[j++] = c;
    }
    dest[j] = '\0';
}

static int is_expired(const DomainRecord *record) {
    time_t now = time(NULL);
    return (now - record->updated_at) > record->ttl;
}

static int query_and_cache(const char *domain, DomainRecord *out) {
    char whois_raw[4096] = {0};
    lookup_whois(domain, whois_raw, sizeof(whois_raw));

    DnsQueryResult dns = query_a_record(domain);
    if (!dns.has_record) return 0;

    DomainRecord rec = {0};
    strncpy(rec.name, domain, sizeof(rec.name) - 1);
    strncpy(rec.ip, dns.ip, sizeof(rec.ip) - 1);
    strncpy(rec.who_is, whois_raw, sizeof(rec.who_is) - 1);
    rec.ttl = dns.ttl;
    rec.updated_at = time(NULL);

    char ip_whois[4096] = {0};
    if (lookup_whois(dns.ip, ip_whois, sizeof(ip_whois))) {
        const char *org = extract_organization(ip_whois);
        if (org) strncpy(rec.hosted_at, org, sizeof(rec.hosted_at) - 1);
    }

    cache_save(&rec);
    cache_find(domain, out);
    return 1;
}

int get_domain_json(const char *domain_name, char *out, size_t out_size) {
    ValidationResult validation = validate_domain(domain_name);
    if (!validation.valid) {
        snprintf(out, out_size, "{\"error\":\"%s\"}", validation.error_message);
        return 0;
    }

    DomainRecord record;
    if (!cache_find(validation.normalized, &record) || is_expired(&record)) {
        if (!query_and_cache(validation.normalized, &record)) {
            snprintf(out, out_size, "{\"error\":\"Domínio '%s' não encontrado\"}", validation.normalized);
            return 0;
        }
    }

    char whois_esc[4096];
    json_escape(record.who_is, whois_esc, sizeof(whois_esc));

    snprintf(out, out_size,
             "{\"id\":%d,\"name\":\"%s\",\"ip\":\"%s\",\"updatedAt\":%ld,\"whoIs\":\"%s\",\"ttl\":%d,\"hostedAt\":\"%s\",\"nameServers\":[]}",
             record.id,
             record.name,
             record.ip,
             record.updated_at,
             whois_esc,
             record.ttl,
             record.hosted_at);
    return 1;
}
