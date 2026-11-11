//input: 
    //package id: int, 
    //package weight: float, 
    //customer type: int, 1/2,
    //delivery zone: int, 1/2/3,
    //spinner 1: int 2-9,
    //spinner 2: int 2-9,
    //control value: int 

//calc
    //get last digit of package id, % 10
    //add digit to control value to get dispatch limit
    //if spinner 1 == spinner 2, score = 10 * spinner reading
    //else score = spinner 1 * spinner 2
    //if sum of spinner readings == dispatch limit, manual inspection
    //else check delivery priority
        //for International Packages (1) 
            //if weight > 20, print Restricted
            //else if score >= 50, print High Priority
            //else display standard
        //for national packages(2)
            //if premium customer(2), and score >= 40, display High Priority
            //if regular customer(1), and score >= 50, display High Priority
            //else display Standard
        //for Local Packages
            //if weight <= 5 and score >= 30, display Express
            //else display standard
        
        //if premium package(2) and score >= 60, display Premium Priority Upgrade

#include <stdio.h>

int main(){
    int package_id, c_type, zone, spin_1, spin_2, control_value;
    float weight;
    do{
        printf("Enter Your 5 Digit Package ID: ");
        scanf("%d", &package_id);
    }
    while (package_id > 99999 && package_id > 0);

    printf("Enter the Weight of Package(kg): ");
    scanf("%f", &weight);

    do{
        printf("Enter your Customer Type: \n1: Regular\n2: Premium\n");
        scanf("%d", &c_type);
    }
    while(c_type < 1 || c_type > 2);

    do{
        printf("Enter your Delivery Location: \n");
        printf("1. Local\n2. National\n3. International\n");
        scanf("%d", &zone);
    }
    while(zone < 1 || zone > 3);

    do{
        printf("Enter 1st Spinner Value(2-9): ");
        scanf("%d", &spin_1);
    }
    while(spin_1 < 2 || spin_1 > 9);

    do{
        printf("Enter 2nd Spinner Value(2-9): ");
        scanf("%d", &spin_2);
    }
    while(spin_2 < 2 || spin_2 > 9);

    do{
        printf("Enter a Control Value(greater than 0): ");
        scanf("%d", &control_value);
    }
    while(control_value <= 0);

    int dispatch_lim = control_value + (package_id % 10);
    
    int score;
    if(spin_1 == spin_2){
        score = 10 * spin_1;
    }
    else{
        score = spin_1 * spin_2;
    }

    if((spin_1+spin_2) == dispatch_lim){
        printf("Manual Selection");
    }
    else{
        switch(zone){
            case 3:
                if(weight > 20) printf("Restricted Package\n");
                else if(score >= 50) printf("High Priority Package\n");
                else printf("Standard Package\n");
                break;
            
            case 2:
                if(c_type == 2 && score >= 40) printf("High Priority Package\n");
                else if(c_type == 1 && score >= 50) printf("High Priority Package\n");
                else printf("Standard Package\n");
                break;

            case 1:
                if(weight <= 5 && score >= 30) printf("Express Package\n");
                else printf("Standard Package\n");
                break;
        }
        
        if(c_type == 2 && score >= 60) printf("Premium Priority Package Upgrade\n");
    }
    return 0;
}