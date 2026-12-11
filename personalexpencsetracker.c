#include <stdio.h>
#include <string.h>

struct Expense {
    char category[30];
    char note[50];
    float amount;
};

/* Discards the rest of the current input line */
void clearInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int loadExpenses(struct Expense list[]) {
    FILE *fp = fopen("expenses.txt", "r");
    int count = 0;

    if (fp == NULL) {
        return 0;
    }

    while (count < 100 && fscanf(fp, "%29s %49s %f",
                                 list[count].category,
                                 list[count].note,
                                 &list[count].amount) == 3) {
        count++;
    }

    fclose(fp);
    return count;
}

void saveExpenses(struct Expense list[], int count) {
    FILE *fp = fopen("expenses.txt", "w");
    int i;

    if (fp == NULL) {
        printf("Could not open file to save.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s %s %.2f\n", list[i].category, list[i].note, list[i].amount);
    }

    fclose(fp);
}

int main() {
    struct Expense expenses[100];
    int count = loadExpenses(expenses);
    int choice = 0;
    int result;
    int i;

    while (choice != 5) {
        printf("\n--- Expense Tracker ---\n");
        printf("1. Add Expense\n");
        printf("2. View All Expenses\n");
        printf("3. View Total by Category\n");
        printf("4. Delete Expense by Number\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        result = scanf("%d", &choice);
        if (result == EOF) {
            saveExpenses(expenses, count);
            break;
        }
        if (result != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInput();
            choice = 0;
            continue;
        }
        clearInput();

        if (choice == 1) {
            if (count >= 100) {
                printf("Limit reached (100 expenses).\n");
            } else {
                float amount;

                printf("Category (one word, e.g. Food): ");
                scanf("%29s", expenses[count].category);
                clearInput();

                printf("Note (one word, e.g. Lunch): ");
                scanf("%49s", expenses[count].note);
                clearInput();

                printf("Amount: ");
                if (scanf("%f", &amount) != 1 || amount <= 0) {
                    printf("Invalid amount. Expense not saved.\n");
                } else {
                    expenses[count].amount = amount;
                    count++;
                    saveExpenses(expenses, count);
                    printf("Saved!\n");
                }
                clearInput();
            }
        } else if (choice == 2) {
            float total = 0;
            if (count == 0) {
                printf("No expenses yet.\n");
            } else {
                printf("\nNo.  Category      Note            Amount\n");
                for (i = 0; i < count; i++) {
                    printf("%-4d %-13s %-15s %.2f\n",
                           i + 1,
                           expenses[i].category,
                           expenses[i].note,
                           expenses[i].amount);
                    total += expenses[i].amount;
                }
                printf("Total Spent: %.2f\n", total);
            }
        } else if (choice == 3) {
            char searchCat[30];
            float catTotal = 0;

            printf("Enter category to check: ");
            scanf("%29s", searchCat);
            clearInput();

            for (i = 0; i < count; i++) {
                if (strcmp(expenses[i].category, searchCat) == 0) {
                    catTotal += expenses[i].amount;
                }
            }
            printf("Total for %s: %.2f\n", searchCat, catTotal);
        } else if (choice == 4) {
            if (count == 0) {
                printf("No expenses to delete.\n");
            } else {
                int delNum;
                int j;

                printf("\nNo.  Category      Note            Amount\n");
                for (i = 0; i < count; i++) {
                    printf("%-4d %-13s %-15s %.2f\n",
                           i + 1,
                           expenses[i].category,
                           expenses[i].note,
                           expenses[i].amount);
                }

                printf("Enter expense number to delete (1 to %d): ", count);
                if (scanf("%d", &delNum) != 1 || delNum < 1 || delNum > count) {
                    printf("Invalid expense number.\n");
                } else {
                    for (j = delNum - 1; j < count - 1; j++) {
                        expenses[j] = expenses[j + 1];
                    }
                    count--;
                    saveExpenses(expenses, count);
                    printf("Expense #%d deleted.\n", delNum);
                }
                clearInput();
            }
        } else if (choice == 5) {
            saveExpenses(expenses, count);
            printf("Bye!\n");
        } else {
            printf("Invalid choice.\n");
        }
    }

    return 0;
}