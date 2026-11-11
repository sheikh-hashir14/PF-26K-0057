#include <stdio.h>

struct Book{
    int bookId;
    char title[50];
    char author[50];
    int qtty;
    float price;
    float totalValue;
};

int main(){
    int n_o_books;
    printf("Enter the Number of Books: ");
    scanf("%d", &n_o_books);

    struct Book books[n_o_books];

    for(int i=0 ; i<n_o_books ; i++){
        printf("----------BOOK %d----------\n", i);
        
        printf("Enter Book ID: ");
        scanf("%d", &books[i].bookId);

        getchar();

        printf("Enter Book Title: ");
        fgets(books[i].title, 50, stdin);

        printf("Enter Book Author: ");
        fgets(books[i].author, 50, stdin);

        printf("Enter the Quantity of Books available: ");
        scanf("%d", &books[i].qtty);

        printf("Enter the Price of Each book: ");
        scanf("%f", &books[i].price);

        books[i].totalValue = books[i].price * books[i].qtty;
    }

    float max_Value = -1;
    int high_val_book = 0;

    for(int i=0 ; i<n_o_books ; i++){
        printf("Book ID: %d\nTitle: %sAuthor: %sQuantity: %d\nPrice: %.2f\n", books[i].bookId, books[i].title, books[i].author, books[i].qtty, books[i].price);
        printf("Total Value: %.2f", books[i].totalValue);

        if(books[i].totalValue > max_Value){
            max_Value = books[i].totalValue;
            high_val_book = i;
        }
    }
    printf("Highest Value Book: BookID: %d", books[high_val_book].bookId);
    

}