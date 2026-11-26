#include <stdio.h>
#include <string.h>

void addRecords() {
    FILE *file = fopen("lostfound.txt", "a");
    if (file == NULL) {
        printf("Error: Unable to open lostfound.txt for appending.\n");
        return;
    }

    int count;
    char item[100];
    char location[100];
    char contactId[50];

    printf("How many records do you want to add? ");
    scanf("%d", &count);
    getchar();

    for (int i = 0; i < count; i++) {
        printf("\nRecord %d:\n", i + 1);

        printf("Enter item name: ");
        fgets(item, sizeof(item), stdin);
        item[strcspn(item, "\n")] = '\0';

        printf("Enter location: ");
        fgets(location, sizeof(location), stdin);
        location[strcspn(location, "\n")] = '\0';

        printf("Enter student contact ID: ");
        fgets(contactId, sizeof(contactId), stdin);
        contactId[strcspn(contactId, "\n")] = '\0';

        fprintf(file, "%s | %s | %s\n", item, location, contactId);
    }

    fclose(file);
    printf("\nRecords saved successfully.\n");
}

void displayRecords() {
    FILE *file = fopen("lostfound.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open lostfound.txt or no records exist yet.\n");
        return;
    }

    char line[300];
    int empty = 1;

    printf("\n--- All Lost & Found Records ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
        empty = 0;
    }

    if (empty) {
        printf("No records found in the file.\n");
    }

    fclose(file);
}

void searchRecord() {
    FILE *file = fopen("lostfound.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open lostfound.txt or no records exist yet.\n");
        return;
    }

    char searchItem[100];
    char line[300];
    char item[100], location[100], contactId[50];
    int found = 0;

    printf("Enter item name to search: ");
    fgets(searchItem, sizeof(searchItem), stdin);
    searchItem[strcspn(searchItem, "\n")] = '\0';

    printf("\n--- Search Results ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(line, " %99[^|] | %99[^|] | %49[^\n]", item, location, contactId) == 3) {
            item[strcspn(item, " ")] = '\0';
            if (strcmp(item, searchItem) == 0) {
                printf("Item: %s | Location: %s | Contact ID: %s\n", item, location, contactId);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No matching record found for \"%s\".\n", searchItem);
    }

    fclose(file);
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Campus Lost & Found System ===\n");
        printf("1. Add New Records\n");
        printf("2. Display All Records\n");
        printf("3. Search Record by Item Name\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            addRecords();
        } else if (choice == 2) {
            displayRecords();
        } else if (choice == 3) {
            searchRecord();
        } else if (choice == 4) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}