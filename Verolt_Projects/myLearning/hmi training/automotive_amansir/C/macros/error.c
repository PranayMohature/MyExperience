#include <stdio.h>

// Simulate checking for a specific feature or version
#define LIBRARY_VERSION 4
#define FEATURE_A_ENABLED
#define FEATURE_B_ENABLED

int main() {
    #if LIBRARY_VERSION < 3
    #error "This code requires version 3 or higher of the library."
    #endif

    #ifndef __GNUC__
    #error "This code must be compiled with GCC."
    #endif

    #undef FEATURE_B_ENABLED
    #if defined(FEATURE_A_ENABLED) && defined(FEATURE_B_ENABLED)
    #error "FEATURE_A and FEATURE_B cannot be enabled at the same time."
    #endif

    printf("Library version is sufficient.\n");
    return 0;
}
