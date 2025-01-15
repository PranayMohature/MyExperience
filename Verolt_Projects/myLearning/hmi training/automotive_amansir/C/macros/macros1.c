#include <stdio.h>

#define MAX_BUFFER 256

int main() {
    char buffer[MAX_BUFFER]; // Use the MAX_BUFFER macro to define array size

    printf("MAX_BUFFER is set to: %d\n", MAX_BUFFER);
    // Demonstrates initializing and using the buffer
    snprintf(buffer, MAX_BUFFER, "This is a test string.");
    printf("Buffer content: %s\n", buffer);

    return 0;
}
