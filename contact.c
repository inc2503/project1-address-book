#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);
}

int validate_name(char temp[]) {
    for (int i = 0; temp[i] != '\0'; i++) {
        if (!((temp[i] >= 'a' && temp[i] <= 'z') || (temp[i] >= 'A' && temp[i] <= 'Z') || temp[i] == ' ')) {
            printf("Invalid name. Use letters and spaces only.\n");
            return 1;
        }
    }
    return 0;
}

int validate_mobile(char temp[]) {
    int len = strlen(temp);
    if (len != 10) {
        printf("Phone number must be 10 digits.\n");
        return 1;
    }
    for (int i = 0; i < len; i++) {
        if (temp[i] < '0' || temp[i] > '9') {
            printf("Invalid phone number. Use digits only.\n");
            return 1;
        }
    }
    return 0;
}

int validate_email(char temp[]) {
    if (!strstr(temp, "@") || !strstr(temp, ".com")) {
        printf("Invalid email. Must contain '@' and '.com'\n");
        return 1;
    }
    return 0;
}

void createContact(AddressBook *addressBook) {
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Address book full.\n");
        return;
    }

    Contact newContact;
    printf("Enter name: ");
    fgets(newContact.name, sizeof(newContact.name), stdin);
    newContact.name[strcspn(newContact.name, "\n")] = 0;
    if (validate_name(newContact.name)) return;

    printf("Enter phone: ");
    fgets(newContact.phone, sizeof(newContact.phone), stdin);
    newContact.phone[strcspn(newContact.phone, "\n")] = 0;
    if (validate_mobile(newContact.phone)) return;

    printf("Enter email: ");
    fgets(newContact.email, sizeof(newContact.email), stdin);
    newContact.email[strcspn(newContact.email, "\n")] = 0;
    if (validate_email(newContact.email)) return;

    addressBook->contacts[addressBook->contactCount++] = newContact;
    printf("Contact added successfully.\n");
}

void searchContact(AddressBook *addressBook) {
    int opt, count = 0;
    char temp[50];
    printf("Search by:\n1. Name\n2. Phone\n3. Email\nChoice: ");
    scanf("%d", &opt);
    getchar();

    printf("Enter search term: ");
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;

    for (int i = 0; i < addressBook->contactCount; i++) {
        int match = 0;
        if (opt == 1 && strcasestr(addressBook->contacts[i].name, temp)) match = 1;
        else if (opt == 2 && strcasestr(addressBook->contacts[i].phone, temp)) match = 1;
        else if (opt == 3 && strcasestr(addressBook->contacts[i].email, temp)) match = 1;

        if (match) {
            printf("\nName: %s\nPhone: %s\nEmail: %s\n", addressBook->contacts[i].name,
                   addressBook->contacts[i].phone, addressBook->contacts[i].email);
            count++;
        }
    }

    if (count == 0) printf("No contacts found.\n");
}

void editContact(AddressBook *addressBook) {
    char temp[50];
    printf("Enter name of contact to edit: ");
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;

    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, temp) == 0) {
            printf("Editing contact: %s\n", temp);
            createContact(addressBook); // Overwrite with new details
            addressBook->contacts[i] = addressBook->contacts[addressBook->contactCount - 1];
            addressBook->contactCount--;
            return;
        }
    }
    printf("Contact not found.\n");
}

void deleteContact(AddressBook *addressBook) {
    char temp[50];
    printf("Enter name of contact to delete: ");
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;

    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, temp) == 0) {
            for (int j = i; j < addressBook->contactCount - 1; j++) {
                addressBook->contacts[j] = addressBook->contacts[j + 1];
            }
            addressBook->contactCount--;
            printf("Contact deleted.\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

void listContacts(AddressBook *addressBook, int sortCriteria) {
    Contact temp;
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
            int cmp = 0;
            if (sortCriteria == 1)
                cmp = strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name);
            else if (sortCriteria == 2)
                cmp = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone);
            else if (sortCriteria == 3)
                cmp = strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email);

            if (cmp > 0) {
                temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        printf("\nName: %s\nPhone: %s\nEmail: %s\n", addressBook->contacts[i].name,
               addressBook->contacts[i].phone, addressBook->contacts[i].email);
    }
}