/****************************************************************************************
Computational Assignment - Structured Programming / Programming II - 2025/1
<Lucas Rebouças Almeida>
****************************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "Util.h"

typedef struct {

    char file_in[50], file_out[50], **matrix;
    int rows, cols, generations;

} Board;

//          FUNCTION PROTOTYPES:

FILE* open_file(Board *board);
void fill_board(Board *board, FILE *file);
void single_generation(char **matrix, int rows, int cols);
void run_generations_file(Board *board);
void run_generations_terminal(Board *board);



int main() {
    Board board = {0};
    FILE *file = NULL;
    int option;

    do {
        printf("1 - Open input file\n");
        printf("2 - Fill input board\n");
        printf("3 - Run generations in terminal\n");
        printf("4 - Run generations to file\n");
        printf("Choose your option (-1 to exit): ");

        scanf("%d", &option);

        // clear input buffer
        //while (getchar() != '\n'); // OLD LINE
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        switch (option) {

            case 1:
                // Free the previous matrix if it exists
                if (board.matrix != NULL) {
                    for (int i = 0; i < board.rows; i++) {
                        free(board.matrix[i]);
                    }
                    free(board.matrix);
                    board.matrix = NULL;
                }

                // Close the previous file if it is open
                if (file != NULL) {
                    fclose(file);
                }

                file = open_file(&board);

                // Check if the file was opened
                if (file == NULL) {
                    error_msg("Failed to open file! Returning to main menu!\n");
                    break;
                }
                // clear the output filename string
                memset(board.file_out, 0, sizeof(board.file_out));

                // Copy input filename to output filename without ".txt" (sizeof(board.file_in) - 4)
                strncpy(board.file_out, board.file_in, sizeof(board.file_in) - 4);
                // Add \0
                board.file_out[strlen(board.file_in) - 4] = '\0';
                // Concatenate "_out.txt" to the output filename string (adds \0 at the end)
                strncat(board.file_out, "_out.txt", sizeof(board.file_out) - strlen(board.file_out) - 1);
                break;

            case 2:
                // Check if the file was opened
                if (file == NULL) {
                    success_msg("File not opened! Use option 1 first\n");
                    break;
                }
                // Fill the board according to the file given in option 1 (if provided)
                fill_board(&board, file);
                break;


            case 3:
                // Run Game of Life generations and print to terminal
                run_generations_terminal(&board);
                break;
            case 4:
                // Run Game of Life generations and write to output file
                run_generations_file(&board);
                break;

            case -1:
                // Close the file
                if (file != NULL) fclose(file);
                // Free the matrix memory
                if (board.matrix != NULL) {
                    for (int i = 0; i < board.rows; i++)
                        free(board.matrix[i]);
                    free(board.matrix);
                }
                return 0;
        }
    } while (option != -1);
}



//                   *** FUNCTIONS ***



FILE* open_file(Board *board) {

    // Read input filename based on maximum string size
    printf("Input file name: ");
    fgets(board->file_in, sizeof(board->file_in), stdin);
    // Replace \n with \0
    board->file_in[strcspn(board->file_in, "\n")] = '\0';


    FILE *file = fopen(board->file_in, "r");
    return file;
};


// Fill the board struct with data from the input file
void fill_board(Board *board, FILE *file) {
    // fscanf returns the number of items read; verify it matches what is expected
    if (fscanf(file, "%d %d %d", &board->rows, &board->cols, &board->generations) != 3) {
        error_msg("Invalid file format!\n");
        return;
    }
    int c;
    while ((c = fgetc(file)) != '\n' && c != EOF);

    // Check if the number of rows and/or columns is valid
    if (board->rows <= 0 || board->cols <= 0) {
        error_msg("Invalid dimensions!");
        return;
    }

    // Clear the matrix if it is already filled
    if (board->matrix != NULL) {
        for (int i = 0; i < board->rows; i++) {
            free(board->matrix[i]);
        }
        free(board->matrix);
    }

    // Allocate the matrix:
    board->matrix = (char **)malloc(board->rows * sizeof(char*));


    for (int i = 0; i < board->rows; i++) {
        // Allocate each row of the matrix
        board->matrix[i] = (char *)malloc((board->cols + 1) * sizeof(char));
    }
    // Read each line of the file one at a time
    char line[board->cols + 2];

    for (int i = 0; i < board->rows && fgets(line, sizeof(line), file) != NULL; i++) {
        line[strcspn(line, "\n")] = '\0';
        strncpy(board->matrix[i], line, board->cols);
        // Add \0 at the end of the string
        board->matrix[i][board->cols] = '\0';

    }
};


// Perform a single generation of the Game of Life
void single_generation(char **matrix, int rows, int cols) {
    short int alive;
    char mod_matrix[rows][cols];

    // Copy original matrix to the working matrix first
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            mod_matrix[i][j] = matrix[i][j];
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            alive = 0;
            // Logic to check neighbors:
            for (int k = -1; k <= 1; k++) {
                for (int t = -1; t <= 1; t++) {
                    // Skip the cell itself
                    if (k == 0 && t == 0)
                        continue;
                    // Neighbor row and column position
                    int n_row = i + k;
                    int n_col = j + t;

                    if (n_row >= 0 && n_row < rows && n_col >= 0 && n_col < cols) {
                        if (matrix[n_row][n_col] == '0')
                            alive++;
                    }
                }
            }

            // Apply Game of Life rules
            if (matrix[i][j] == '.') {
                // 1. Any dead cell with exactly three live neighbors becomes a live cell (birth).
                if (alive == 3)
                    mod_matrix[i][j] = '0';

            } else {
                /*
                    2. Any live cell with fewer than two live neighbors dies by underpopulation.
                    3. Any live cell with more than three live neighbors dies by overpopulation.
                    4. Any live cell with two or three live neighbors lives on to the next generation.
                */
                if (alive < 2 || alive > 3)
                    mod_matrix[i][j] = '.';
            }
        }
    }

    // Copy modified matrix back to the original matrix
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            matrix[i][j] = mod_matrix[i][j];
    }
};

// Use single_generation to run n generations and write output to the output file
void run_generations_file(Board *board) {

    if (board->matrix == NULL) {
        error_msg("Matrix not filled");
        return;
    }

    FILE *output_file = fopen(board->file_out, "w");
    if (output_file == NULL) {
        error_msg("Error creating output file");
        return;
    }
    // Write each generation to the file
    for (int g = 0; g <= board->generations; g++) {
        fprintf(output_file, "Generation %d:\n", g);

        for (int i = 0; i < board->rows; i++) {

            for (int j = 0; j < board->cols; j++)
                fprintf(output_file, "%c ", board->matrix[i][j]);
            fprintf(output_file, "\n");
        }
        single_generation(board->matrix, board->rows, board->cols);
    }

    fclose(output_file);
};

// Use single_generation to run n generations and print to the terminal
void run_generations_terminal(Board *board) {

    if (board->matrix == NULL) {
        error_msg("Matrix not filled");
        return;
    }

    // Print each generation to the terminal
    for (int g = 0; g <= board->generations; g++) {
        if (g > 0) {
            printf("\x1b[%dA\r", board->rows + 1);
            usleep(700000);
        }
        printf("Generation %d:\n", g);

        for (int i = 0; i < board->rows; i++) {

            for (int j = 0; j < board->cols; j++)
                printf("%c ", board->matrix[i][j]);
            printf("\n");
        }
        single_generation(board->matrix, board->rows, board->cols);
    }

};
