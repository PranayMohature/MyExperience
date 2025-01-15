#include <stdio.h>
 
struct MyData {
    int id;
    float value;
};
 
int main() {
    struct MyData dataWrite = {123, 45.67};
    struct MyData dataRead;
 
    // Opening a binary file for writing (creates a new file or truncates an existing one)
    FILE *fp = fopen("data.bin", "wb");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return 1;
    }
 
    // Writing binary data to the file
    fwrite(&dataWrite, sizeof(struct MyData), 1, fp);
 
    // Closing the file after writing
    fclose(fp);
 
    // Opening the binary file for reading
    fp = fopen("data.bin", "rb");
    if (fp == NULL) {
        perror("Error opening file for reading");
        return 1;
    }
 
    // Reading binary data from the file
    fread(&dataRead, sizeof(struct MyData), 1, fp);
    printf("Read data - ID: %d, Value: %f\n", dataRead.id, dataRead.value);
 
    // Closing the file after reading
    fclose(fp);
 
    // Demonstrating appending to a binary file (opening with "ab" mode)
    struct MyData appendData = {456, 78.90};
    fp = fopen("data.bin", "ab");
    if (fp == NULL) {
        perror("Error opening file for appending");
        return 1;
    }
 
    // Appending binary data to the file
    fwrite(&appendData, sizeof(struct MyData), 1, fp);
 
    // Closing the file after appending
    fclose(fp);
 
    // Re-opening the file for reading to confirm append operation
    fp = fopen("data.bin", "rb");
    if (fp == NULL) {
        perror("Error opening file for reading after appending");
        return 1;
    }
 
    // Reading and displaying all the data in the file to confirm append operation
    while (fread(&dataRead, sizeof(struct MyData), 1, fp) == 1) {
        printf("Read data - ID: %d, Value: %f\n", dataRead.id, dataRead.value);
    }
 
    // Closing the file
    fclose(fp);
 
    return 0;
}
 