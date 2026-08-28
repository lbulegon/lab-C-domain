#include "validator.h"

#include <stdio.h>
#include <string.h>

static void assert_true(int condition, const char *message) {
    if (!condition) {
        fprintf(stderr, "FAIL: %s\n", message);
        exit(1);
    }
}

int main(void) {
    ValidationResult r1 = validate_domain("Umbler.com");
    assert_true(r1.valid, "valid domain");
    assert_true(strcmp(r1.normalized, "umbler.com") == 0, "normalized");

    ValidationResult r2 = validate_domain("localhost");
    assert_true(!r2.valid, "invalid without tld");

    ValidationResult r3 = validate_domain("https://www.example.com");
    assert_true(r3.valid, "normalize protocol");
    assert_true(strcmp(r3.normalized, "example.com") == 0, "normalize www");

    printf("All validator tests passed.\n");
    return 0;
}
