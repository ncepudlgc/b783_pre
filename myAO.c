// The purpose of this file is to implement primary functions which are directly related to arithmetic operations library
// CODE: Include necessary libraries
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "myAO.h"
#include "utility.h"

double** allocateMatrix(int rows, int cols) {
    // CODE: allocate the memory of a matrix with rows*cols size
    // Make sure you program handle potential errors
    // For example, if the memory allocation fails in the middle of way, you must deallocate what was allocated so far before exit(1)
    double **matrix = (double**)malloc(rows*sizeof(double*));
    for (int i=0;i<rows;i++){
        matrix[i] = (double *)malloc(cols*sizeof(double));
        if (matrix[i]==NULL){
            printf("Memory allocation failed");
            freeMatrix(matrix,rows);
            break;
        }
    }
    return matrix; // matrix is a pointer to pointer (2D array). 
}

void freeMatrix(double **matrix, int rows) {
    // CODE: free the memory for a given matrix
    for (int i=0;i<rows;i++){
        free(matrix[i]);
    }
    free(matrix);
}


double** addMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (nA != nB || mA != mB) {
        printf("Error: Matrix addition requires same dimensions.\n");
        return NULL;
    }

    double **C = allocateMatrix(nA, mA);
    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[i][j] = A[i][j] + B[i][j];

    return C;
}

double** subtractMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (nA != nB || mA != mB) {
        printf("Error: Matrix subtraction requires same dimensions.\n");
        return NULL;
    }

    double **C = allocateMatrix(nA, mA);
    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mA; j++)
            C[i][j] = A[i][j] - B[i][j];

    return C;
}

// CODE: Implement multiplicationMatrices() function
double** multiplicationMatrices(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (mA != nB || nA != mB) {
        printf("Error: Matrix multiplication requires the number of collumns in A = number of rows in B.\n");
        return NULL;
    }
    double temp;
    double **C = allocateMatrix(nA, mB);
    for (int i = 0; i < nA; i++)
        for (int j = 0; j < mB; j++){
            temp = 0;
            for (int k =0;k<nB;k++){
                temp = temp+ A[j][k]*B[k][i];
            }
            C[i][j] = temp;
        }

    return transposeMatrices(C,nA,mB);
}

// CODE: Implement transposeMatrices() function
double** transposeMatrices(double **A, int nA, int mA) {
    double **C = allocateMatrix(mA, nA);
    for (int i = 0; i < mA; i++)
        for (int j = 0; j < nA; j++)
            C[i][j] = A[j][i];
    return C;
}

// CODE: Implement SolveAxB() function
double** SolveAxB(double **A, double **B, int nA, int mA, int nB, int mB) {
    if (nA != mA || mB != 1 || nB != nA) {
        printf("Error: Invalid Inputs, Linear System of equations must have the following: \n- equal number of unknowns and equations\n- mB must be 1\n- nB must equal nA.\n");
        return NULL;
    }
    double **C = allocateMatrix(nA, 1);
    double **l = allocateMatrix(nA, nA);

    //Gaussian Elimination
    for (int k = 0; k < nA-1; k++){
        if (A[k][k] == 0){
            printf("Can't solve this linear equations by Gaussian-elimination.\n");
            break;
        }
        for (int i = k+1; i < nA; i++){
            l[i][k] = A[i][k] / A[k][k];
        }
        for (int i = k+1; i < nA; i++){
            for (int j = k+1; j < nA; j++){
                A[i][j] = A[i][j] - l[i][k] * A[k][j];
            }
            B[i][0] = B[i][0] - l[i][k] * B[k][0];
            A[i][k] = 0;
        }
    }

    C[nA-1][0] = B[nA-1][0] / A[nA-1][nA-1];
    for (int i = nA-2; i >= 0; i--){
        double result = 0.0;
        for (int j = i+1; j < nA; j++){
            result = result + A[i][j] * C[j][0];
        }
        C[i][0] = (B[i][0] - result) / A[i][i];
    }

    return C;
}