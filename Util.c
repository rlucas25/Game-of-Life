#include "Util.h"

void error_msg(const char *message) {

    // displays formatted error message
    printf("\n\033[31mError: %s\033[0m\n", message);
}

void success_msg(const char *message) {

    // displays formatted success message
    printf("\n\033[32m%s\033[0m\n", message);
}

void *mallocSafe(size_t nbytes) {

    // Checks if the requested size is valid (greater than zero)
    if (nbytes <= 0) {
        error_msg("Attempt to allocate invalid size (zero or negative)");
        exit(1);
    }
    void *ptr = malloc(nbytes);

    if (ptr == NULL) {
        error_msg("Memory allocation");
        exit(1);
    }

    return ptr;
}
