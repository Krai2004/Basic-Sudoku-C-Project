#include <stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 9

void print_grid(int grid[N][N])
{
    printf("------------------------\n");
    for (int row =0; row <N; row++)
    {
        printf("|");
        for (int col=0; col <N ; col++)
        {
            printf("%d",grid[row][col]);
            if((col+1)%3==0)
            {
                printf("|");

            }
        }
        printf("\n");
        if((row+1)%3==0)
        {
        printf("------------------------\n");   
        } 
    }
}

int is_safe(int grid[N][N], int row, int col, int num) {
    
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return 0; 
        }
    }

    
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) {
            return 0;
        }
    }

    
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return 0; 
            }
        }
    }

    return 1; 
}


void shuffle(int *array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}


int fill_grid(int grid[N][N]) {
    int row, col;
    int found_empty_cell = 0;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                found_empty_cell = 1;
                break;
            }
        }
        if (found_empty_cell) break;
    }

    if (!found_empty_cell) return 1; 

    int numbers[N] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    shuffle(numbers, N);

    for (int i = 0; i < N; i++) {
        int num = numbers[i];
        if (is_safe(grid, row, col, num)) {
            grid[row][col] = num;
            if (fill_grid(grid)) return 1;
            grid[row][col] = 0;
        }
    }

    return 0;
}


void remove_digits(int grid[N][N], int count) {
    while (count > 0) {
        int row = rand() % N;
        int col = rand() % N;

        if (grid[row][col] != 0) {
            grid[row][col] = 0;
            count--;
        }
    }
}


int solve_sudoku(int grid[N][N]) {
    int row, col;
    int found_empty_cell = 0;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                found_empty_cell = 1;
                break;
            }
        }
        if (found_empty_cell) break;
    }

    if (!found_empty_cell) return 1; 

    for (int num = 1; num <= 9; num++) {
        if (is_safe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solve_sudoku(grid)) return 1;
            grid[row][col] = 0;
        }
    }

    return 0;
}



int main() {
    
    srand(time(NULL));

    int grid[N][N] = {0}; 

    
    fill_grid(grid);

    
    remove_digits(grid, 50);

    printf("Generated Unsolved Puzzle (press Enter to solve):\n");
    print_grid(grid);
    getchar(); 

    
    if (solve_sudoku(grid)) {
        printf("\nSolution Found:\n");
        print_grid(grid);
    } else {
        printf("\nNo solution exists for this puzzle.\n");
    }

    return 0;
}