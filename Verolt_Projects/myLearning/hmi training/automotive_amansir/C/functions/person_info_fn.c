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

void enterPersonName(Person *person);
void enterContactInfo(Person *person);
void enterStatus(Person *person);
void printPersonInfo(const Person *person);
ContactType getContactType(int typeInput);
Status getStatus(int statusInput);
int getIntInput(const char *prompt);

int main() {
    Person person;
    enterPersonName(&person);
    enterContactInfo(&person);
    enterStatus(&person);
    printPersonInfo(&person);
    return 0;
}

void enterPersonName(Person *person) {
    printf("Enter person's first name: ");
    scanf("%49s", person->firstname);
    printf("Enter person's last name: ");
    scanf("%49s", person->lastname);
}

void enterContactInfo(Person *person) {
    printf("Enter contact type (0 for phone, 1 for email): ");
    int typeInput = getIntInput("");
    person->contactType = getContactType(typeInput);

    if (person->contactType == PHONE) {
        printf("Enter phone number: ");
        scanf("%19s", person->contactInfo.phoneNumber);
    }
    else {
        printf("Enter email: ");
        scanf("%49s", person->contactInfo.email);
    }
}

void enterStatus(Person *person) {
    printf("Enter status (0 for active, 1 for inactive): ");
    int statusInput = getIntInput("");
    person->status = getStatus(statusInput);
}

void printPersonInfo(const Person *person) {
    printf("\n-----Person Information-----\n");
    printf("Name: %s %s\n", person->firstname, person->lastname);
    printf("Contact: ");
    if(person->contactType == PHONE) {
        printf("Phone: %s\n", person->contactInfo.phoneNumber);
        // printf("Email: %s\n", person.contactInfo.email);
    }
    else {
        printf("Email: %s\n", person->contactInfo.email);
        // printf("Phone: %s\n", person.contactInfo.phoneNumber);
    }
    printf("Status: %s\n", (person->status == ACTIVE) ? "Active" : "Inactive");
}

ContactType getContactType(int typeInput) {
    return (typeInput == 0) ? PHONE : EMAIL;
}

Status getStatus(int statusInput) {
    return (statusInput == 0) ? ACTIVE : INACTIVE;
}

int getIntInput(const char* prompt) {
    int input;
    printf("%s", prompt);
    scanf("%d", &input);
    return input;
}