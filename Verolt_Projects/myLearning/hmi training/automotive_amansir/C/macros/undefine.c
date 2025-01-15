#include <stdio.h>

#define MAX_BUFFER 256
#define DEBUG

int main() {
    printf("Initial MAX_BUFFER: %d\n", MAX_BUFFER);

    // Undefine MAX_BUFFER and redefine it
    #undef MAX_BUFFER
    #define MAX_BUFFER 512

    printf("Redefinition of MAX_BUFFER: %d\n", MAX_BUFFER);

    // Use DEBUG for conditional compilation
    #ifdef DEBUG
    printf("Debug mode is enabled.\n");
    #endif

    // Now, let's disable DEBUG mode for the rest of the code
    #undef DEBUG

    #ifdef DEBUG
    // This block will not be compiled
    printf("This should not be printed.\n");
    #endif

    return 0;
}
