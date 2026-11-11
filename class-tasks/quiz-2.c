#include <stdio.h>

void inputArray(float marks[10][4]){
    int i, j;

    for(i=0 ; i<10 ; i++){
        printf("Student %d\n", i+1);
        for(j=0 ; j<3 ; j++){
            printf("Enter Subject %d marks: ", j+1);
            scanf("%f", &marks[i][j]);
        }
    }
}

void calcGPA(float marks[10][4]){
    int student, subj;
    float subj_gp[3][2];
    for(student=0 ; student<10 ; student++){
        for(subj=0 ; subj<3 ; subj++){
            if(marks[student][subj] <= 100 && marks[student][subj] >= 85){
                subj_gp[subj][1] = 4.00;
            }
            else if(marks[student][subj] <= 84 && marks[student][subj] >= 80){
                subj_gp[subj][1] = 3.70;
            }
            else{
                subj_gp[subj][1] = 3.30;
            }
        }
        marks[student][3] = ((subj_gp[0][1]*3)+(subj_gp[1][1]*3)+(subj_gp[2][1]*2))/8;
        printf("Student %d GPA = %.2f\n", student+1, marks[student][3]);
    }
}

int main(){
    float std_marks[10][4];
    inputArray(std_marks);
    calcGPA(std_marks);
    return 0;
}