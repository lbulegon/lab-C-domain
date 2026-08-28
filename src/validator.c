#include "validator.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void trim_lower(char *dest, const char *src) {
    size_t i = 0;
    while (src[i] && isspace((unsigned char)src[i])) i++;
    size_t j = 0;
    while (src[i]) {
        dest[j++] = (char)tolower((unsigned char)src[i++]);
    }
    dest[j] = '\0';
}

static int is_label_valid(const char *label) {
    if (!label || !*label) return 0;
    for (const char *p = label; *p; p++) {
        if (!isalnum((unsigned char)*p) && *p != '-') return 0;
    }
    return 1;
}

ValidationResult validate_domain(const char *domain) {
    ValidationResult result = {0};
    if (!domain || !*domain) {
        snprintf(result.error_message, sizeof(result.error_message), "Nome do domínio é obrigatório");
        return result;
    }

    char work[256];
    trim_lower(work, domain);

    if (strncmp(work, "http://", 7) == 0) memmove(work, work + 7, strlen(work + 7) + 1);
    if (strncmp(work, "https://", 8) == 0) memmove(work, work + 8, strlen(work + 8) + 1);
    if (strncmp(work, "www.", 4) == 0) memmove(work, work + 4, strlen(work + 4) + 1);

    if (strchr(work, ' ')) {
        snprintf(result.error_message, sizeof(result.error_message), "O domínio não pode conter espaços");
        return result;
    }

    char *dot = strchr(work, '.');
    if (!dot) {
        snprintf(result.error_message, sizeof(result.error_message), "Formato de domínio inválido. Ex: umbler.com");
        return result;
    }

    char copy[256];
    strncpy(copy, work, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';

    char *token = strtok(copy, ".");
    int parts = 0;
    while (token) {
        if (!is_label_valid(token)) {
            snprintf(result.error_message, sizeof(result.error_message), "Formato de domínio inválido");
            return result;
        }
        parts++;
        token = strtok(NULL, ".");
    }

    if (parts < 2) {
        snprintf(result.error_message, sizeof(result.error_message), "O domínio deve ter TLD");
        return result;
    }

    result.valid = 1;
    strncpy(result.normalized, work, sizeof(result.normalized) - 1);
    return result;
}
