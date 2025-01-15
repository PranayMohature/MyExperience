#include <stdio.h> // Includes the standard I/O library
#include <myheader.h> // Includes the user defined library

void printGreeting() {
    printf("Hello from myheader!\n");
}

int main() {
    // Use printf function from stdio.h
    printf("Hello, World!\n");

    char name[50];
    // Use scanf function from stdio.h to read input
    printf("Enter your name: ");
    scanf("%49s", name); // Reads a string from the standard input

    printf("Your name is: %s\n", name);
    printGreeting();
    return 0;
}
