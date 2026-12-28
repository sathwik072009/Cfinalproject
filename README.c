#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 50
#define TITLE_LEN 45
#define FINE_RATE 2.0f

/* Reads one line, drops the newline, discards any overflow. Exits on EOF. */
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) exit(0);
    char *nl = strchr(buf, '\n');
    if (nl) *nl = '\0';
    else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
}

/* Repeats the prompt until a whole number >= min is entered. */
int readInt(const char *prompt, int min) {
    char line[32], extra;
    int value;
    while (1) {
        printf("%s", prompt);
        readLine(line, sizeof line);
        if (sscanf(line, "%d %c", &value, &extra) == 1 && value >= min)
            return value;
        printf("Invalid input. Enter a whole number >= %d.\n", min);
    }
}

int overdueDays(int kept, int allowed) {
    return kept > allowed ? kept - allowed : 0;
}

void addBook(char titles[][TITLE_LEN], int allowed[], int kept[],
             float fines[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Record list is full.\n");
        return;
    }
    int i = *count;
    do {
        printf("Book title: ");
        readLine(titles[i], TITLE_LEN);
    } while (strspn(titles[i], " \t") == strlen(titles[i]));

    allowed[i] = readInt("Allowed days: ", 1);
    kept[i] = readInt("Days kept: ", 0);
    fines[i] = overdueDays(kept[i], allowed[i]) * FINE_RATE;
    (*count)++;
    printf("Recorded. Fine: %.2f\n", fines[i]);
}

/* Prints all records, or only overdue ones if overdueOnly is 1. */
void display(char titles[][TITLE_LEN], int allowed[], int kept[],
             float fines[], int count, int overdueOnly) {
    int shown = 0;
    for (int i = 0; i < count; i++) {
        int over = overdueDays(kept[i], allowed[i]);
        if (overdueOnly && over == 0) continue;
        if (shown == 0)
            printf("\n%-4s %-44s %7s %5s %7s %10s\n",
                   "No.", "Title", "Allowed", "Kept", "Overdue", "Fine");
        printf("%-4d %-44s %7d %5d %7d %10.2f\n",
               i + 1, titles[i], allowed[i], kept[i], over, fines[i]);
        shown++;
    }
    if (shown == 0)
        printf(overdueOnly ? "No overdue books.\n" : "No records yet.\n");
}

float totalFines(const float fines[], int count) {
    float total = 0;
    for (int i = 0; i < count; i++) total += fines[i];
    return total;
}

int main(void) {
    char bookTitles[MAX_BOOKS][TITLE_LEN];
    int allowedDays[MAX_BOOKS], daysKept[MAX_BOOKS];
    float fines[MAX_BOOKS];
    int count = 0, choice;

    do {
        printf("\n1. Add book\n2. Show all records\n3. Show overdue books\n"
               "4. Show total fines\n0. Exit\n");
        choice = readInt("Choice: ", 0);
        switch (choice) {
            case 1: addBook(bookTitles, allowedDays, daysKept, fines, &count); break;
            case 2: display(bookTitles, allowedDays, daysKept, fines, count, 0); break;
            case 3: display(bookTitles, allowedDays, daysKept, fines, count, 1); break;
            case 4: printf("Total fines: %.2f\n", totalFines(fines, count)); break;
            case 0: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
