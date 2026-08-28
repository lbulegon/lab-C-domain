#ifndef WHOIS_H
#define WHOIS_H

int lookup_whois(const char *query, char *out, size_t out_size);
const char *extract_organization(const char *whois_text);

#endif
