#include <stdio.h>
#include "library.h"

int findBook(int id)
{
    for(int i=0;i<bookCount;i++){
        if(books[i].id==id){
            return i;
        }
    }
    return -1;
}
int addBook(void)
{
    if(bookCount>=MAX_BOOKS){
        printf("Library is full!\n");
        return 0;
    }

    Book b;
    b.id=readInt("Enter book ID: ",1,999999);

    if(findBook(b.id)!=-1){
        printf("Book ID already exists!\n");
        return 0;
    }

    readText("Enter book title: ",b.title,TEXT_SIZE);
    readText("Enter author name: ",b.author,TEXT_SIZE);

    b.quantity=readInt("Enter quantity: ",1,10000);
    b.available=b.quantity;

    books[bookCount]=b;
    bookCount++;

    printf("Book added successfully!\n");
    return 1;
}
void displayBooks(void)
{
    if(bookCount==0){
        printf("No books available!\n");
        return;
    }

    for(int i=0;i<bookCount;i++){
        printf("\nBook ID: %d\n",books[i].id);
        printf("Title: %s\n",books[i].title);
        printf("Author: %s\n",books[i].author);
        printf("Total copies: %d\n",books[i].quantity);
        printf("Available: %d\n",books[i].available);
        printf("------------------------\n");
    }
}
void searchBook(void)
{
    int id=readInt("Enter book ID: ",1,999999);
    int index=findBook(id);

    if(index==-1){
        printf("Book not found!\n");
        return;
    }

    printf("Book found!\n");
    printf("Title: %s\n",books[index].title);
    printf("Author: %s\n",books[index].author);
    printf("Total copies: %d\n",books[index].quantity);
    printf("Available: %d\n",books[index].available);
}