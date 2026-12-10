#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_BOOKS 100
#define TEXT_SIZE 80

// Structure for storing book information
typedef struct {
    int id;
    char title[TEXT_SIZE];
    char author[TEXT_SIZE];
    int quantity;
    int available;
} Book;

// Shared variables
extern Book books[MAX_BOOKS];
extern int bookCount;

// Input functions
int readInt(const char *prompt, int min, int max);
void readText(const char *prompt, char *text, int size);

// Book management - Harun
int findBook(int id);
int addBook(void);
void displayBooks(void);
void searchBook(void);

// Transaction management - Tasin
int issueBook(void);
int returnBook(void);
int deleteBook(void);

// File handling - Tasin
int saveBooks(void);
int loadBooks(void);

#endif