//Factorial of n via recursive function: 
//factorial formula is n . n-1 . n-2 ....
//or, n --> -1 --> n-1 --> -1 --> n-2
// so we subtract multiply each result with a decremented number


#include <stdio.h>

int fact(int n){
    if(n==0){
        return 1;
    }
    else{
        return n * fact(n-1);
    }
}

int main(){
    int num;
    printf("Enter a Number to Find Factorial: ");
    scanf("%d", &num);

    int factorial = fact(num);
    printf("Factorial of %d = %d", num, factorial);

}