#include <stdio.h>
#include <errno.h>
#include <string.h>
#include "library.h"

#define DATA_FILE "library.dat"

// Save library records permanently
int saveBooks(void)
{
    FILE *file = fopen(DATA_FILE, "wb");

    if (file == NULL) {
        printf("Error opening data file!\n");
        return 0;
    }

    int success = 1;

    if (fwrite(&bookCount, sizeof(int), 1, file) != 1) {
        success = 0;
    }

    if (success &&
        fwrite(books, sizeof(Book), bookCount, file)
        != (size_t)bookCount) {
        success = 0;
    }

    if (fclose(file) != 0) {
        success = 0;
    }

        return success;
}
int loadBooks(void)
{
    FILE *file = fopen(DATA_FILE, "rb");

    if (file == NULL) {
        if (errno == ENOENT) {
            bookCount = 0;
            return 1;
        }
        return 0;
    }

    int count;

    if (fread(&count, sizeof(int), 1, file) != 1 ||
        count < 0 || count > MAX_BOOKS) {
        fclose(file);
        return 0;
    }

    if (fread(books, sizeof(Book), count, file)
        != (size_t)count) {
        fclose(file);
        return 0;
    }

    fclose(file);

    for (int i = 0; i < count; i++) {
        if (books[i].id <= 0 ||
            books[i].quantity <= 0 ||
            books[i].available < 0 ||
            books[i].available > books[i].quantity ||
            memchr(books[i].title, '\0', TEXT_SIZE) == NULL ||
            memchr(books[i].author, '\0', TEXT_SIZE) == NULL) {
            return 0;
        }
    }

    bookCount = count;

    printf("%d book record(s) loaded successfully.\n",
           bookCount);

    return 1;
}