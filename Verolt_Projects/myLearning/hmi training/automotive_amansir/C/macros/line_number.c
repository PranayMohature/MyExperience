#include <stdio.h>

// Introduce snippet1 with adjusted line number and filename
#line 100 "snippet1.c"
int divide(int a, int b) {
    return a / b; // Potential division by zero
}

// Reset line numbering to reflect actual source before introducing the next snippet
#line 5 "main.c"

// Introduce snippet2 with its adjusted line number and filename
#line 200 "snippet2.c"
int add(int a, int b) {
    return a + b;
}

// Reset line numbering again to continue with the actual main program
#line 10 "main.c"

int main() {
    int result = divide(10, 0); // Intentionally cause a division by zero error
    printf("Result: %d\n", result);
    return 0;
}
