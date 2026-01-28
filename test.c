#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "myAO.h"
#include "utility.h"

int main(int argc, char **argv) {
    // Check if we have enough arguments
    if (argc < 3) {
        printf("Usage: %s print_flag operation [nA mA nB mB]\n", argv[0]);
        printf("For transpose (T): %s print_flag T nA mA\n", argv[0]);
        return 1;
    }

    // Parse print_flag
    int print_flag = atoi(argv[1]);
    if (print_flag != 0 && print_flag != 1) {
        printf("Error: print_flag must be 0 or 1\n");
        return 1;
    }

    // Parse operation
    char operation = argv[2][0];
    
    // Initialize random seed
    srand(time(NULL));

    // Handle different operations
    if (operation == '+' || operation == '-') {
        // Addition or Subtraction: requires nA, mA, nB, mB
        if (argc < 6) {
            printf("Error: Addition/Subtraction requires 4 size arguments: nA mA nB mB\n");
            return 1;
        }
        
        int nA = atoi(argv[3]);
        int mA = atoi(argv[4]);
        int nB = atoi(argv[5]);
        int mB = atoi(argv[6]);

        if (nA <= 0 || mA <= 0 || nB <= 0 || mB <= 0) {
            printf("Error: Matrix dimensions must be positive integers\n");
            return 1;
        }

        // Allocate and fill matrices
        double **A = allocateMatrix(nA, mA);
        double **B = allocateMatrix(nB, mB);
        fillRandom(A, nA, mA);
        fillRandom(B, nB, mB);

        // Print matrices if requested
        if (print_flag == 1) {
            printf("Matrix A:\n");
            printMatrix(A, nA, mA);
            printf("Matrix B:\n");
            printMatrix(B, nB, mB);
        }

        // Perform operation
        double **result = NULL;
        if (operation == '+') {
            result = addMatrices(A, B, nA, mA, nB, mB);
        } else {
            result = subtractMatrices(A, B, nA, mA, nB, mB);
        }

        // Print result if requested and operation succeeded
        if (result != NULL) {
            if (print_flag == 1) {
                printf("Result:\n");
                printMatrix(result, nA, mA);
            }
            freeMatrix(result, nA);
        }

        // Free memory
        freeMatrix(A, nA);
        freeMatrix(B, nB);

    } else if (operation == '*') {
        // Multiplication: requires nA, mA, nB, mB
        if (argc < 6) {
            printf("Error: Multiplication requires 4 size arguments: nA mA nB mB\n");
            return 1;
        }
        
        int nA = atoi(argv[3]);
        int mA = atoi(argv[4]);
        int nB = atoi(argv[5]);
        int mB = atoi(argv[6]);

        if (nA <= 0 || mA <= 0 || nB <= 0 || mB <= 0) {
            printf("Error: Matrix dimensions must be positive integers\n");
            return 1;
        }

        // Allocate and fill matrices
        double **A = allocateMatrix(nA, mA);
        double **B = allocateMatrix(nB, mB);
        fillRandom(A, nA, mA);
        fillRandom(B, nB, mB);

        // Print matrices if requested
        if (print_flag == 1) {
            printf("Matrix A:\n");
            printMatrix(A, nA, mA);
            printf("Matrix B:\n");
            printMatrix(B, nB, mB);
        }

        // Perform multiplication
        double **result = multiplicationMatrices(A, B, nA, mA, nB, mB);

        // Print result if requested and operation succeeded
        if (result != NULL) {
            if (print_flag == 1) {
                printf("Result:\n");
                printMatrix(result, nA, mB);
            }
            freeMatrix(result, nA);
        }

        // Free memory
        freeMatrix(A, nA);
        freeMatrix(B, nB);

    } else if (operation == 'T' || operation == 't') {
        // Transpose: requires nA, mA only
        if (argc < 4) {
            printf("Error: Transpose requires 2 size arguments: nA mA\n");
            return 1;
        }
        
        int nA = atoi(argv[3]);
        int mA = atoi(argv[4]);

        if (nA <= 1 || mA <= 1) {
            printf("Error: For transpose, nA and mA must be greater than 1\n");
            return 1;
        }

        // Allocate and fill matrix
        double **A = allocateMatrix(nA, mA);
        fillRandom(A, nA, mA);

        // Print matrix if requested
        if (print_flag == 1) {
            printf("Matrix A:\n");
            printMatrix(A, nA, mA);
        }

        // Perform transpose
        double **result = transposeMatrices(A, nA, mA);

        // Print result if requested
        if (result != NULL) {
            if (print_flag == 1) {
                printf("Result (Transpose):\n");
                printMatrix(result, mA, nA);
            }
            freeMatrix(result, mA);
        }

        // Free memory
        freeMatrix(A, nA);

    } else if (operation == 's' || operation == 'S') {
        // Solve Ax=B: requires nA, mA, nB, mB (where nA=mA=nB, mB=1)
        if (argc < 6) {
            printf("Error: Solve requires 4 size arguments: nA mA nB mB\n");
            return 1;
        }
        
        int nA = atoi(argv[3]);
        int mA = atoi(argv[4]);
        int nB = atoi(argv[5]);
        int mB = atoi(argv[6]);

        if (nA <= 0 || mA <= 0 || nB <= 0 || mB != 1) {
            printf("Error: For solving Ax=B, nA=mA=nB and mB must be 1\n");
            return 1;
        }

        if (nA != mA || nA != nB) {
            printf("Error: For solving Ax=B, nA must equal mA and nB\n");
            return 1;
        }

        // Allocate and fill matrices
        double **A = allocateMatrix(nA, mA);
        double **B = allocateMatrix(nB, mB);
        fillRandom(A, nA, mA);
        fillRandom(B, nB, mB);

        // Print matrices if requested
        if (print_flag == 1) {
            printf("Matrix A:\n");
            printMatrix(A, nA, mA);
            printf("Matrix B:\n");
            printMatrix(B, nB, mB);
        }

        // Perform solve
        double **result = SolveAxB(A, B, nA, mA, nB, mB);

        // Print result if requested and operation succeeded
        if (result != NULL) {
            if (print_flag == 1) {
                printf("Result (Solution x):\n");
                printMatrix(result, nA, 1);
            }
            freeMatrix(result, nA);
        }

        // Free memory
        freeMatrix(A, nA);
        freeMatrix(B, nB);

    } else {
        printf("Error: Unknown operation '%c'\n", operation);
        printf("Valid operations: +, -, *, T, s\n");
        return 1;
    }

    return 0;
}
