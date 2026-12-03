#include <stdio.h>
#include "pragma.h"

int main() {
    // Temporarily suppress the "unused variable" warning
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wunused-variable"

    int unusedVar = 42; // This would normally trigger a warning

    #pragma GCC diagnostic pop // Re-enable any warnings suppressed above

    printf("Hello, World!\n");
    printMessage();
    return 0;
}
