#include <stdio.h>

#define CONCAT(a, b) a ## b

int main() {
    // Use the CONCAT macro to concatenate two tokens
    int xy = 10;
    printf("%d\n", CONCAT(x, y)); // Expands to printf("%d\n", xy);

    // Demonstrating with function naming
    #define MAKE_FUNC(name) void func_##name() { printf("Function " #name " called.\n"); }
    MAKE_FUNC(test)
    func_test(); // Calls the dynamically named function

    return 0;
}
