#ifndef VALIDATOR_H
#define VALIDATOR_H

typedef struct {
    int valid;
    char normalized[256];
    char error_message[256];
} ValidationResult;

ValidationResult validate_domain(const char *domain);

#endif
