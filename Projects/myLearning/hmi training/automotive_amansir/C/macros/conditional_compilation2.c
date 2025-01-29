#include <stdio.h>

#define VERSION 1

int main() {
    #if VERSION == 1
    printf("Version 1 is selected.\n");
    #elif VERSION == 2
    printf("Version 2 is selected.\n");
    #else
    printf("Unknown version.\n");
    #endif

    return 0;
}
