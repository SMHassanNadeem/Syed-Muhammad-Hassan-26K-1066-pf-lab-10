#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int id;
    char title[100];
    char author[100];
    int copies;
};

int idExists(int id) {
    FILE *file = fopen("books.dat", "rb");
    if (file == NULL) {
        return 0;
    }

    struct Book b;
    while (fread(&b, sizeof(struct Book), 1, file) == 1) {
        if (b.id == id) {
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    return 0;
}

void addBooks() {
    int count;
    printf("How many books do you want to add? ");
    scanf("%d", &count);
    getchar();

    for (int i = 0; i < count; i++) {
        struct Book b;
        printf("\nBook %d:\n", i + 1);

        printf("Enter Book ID: ");
        scanf("%d", &b.id);
        getchar();

        if (idExists(b.id)) {
            printf("Book ID %d already exists. Skipping entry.\n", b.id);
            continue;
        }

        printf("Enter Title: ");
        fgets(b.title, sizeof(b.title), stdin);
        b.title[strcspn(b.title, "\n")] = '\0';

        printf("Enter Author Name: ");
        fgets(b.author, sizeof(b.author), stdin);
        b.author[strcspn(b.author, "\n")] = '\0';

        printf("Enter Available Copies: ");
        scanf("%d", &b.copies);
        getchar();

        FILE *file = fopen("books.dat", "ab");
        if (file == NULL) {
            printf("Error: Unable to open books.dat for writing.\n");
            return;
        }

        fwrite(&b, sizeof(struct Book), 1, file);
        fclose(file);
        printf("Book added successfully.\n");
    }
}

void displayBooks() {
    FILE *file = fopen("books.dat", "rb");
    if (file == NULL) {
        printf("No records found or unable to open books.dat.\n");
        return;
    }

    struct Book b;
    int empty = 1;

    printf("\n--- All Library Books ---\n");
    while (fread(&b, sizeof(struct Book), 1, file) == 1) {
        printf("ID: %d | Title: %s | Author: %s | Available Copies: %d\n",
               b.id, b.title, b.author, b.copies);
        empty = 0;
    }

    if (empty) {
        printf("No book records stored in the file.\n");
    }

    fclose(file);
}

void searchBook() {
    FILE *file = fopen("books.dat", "rb");
    if (file == NULL) {
        printf("No records found or unable to open books.dat.\n");
        return;
    }

    int searchId;
    struct Book b;
    int found = 0;

    printf("Enter Book ID to search: ");
    scanf("%d", &searchId);
    getchar();

    while (fread(&b, sizeof(struct Book), 1, file) == 1) {
        if (b.id == searchId) {
            printf("\n--- Book Found ---\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nAvailable Copies: %d\n",
                   b.id, b.title, b.author, b.copies);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book with ID %d does not exist.\n", searchId);
    }

    fclose(file);
}

void updateCopies() {
    FILE *file = fopen("books.dat", "rb+");
    if (file == NULL) {
        printf("No records found or unable to open books.dat.\n");
        return;
    }

    int targetId, newCopies;
    struct Book b;
    int found = 0;

    printf("Enter Book ID to update copies: ");
    scanf("%d", &targetId);
    getchar();

    while (fread(&b, sizeof(struct Book), 1, file) == 1) {
        if (b.id == targetId) {
            printf("Current Copies for \"%s\": %d\n", b.title, b.copies);
            printf("Enter new number of available copies: ");
            scanf("%d", &newCopies);
            getchar();

            b.copies = newCopies;
            fseek(file, -(long)sizeof(struct Book), SEEK_CUR);
            fwrite(&b, sizeof(struct Book), 1, file);
            printf("Available copies updated successfully.\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book with ID %d does not exist.\n", targetId);
    }

    fclose(file);
}

void deleteBook() {
    FILE *file = fopen("books.dat", "rb");
    if (file == NULL) {
        printf("No records found or unable to open books.dat.\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");
    if (temp == NULL) {
        printf("Error: Unable to create temporary file.\n");
        fclose(file);
        return;
    }

    int deleteId;
    struct Book b;
    int found = 0;

    printf("Enter Book ID to delete: ");
    scanf("%d", &deleteId);
    getchar();

    while (fread(&b, sizeof(struct Book), 1, file) == 1) {
        if (b.id == deleteId) {
            found = 1;
        } else {
            fwrite(&b, sizeof(struct Book), 1, temp);
        }
    }

    fclose(file);
    fclose(temp);

    if (found) {
        remove("books.dat");
        rename("temp.dat", "books.dat");
        printf("Book with ID %d deleted successfully.\n", deleteId);
    } else {
        remove("temp.dat");
        printf("Book with ID %d does not exist.\n", deleteId);
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Library Book Management System ===\n");
        printf("1. Add New Books\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by ID\n");
        printf("4. Update Available Copies\n");
        printf("5. Delete Book Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            addBooks();
        } else if (choice == 2) {
            displayBooks();
        } else if (choice == 3) {
            searchBook();
        } else if (choice == 4) {
            updateCopies();
        } else if (choice == 5) {
            deleteBook();
        } else if (choice == 6) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}