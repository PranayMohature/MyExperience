#include <stdio.h>

int main() {
    int arr[] = {10, 20, 30, 40, 50};
    int value = 123;
    int *p = arr; // Pointer to the first element of arr
    int *ptr = &value;
    int **ptrToPtr = &ptr;
    int ***ptrToPtrToPtr = &ptrToPtr;

    printf("%d\n", value);
    printf("%p = %d\n", &value, *ptr);
    printf("%p => %p = %d\n", &ptr, ptr, **ptrToPtr);

    printf("Original pointer points to %d\n", *p);
    printf("%p\n", p);
    // Incrementing the pointer
    p++;
    printf("After incrementing, pointer points to %d\n", *p);
    printf("%p\n", p);

    // Adding 2 to the pointer
    p += 2;
    printf("After adding 2, pointer points to %d\n", *p);
    printf("%p\n", p);
    // Decrementing the pointer
    p--;
    printf("After decrementing, pointer points to %d\n", *p);
    printf("%p\n", p);
    // Pointer subtraction
    int distance = p - arr;
    printf("Distance between pointers: %d\n", distance);

    return 0;
}
