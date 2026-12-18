#include <stdio.h>
#include "library.h"

int issueBook(void)
{
    int id=readInt("Enter book ID: ",1,999999);
    int index=findBook(id);

    if(index==-1){
        printf("Book not found!\n");
        return 0;
    }

    if(books[index].available==0){
        printf("No copies available!\n");
        return 0;
    }

    books[index].available--;
    printf("Book issued successfully!\n");
    return 1;
}

int returnBook(void)
{
    int id=readInt("Enter book ID: ",1,999999);
    int index=findBook(id);

    if(index==-1){
        printf("Book not found!\n");
        return 0;
    }

    if(books[index].available==books[index].quantity){
        printf("No issued copies to return!\n");
        return 0;
    }

    books[index].available++;
    printf("Book returned successfully!\n");
    return 1;
}

int deleteBook(void)
{
    int id=readInt("Enter book ID: ",1,999999);
    int index=findBook(id);

    if(index==-1){
        printf("Book not found!\n");
        return 0;
    }

    if(books[index].available!=books[index].quantity){
        printf("Cannot delete a book with issued copies!\n");
        return 0;
    }

    for(int i=index;i<bookCount-1;i++){
        books[i]=books[i+1];
    }

    bookCount--;
    printf("Book deleted successfully!\n");
    return 1;
}