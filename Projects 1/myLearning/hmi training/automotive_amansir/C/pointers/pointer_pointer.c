#include <stdio.h>

int main() {
    int value = 12345;
    int *ptr = &value;
    int **doublePtr = &ptr;

    printf("Value directly: %d\n", value);
    printf("Value via pointer: %d\n", *ptr);
    printf("Value via double pointer: %d\n", **doublePtr);

    return 0;
}
