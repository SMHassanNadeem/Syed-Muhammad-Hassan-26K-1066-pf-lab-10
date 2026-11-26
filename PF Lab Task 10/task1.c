#include <stdio.h>
#include <string.h>

int main() {
    FILE *file;
    int num_expenses;
    char description[100];
    float amount;
    char line[150];

    file = fopen("expenses.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return 1;
    }

    printf("How many expenses would you like to record? ");
    scanf("%d", &num_expenses);
    getchar();

    for (int i = 0; i < num_expenses; i++) {
        printf("\nExpense %d:\n", i + 1);
        
        printf("Enter description: ");
        fgets(description, sizeof(description), stdin);
        description[strcspn(description, "\n")] = '\0';

        printf("Enter amount: ");
        scanf("%f", &amount);
        getchar();

        fprintf(file, "%s: %.2f\n", description, amount);
    }

    fclose(file);
    printf("\nExpenses saved successfully!\n");

    file = fopen("expenses.txt", "r");
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        return 1;
    }

    printf("\n--- Recorded Expenses ---\n");
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s", line);
    }

    fclose(file);

    return 0;
}