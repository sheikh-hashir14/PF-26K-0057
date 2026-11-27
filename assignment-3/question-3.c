// MUHAMMAD HASHIR
// 26K-0057
// BAI-1B

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_LEN 100
#define TARGET_STOCK 10
#define REORDER_LEVEL 5
#define SUPPLIER_RATE 0.80f

struct Book {
    int id;
    char title[TITLE_LEN];
    float price;
    int quantity;
};

struct Book *allocateBooks(int n);
void inputBooks(struct Book *books, int n);
void displayBooks(struct Book *books, int n);
float calculateTotalValue(struct Book *books, int n);
int findMostExpensive(struct Book *books, int n);
float calculateMedianPrice(struct Book *books, int n);
float calculateReorderCost(struct Book *books, int n, int *reorderCount);

struct Book *allocateBooks(int n){
    struct Book *books = (struct Book *)malloc(n * sizeof(struct Book));
    return books;
}

void inputBooks(struct Book *books, int n){
    int i;
    for(i=0 ; i<n ; i++){
        printf("\nBook %d:\n", i+1);
        printf("ID: ");
        scanf("%d", &books[i].id);
        while (getchar() != '\n');
        printf("Title: ");
        fgets(books[i].title, TITLE_LEN, stdin);
        books[i].title[strcspn(books[i].title, "\n")] = '\0';
        printf("Price: ");
        scanf("%f", &books[i].price);
        printf("Quantity: ");
        scanf("%d", &books[i].quantity);
    }
}

void displayBooks(struct Book *books, int n){
    int i;
    printf("\n%-6s %-30s %10s %6s\n", "ID", "Title", "Price", "Qty");
    printf("------------------------------------------------------------\n");
    for(i=0 ; i<n ; i++){
        printf("%-6d %-30s %10.2f %6d\n", books[i].id, books[i].title, books[i].price, books[i].quantity);
    }
}

float calculateTotalValue(struct Book *books, int n){
    int i;
    float total = 0.0f;
    for (i=0 ; i<n ; i++){
        total += books[i].price * books[i].quantity;
    }
    return total;
}

int findMostExpensive(struct Book *books, int n){
    int i, maxIndex = 0;
    for(i = 1; i < n; i++){
        if(books[i].price > books[maxIndex].price){
            maxIndex = i;
        }
    }
    return maxIndex;
}

float calculateMedianPrice(struct Book *books, int n){
    int i, j;
    float temp, median;
    float *prices = (float *) malloc (n * sizeof(float));

    if(prices == NULL){
        printf("Memory allocation failed while calculating the median.\n");
        return 0.0f;
    }

    for(i = 0; i < n; i++){
        prices[i] = books[i].price;
    }

    for(i = 0; i < n - 1; i++){
        for(j = 0; j < n - 1 - i; j++){
            if(prices[j] > prices[j + 1]){
                temp = prices[j];
                prices[j] = prices[j + 1];
                prices[j + 1] = temp;
            }
        }
    }

    if(n % 2 == 1){
        median = prices[n / 2];
    }
    else{
        median = (prices[n / 2 - 1] + prices[n / 2]) / 2.0f;
    }

    free(prices);
    return median;
}

float calculateReorderCost(struct Book *books, int n, int *reorderCount){
    int i, toOrder;
    float cost, totalCost = 0.0f;

    *reorderCount = 0;
    for(i=0 ; i<n ; i++){
        if (books[i].quantity < REORDER_LEVEL) {
            toOrder = TARGET_STOCK - books[i].quantity;
            cost = toOrder * books[i].price * SUPPLIER_RATE;
            printf("%s - order %d copies - Rs. %.2f\n", books[i].title, toOrder, cost);
            totalCost += cost;
            (*reorderCount)++;
        }
    }
    return totalCost;
}

int main(){
    int n, maxIndex, reorderCount, ch;
    float totalValue, median, reorderCost;
    struct Book *books;

    do{
        printf("Number of books: ");
        if(scanf("%d", &n) != 1){
            n = 0;
        }
        while((ch = getchar()) != '\n' && ch != EOF);
        if(n <= 0){
            printf("Invalid input. The number of books must be greater than zero.\n");
            if(ch == EOF){
                return 1;
            }
        }
    }
    while(n <= 0);

    books = allocateBooks(n);
    if(books == NULL){
        printf("Memory allocation failed. The program will now end.\n");
        return 1;
    }

    inputBooks(books, n);

    displayBooks(books, n);

    totalValue = calculateTotalValue(books, n);
    maxIndex = findMostExpensive(books, n);
    median = calculateMedianPrice(books, n);

    printf("\nTotal inventory value: Rs. %.2f\n", totalValue);
    printf("Most expensive book: %s (Rs. %.2f)\n", books[maxIndex].title, books[maxIndex].price);
    printf("Median price: Rs. %.2f\n", median);

    printf("\nReorder report (stock below %d, restock to %d copies):\n", REORDER_LEVEL, TARGET_STOCK);
    reorderCost = calculateReorderCost(books, n, &reorderCount);
    if(reorderCount == 0){
        printf("No books need to be reordered.\n");
    }
    else{
        printf("Books to reorder: %d\n", reorderCount);
        printf("Total reorder cost: Rs. %.2f\n", reorderCost);
    }

    free(books);
    books = NULL;

    return 0;
}