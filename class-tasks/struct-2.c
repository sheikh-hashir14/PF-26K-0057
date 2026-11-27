#include <stdio.h>

struct Address{
    int city;
    int h_no;
};

struct Student{
    char name[50];
    int r_no;
    struct Address address;
};

int main(){
    struct Student std_1;

    printf("Enter Your Name: ");
    fgets(std_1.name, 50, stdin);
    getchar();
    printf("Enter your Roll Number: ");
    scanf("%d", &std_1.r_no);
    printf("Enter Your Address Details: \n");
    printf("Enter your City Code: ");
    scanf("%d", &std_1.address.city);
    printf("Enter your House Number: ");
    scanf("%d", &std_1.address.h_no);

    printf("Your Details: \n%s\n%d\n%d\n%d\n", std_1.name, std_1.r_no, std_1.address.city, std_1.address.h_no);
    return 0;
}