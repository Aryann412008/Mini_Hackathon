#include <stdio.h>
#include <string.h>

#define FILE_NAME "expenses.txt"
#define CATEGORY_COUNT 4

const char *categories[] = {"Food", "Travel", "Shopping", "Other"};

struct Expense {
    int category;
    double amount;
    char note[80];
};

/* Read a line and discard extra characters if it is too long. */
int readLine(char text[], int size) {
    int ch;
    if (fgets(text, size, stdin) == NULL)
        return 0;

    if (strchr(text, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {}
    }
    text[strcspn(text, "\r\n")] = '\0';
    return 1;
}

void addExpense(void) {
    struct Expense e;
    char input[100], extra;
    FILE *file;
    int i, saved;

    for (i = 0; i < CATEGORY_COUNT; i++)
        printf("%d. %s\n", i + 1, categories[i]);

    printf("Choose a category: ");
    if (!readLine(input, sizeof input))
        return;
    if (sscanf(input, "%d %c", &e.category, &extra) != 1 ||
        e.category < 1 || e.category > CATEGORY_COUNT) {
        puts("Invalid category.");
        return;
    }

    printf("Amount (Rs): ");
    if (!readLine(input, sizeof input))
        return;
    if (sscanf(input, "%lf %c", &e.amount, &extra) != 1 ||
        !(e.amount >= 0.01 && e.amount <= 10000000.0)) {
        puts("Enter an amount from Rs 0.01 to Rs 1,00,00,000.");
        return;
    }

    printf("Short note: ");
    if (!readLine(e.note, sizeof e.note))
        return;
    if (e.note[strspn(e.note, " \t")] == '\0')
        strcpy(e.note, "(no note)");

    /* Append one record without replacing the previous expenses. */
    file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        puts("Could not open the expense file for writing.");
        return;
    }
    saved = fprintf(file, "%d %.2f %s\n", e.category, e.amount, e.note) >= 0;
    if (fclose(file) != 0)
        saved = 0;
    puts(saved ? "Expense saved." : "Could not save the expense.");
}

void showExpenses(int summaryOnly) {
    struct Expense e;
    double totals[CATEGORY_COUNT] = {0};
    double total = 0;
    int count = 0, i;
    char line[160];
    FILE *file = fopen(FILE_NAME, "r");

    if (file == NULL) {
        puts("No expense file to read. Add an expense first.");
        return;
    }

    if (!summaryOnly)
        printf("\n%-4s %-12s %12s  %s\n", "No.", "Category", "Amount (Rs)", "Note");

    while (fgets(line, sizeof line, file) != NULL) {
        if (sscanf(line, "%d %lf %79[^\n]", &e.category, &e.amount, e.note) != 3 ||
            e.category < 1 || e.category > CATEGORY_COUNT)
            continue;

        count++;
        totals[e.category - 1] += e.amount;
        total += e.amount;

        if (!summaryOnly)
            printf("%-4d %-12s %12.2f  %s\n",
                   count, categories[e.category - 1], e.amount, e.note);
    }
    fclose(file);

    if (count == 0) {
        puts("No expenses recorded.");
        return;
    }

    if (summaryOnly) {
        puts("\n--- Spending by category ---");
        for (i = 0; i < CATEGORY_COUNT; i++)
            printf("%-12s Rs %.2f\n", categories[i], totals[i]);
    }
    printf("\nTotal spent: Rs %.2f (%d expenses)\n", total, count);
}

int main(void) {
    char input[100], extra;
    int choice;

    for (;;) {
        puts("\n=== PERSONAL EXPENSE MANAGER ===");
        puts("1. Add expense\n2. View expenses\n3. Category summary\n4. Exit");
        printf("Enter choice: ");

        if (!readLine(input, sizeof input))
            break;
        if (sscanf(input, "%d %c", &choice, &extra) != 1) {
            puts("Please enter a number from 1 to 4.");
            continue;
        }

        switch (choice) {
            case 1: addExpense();    break;
            case 2: showExpenses(0); break;
            case 3: showExpenses(1); break;
            case 4: puts("Goodbye!"); return 0;
            default: puts("Please enter a number from 1 to 4.");
        }
    }
    return 0;
}
