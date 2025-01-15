#include <stdio.h>

static int factorial(int n);
static int find_nth_fibonacci(int n);
static void print_even_or_odd(int number);

int main() {
    int n = 5;
    printf("Factorial of %d: %d\n", n, factorial(n));

    int fib_position = 6;
    printf("Fibonacci number at position %d: %d\n", fib_position, find_nth_fibonacci(fib_position));

    for (int i = 1; i <= 10; i++) {
        print_even_or_odd(i);
    }

    return 0;
}

static int factorial(int n) {
    if (n == 0) return 1;
    else return n * factorial(n - 1);
}

static int find_nth_fibonacci(int n) {
    if (n <= 1) return n;
    else return find_nth_fibonacci(n - 1) + find_nth_fibonacci(n - 2);
}

static void print_even_or_odd(int number) {
    if (number % 2 == 0) printf("%d is even.\n", number);
    else printf("%d is odd.\n", number);
}
