#include <stdio.h>
#include <string.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.csv", "w");
    if (!fp) {
        printf("Error saving contacts.\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    fclose(fp);
}

void loadContactsFromFile(AddressBook *addressBook) {
    FILE *fp = fopen("contacts.csv", "r");
    if (!fp) return;

    char line[150];
    while (fgets(line, sizeof(line), fp)) {
        Contact c;
        // Parse CSV line into name, phone, email
        if (sscanf(line, "%49[^,],%19[^,],%49[^\n]",
                   c.name, c.phone, c.email) == 3) {
            if (addressBook->contactCount < MAX_CONTACTS) {
                addressBook->contacts[addressBook->contactCount++] = c;
            }
        }
    }
    fclose(fp);
}