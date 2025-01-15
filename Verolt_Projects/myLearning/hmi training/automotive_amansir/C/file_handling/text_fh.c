#include <stdio.h>
 
int main() {
    // Opening a file for writing (creates a new file or truncates an existing one)
    FILE *fp = fopen("example.txt", "w");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return 1;
    }
    // Writing formatted text to the file
    fprintf(fp, "Hello, World! This is a text file.\n");
    fprintf(fp, "We are writing lines with fprintf.\n");
    
    // Writing a single character at a time
    fputc('A', fp);
    fputc('\n', fp);
    
    // Closing the file after writing
    fclose(fp);
 
    // Opening the same file for appending
    fp = fopen("example.txt", "a");
    if (fp == NULL) {
        perror("Error opening file for appending");
        return 1;
    }
    // Appending text to the file
    fputs("Appending this line with fputs.\n", fp);
    
    // Closing the file after appending
    fclose(fp);
    
    // Opening the file for reading
    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        perror("Error opening file for reading");
        return 1;
    }
    
    // Reading a single character at a time
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
        putchar(ch); // Displaying each character on the console
    }
    
    // Resetting the file pointer to the beginning of the file
    rewind(fp);
    
    // Reading and displaying lines from the file
    char buffer[100];
    while (fgets(buffer, 100, fp) != NULL) {
        printf("%s", buffer);
    }
    
    // Closing the file after reading
    fclose(fp);
 
    // Demonstrating the use of fscanf to read formatted data from a file
    // First, let's append some formatted data to the file for this purpose.
    fp = fopen("example.txt", "a");
    if (fp == NULL) {
        perror("Error opening file for appending formatted data");
        return 1;
    }
    fprintf(fp, "%d %lf %s\n", 100, 3.14, "SampleText");
    fclose(fp);
    
    // Now, opening the file again to read the formatted data
    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        perror("Error opening file for reading formatted data");
        return 1;
    }
    int intValue;
    double doubleValue;
    char stringValue[100];
    // Assuming we know the exact format and position of the data in the file
    while (fscanf(fp, "%d %lf %s\n", &intValue, &doubleValue, stringValue) == 3) {
        printf("Read formatted data - Int: %d, Double: %lf, String: %s\n", intValue, doubleValue, stringValue);
    }
    
    // Closing the file
    fclose(fp);
 
    return 0;
}
 