#include <stdio.h>

#define FEATURE_A

int main() {
    #if defined(FEATURE_A)
    printf("Feature A is enabled.\n");
    #endif

    #if defined(FEATURE_B)
    printf("Feature B is enabled.\n");
    #else
    printf("Feature B is not enabled.\n");
    #endif

    return 0;
}
