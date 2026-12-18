#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "library.h"

Book books[MAX_BOOKS];
int bookCount = 0;
static void readLine(const char *prompt, char *line)
{
    int ch;

    while (1) {
        printf("%s", prompt);

        if (fgets(line, 256, stdin) == NULL) {
            printf("\nInput closed.\n");
            exit(EXIT_FAILURE);
        }

        if (strchr(line, '\n') != NULL) {
            line[strcspn(line, "\n")] = '\0';
            return;
        }

        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        printf("Input is too long. Try again.\n");
    }
}
int readInt(const char *prompt, int min, int max)
{
    char line[256];
    char *end;
    long value;

    while (1) {
        readLine(prompt, line);

        errno = 0;
        value = strtol(line, &end, 10);

        if (end != line && errno == 0) {
            while (isspace((unsigned char)*end)) {
                end++;
            }

            if (*end == '\0' &&
                value >= min && value <= max) {
                return (int)value;
            }
        }

        printf("Invalid input. Enter a number from %d to %d.\n",
               min, max);
    }
}
void readText(const char *prompt, char *text, int size)
{
    char line[256];

    while (1) {
        readLine(prompt, line);

        if (strlen(line) > 0 &&
            strlen(line) < (size_t)size) {
            strcpy(text, line);
            return;
        }

        printf("Enter between 1 and %d characters.\n",
               size - 1);
    }
}
void showMenu(void)
{
    printf("\n====================================\n");
    printf("     LIBRARY MANAGEMENT SYSTEM\n");
    printf("====================================\n");
    printf("      Developed by Harun & Tasin\n");
    printf("------------------------------------\n");
    printf("Total book records: %d\n", bookCount);
    printf("------------------------------------\n");
    printf("1. Add Book\n");
    printf("2. Display All Books\n");
    printf("3. Search Book\n");
    printf("4. Issue Book\n");
    printf("5. Return Book\n");
    printf("6. Delete Book\n");
    printf("0. Exit\n");
    printf("====================================\n");
}
int main(void)
{
    int choice;
    int changed;
    int unsaved = 0;

    if (!loadBooks()) {
        printf("Unable to load library records.\n");
        return 1;
    }

    do {
        showMenu();

        choice = readInt("Enter your choice: ", 0, 6);
        changed = 0;

        switch (choice) {
            case 1:
                changed = addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                changed = issueBook();
                break;

            case 5:
                changed = returnBook();
                break;

            case 6:
                changed = deleteBook();
                break;

            case 0:
                printf("\nThank you for using our system!\n");
                break;
        }

        if (changed) {
            unsaved = 1;
        }

        if (unsaved) {
            if (saveBooks()) {
                unsaved = 0;
                printf("Records saved successfully.\n");
            } else {
                printf("Warning: Records could not be saved.\n");
            }
        }

    } while (choice != 0);

    return unsaved ? 1 : 0;
}