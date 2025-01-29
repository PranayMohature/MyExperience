#include <stdio.h>

#define DEBUG // Define DEBUG for debugging purposes

int main() {
    #ifdef DEBUG
    printf("Debugging is enabled.\n");
    #endif

    #ifndef RELEASE
    printf("Release mode is not defined.\n");
    #endif

    return 0;
}
