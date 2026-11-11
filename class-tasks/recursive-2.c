#include <stdio.h>

int n;

int add(int n);

int main(){
    printf("Enter a Number to find sum up to: ");
    scanf("%d", &n);
    int sum = add(n);
    printf("Sum: %d", sum);
}

int add(int n){
    if(n>0){
        int sum = n + add(n-1);
        return sum;
    }
    else return 0;
}