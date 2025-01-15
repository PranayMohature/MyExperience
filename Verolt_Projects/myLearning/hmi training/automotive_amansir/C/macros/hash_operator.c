#include <stdio.h>

#define STRINGIFY(x) #x

int main() {
    // Use the STRINGIFY macro to convert a macro parameter into a string literal
    printf(STRINGIFY(Hello World!));
    printf("\n");

    // Demonstrating with a numerical constant
    printf(STRINGIFY(123));
    printf("\n");

    return 0;
}
