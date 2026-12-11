#include <stdio.h>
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