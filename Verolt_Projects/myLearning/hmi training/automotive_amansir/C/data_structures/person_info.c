#include <stdio.h>

typedef enum {
    PHONE,
    EMAIL
} ContactType;

typedef enum {
    ACTIVE,
    INACTIVE
} Status;

typedef union {
    char phoneNumber[20];
    char email[50];
} ContactInfo;

typedef struct {
    char firstname[50];
    char lastname[50];
    ContactType contactType;
    ContactInfo contactInfo;
    Status status;
} Person;

int main() {
    Person person;
    int typeInput, statusInput;

    printf("Enter person's name: ");
    scanf("%49s", person.firstname);
    scanf("%49s", person.lastname);

    printf("Enter contact type (0 for phone, 1 for email): ");
    scanf("%d", &typeInput);
    person.contactType = (typeInput == 0) ? PHONE : EMAIL;

    if (person.contactType == PHONE) {
        printf("Enter phone number: ");
        scanf("%19s", person.contactInfo.phoneNumber);
    }
    else {
        printf("Enter email: ");
        scanf("%49s", person.contactInfo.email);
    }

    printf("Enter status (0 for active, 1 for inactive): ");
    scanf("%d", &statusInput);
    person.status = (statusInput == 0) ? ACTIVE : INACTIVE;

    printf("\n-----Person Information-----\n");
    printf("Name: %s %s\n", person.firstname, person.lastname);
    printf("Contact: ");
    if(person.contactType == PHONE) {
        printf("Phone: %s\n", person.contactInfo.phoneNumber);
        // printf("Email: %s\n", person.contactInfo.email);
    }
    else {
        printf("Email: %s\n", person.contactInfo.email);
        // printf("Phone: %s\n", person.contactInfo.phoneNumber);
    }
    printf("Status: %s\n", (person.status == ACTIVE) ? "Active" : "Inactive");
    
    return 0;
}