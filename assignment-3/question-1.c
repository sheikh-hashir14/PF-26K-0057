// MUHAMMAD HASHIR
// 26K-0057
// BAI-1B

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREA 0
#define PERIMETER 1
#define DISTANCE 2
#define DOT 0
#define LINE 1
#define TRIANGLE 2
#define SQUARE 3
#define RECTANGLE 4

typedef struct{
    int type;
    float x;
    float y;
} Dot;

typedef struct{
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct{
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct {
    int type;
    float x, y;    // bottom-left corner
    float side;
} Square;

typedef struct{
    int type;
    float x, y;
    float width, height;
} Rectangle;

float distanceFromOrigin(float x, float y){
    float distance = sqrtf((x*x)+(y*y));
    return distance;
}

float length(float x1, float x2, float y1, float y2){
    float len = sqrtf(((x2-x1)*(x2-x1))+((y2-y1)*(y2-y1)));
    return len;
}

float calculateProperty(void *shapePtr, int propertyType){
    switch(*(int*)shapePtr){
        case DOT:
            Dot *d = (Dot*)shapePtr;
            printf("Shape: Dot\n");
            if(propertyType == DISTANCE) return distanceFromOrigin(d->x, d->y);
            else return -1;
            break;

        case LINE:
            Line *l = (Line*)shapePtr;
            printf("Shape: Line\n");
            if(propertyType == PERIMETER) return length(l->x1, l->x2, l->y1, l->y2);
            else return -1; 
            break;

        case TRIANGLE:
            Triangle *t = (Triangle*)shapePtr;
            printf("Shape: Triangle\n");
            float l1 = length(t->x1, t->x2, t->y1, t->y2);
            float l2 = length(t->x2, t->x3, t->y2, t->y3);
            float l3 = length(t->x1, t->x3, t->y1, t->y3);
            float s = (l1 + l2 + l3) / 2;
            if(propertyType == AREA) return sqrtf(s * (s - l1) * (s - l2) * (s - l3));                                               /// FIX THIS
            else if(propertyType == PERIMETER) return (l1 + l2 + l3);
            else return -1;
            break;
            
        case SQUARE:
            Square *s = (Square*)shapePtr;
            if (propertyType == AREA) return s->side * s->side;
            else if(propertyType == PERIMETER) return 4 * s->side;
            else if(propertyType == DISTANCE) return distanceFromOrigin(s->x, s->y);
            else return -1;

        case RECTANGLE:
            Rectangle *r = (Rectangle*)shapePtr;
            printf("Shape: Rectangle\n");
            if(propertyType == PERIMETER) return ((2*(r->width))+(2*(r->height)));
            else if(propertyType == AREA) return ((r->width) * (r->height));
            else if(propertyType == DISTANCE) return distanceFromOrigin(r->x, r->y);
            else return -1;
            break;
        default:
            printf("Invalid Shape Type: Try Again\n");
            return 0;
    }
}

int main(){
    Dot *dot = malloc (sizeof(Dot));                   
    Line *line = malloc (sizeof(Line));                 
    Triangle *triangle =  malloc (sizeof(Triangle));    
    Rectangle *rectangle =  malloc (sizeof(Rectangle)); 
    Square *square = malloc(sizeof(Square));

    dot->type = DOT;
    dot->x = 6;
    dot->y = 7;

    line->type = LINE;
    line->x1 = 4;
    line->y1 = 6;
    line->x2 = 8;
    line->y2 = 7;
    
    triangle->type = TRIANGLE;
    triangle->x1 = 2;
    triangle->y1 = 3;
    triangle->x2 = 5;
    triangle->y2 = 6;
    triangle->x3 = 8;
    triangle->y3 = 10;

    square->type = SQUARE;
    square->x = 1;
    square->y = 1;
    square->side = 4;

    rectangle->type = RECTANGLE;
    rectangle->x = 2;
    rectangle->y = 3;
    rectangle->width = 15;
    rectangle->height = 13;

    void *shapes[] = {dot, line, triangle, square, rectangle};
    int count = sizeof(shapes) / sizeof(shapes[0]);

    for(int i=0 ; i<count ; i++){
        for(int p=AREA ; p<=DISTANCE ; p++) {
            float result = calculateProperty(shapes[i], p);
            if(result == -1) printf("Not a Valid Property for this Shape\n");
            else printf("Result: %.2f\n", result);
        }
    }

    for(int i=0 ; i<count ; i++){
        free(shapes[i]);
    }

    return 0;
}