// MUHAMMAD HASHIR
// 26K-0057
// BAI-1B

#include <stdio.h>
#include <stdlib.h>

int **allocateGrid(int n){
    int **grid = (int **) malloc (n * sizeof(int *));
    
    if(grid == NULL) return NULL;
 
    for(int i=0 ; i<n ; i++){
        grid[i] = (int *) malloc (n * sizeof(int));
        if(grid[i] == NULL){
            for(int j=0 ; j<i ; j++){
                free(grid[j]);
            }
            free(grid);
            return NULL;
        }
    }
    return grid;
}

void freeGrid(int **grid, int n){
    if(grid == NULL) return;
    for(int i=0 ; i<n ; i++){
        free(grid[i]);
    }
    free(grid);
}

int readGrid(FILE *fp, int **grid, int n){
    for(int r=0 ; r<n ; r++){
        for(int c=0 ; c<n ; c++){
            if(fscanf(fp, "%d", &grid[r][c]) != 1) return 0;
            if (grid[r][c] != 0 && grid[r][c] != 1) return 0;
        }
    }
    return 1;
}

int countNeighbors(int **grid, int n, int r, int c){
    int count = 0;

    for(int dr = -1 ; dr<=1 ; dr++){
        for(int dc = -1 ; dc<=1 ; dc++){
            if(dr == 0 && dc == 0) continue;
            int nr = r + dr;
            int nc = c + dc;
            if(nr>=0 && nr<n && nc>=0 && nc<n) count += grid[nr][nc];
        }
    }
    return count;
}

void computeNextGeneration(int **curr, int **next, int n){
    for(int r=0 ; r<n ; r++){
        for(int c=0 ; c<n ; c++){
            int neighbors = countNeighbors(curr, n, r, c);
            if(curr[r][c] == 1){
                if(neighbors < 2) next[r][c] = 0;
                else if (neighbors > 3) next[r][c] = 0;
                else next[r][c] = 1;
            }
            else{
                if(neighbors == 3) next[r][c] = 1;
                else next[r][c] = 0;
            }
        }
    }
}

void printGrid(int **grid, int n){
    for(int r=0 ; r<n ; r++){
        for(int c=0 ; c<n ; c++){
            printf("%d", grid[r][c]);
            if(c < (n - 1)) printf(" ");
        }
        printf("\n");
    }
}
 
int main(int argc, char *argv[]){
    if(argc != 2){
        fprintf(stderr, "Error: no input file given.\n");
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if(fp == NULL){
        fprintf(stderr, "Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    int n, gens;
    if(fscanf(fp, "%d", &n) != 1 || n <= 0){
        fprintf(stderr, "Error: invalid grid size.\n");
        fclose(fp);
        return 1;
    }

    if(fscanf(fp, "%d", &gens) != 1 || gens < 0){
        fprintf(stderr, "Error: invalid number of generations.\n");
        fclose(fp);
        return 1;
    }

    int **curr_grid = allocateGrid(n);
    int **next_grid = allocateGrid(n);
    if(curr_grid == NULL || next_grid == NULL){
        fprintf(stderr, "Error: memory allocation failed.\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }

    if (!readGrid(fp, curr_grid, n)) {
        fprintf(stderr, "Error: grid data is missing or invalid.\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }
    fclose(fp);
 
    printf("Initial grid (Generation 0):\n");
    printGrid(curr_grid, n);
    printf("\n");

    for(int g=1 ; g<=gens ; g++){
        computeNextGeneration(curr_grid, next_grid, n);

        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printf("Generation %d:\n", g);
        printGrid(curr_grid, n);
        printf("\n");
    }
 
    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);
 
    return 0;
}
