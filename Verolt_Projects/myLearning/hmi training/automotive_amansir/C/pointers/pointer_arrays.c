#include <stdio.h>

int main() {
    int numbers[] = {5, 10, 15, 20, 25};
    int *p = numbers;  // Pointer to the first element of the array

    printf("Third element using array notation: %d\n", numbers[2]);
    printf("Third element using pointer arithmetic: %d\n", *(p + 2));

    return 0;
}
