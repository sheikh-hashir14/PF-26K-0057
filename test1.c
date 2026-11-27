////pascal triangle
//
//1
//1 1
//1 2 1
//1 3 3 1
//1 4 6 4 1
//
//n = 0, c = 0
//row n (1): 1
//n = 1, c = 0, c = 1
//row n (2): 1, 1
//n = 2, 
//row n (3): 1, row[n-1][0]+row[n-1][1], 1
//n = 3
//row n (4): 1, row[n-1][0]+row[n-1][1], row[n-1][1]+row[n-1][2], 1
//n = 4
//row n (5): 1, row[n-1][0]+row[n-1][1], row[n-1][1]+row[n-1][2], row[n-1][2]+row[n-1][3], 1
//



#include <stdio.h>

int calc_value(int row, int col){
    if(col == 0 || col == row){
        return 1;
    }
    else{
        int value = calc_value(row-1, col-1) + calc_value(row-1, col);
        return value;
    }
}

int main(){
    int num_rows;

    printf("Enter the Number of Rows of Pascal triangle: ");
    scanf("%d", &num_rows);
    
    for(int i=0 ; i<num_rows ; i++){
        for(int j=0 ; j<i+1 ; j++){
            int value = calc_value(i, j);
            printf("%d ", value);
        }
        printf("\n");
    }
}