#include <stdio.h>

int main() {
    int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int (*p)[3] = matrix;  // Pointer to an array of 3 integers

    printf("Accessing element [1][2]: %d\n", p[1][2]);
    printf("Accessing element [1][2] using pointer arithmetic: %d\n", *(*(p + 1) + 2));

    return 0;
}
