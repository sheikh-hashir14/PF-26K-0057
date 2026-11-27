#include <stdio.h>
#include <stdlib.h>

int main(){
    int n_int;
    printf("Enter the amount of Integers you want to store: ");
    scanf("%d", &n_int);

    int *mem_addr = (int *)malloc(n_int * sizeof(int));

    for(int i=0 ; i<n_int ; i++){
        printf("Enter your Number %d: ", i+1);
        scanf("%d", &mem_addr[i]);
    }

    for(int i=0 ; i<n_int ; i++){
        printf("Number %d: %d", i+1, mem_addr[i]);
    }
    return 0;
}