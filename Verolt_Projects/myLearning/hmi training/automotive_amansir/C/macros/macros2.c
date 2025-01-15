#include <stdio.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int main() {
    int x = 5;
    int y = 10;
    int minVal;

    minVal = MIN(x, y); // Use the MIN macro to find the minimum value
    printf("The minimum of %d and %d is: %d\n", x, y, minVal);

    // Experiment with different values
    printf("The minimum of %d and %d is: %d\n", 3, -3, MIN(3, -3));

    return 0;
}
