#include <stdio.h>

#define MAX 10

void inputMatrix(int mat[MAX][MAX], int rows, int cols, const char *name) {
    printf("Enter elements of matrix %s (%d x %d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            scanf("%d", &mat[i][j]);
        }
    }
}

void printMatrix(int mat[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d\t", mat[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int a[MAX][MAX], int b[MAX][MAX], int result[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result[i][j] = a[i][j] + b[i][j];
}

void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX], int result[MAX][MAX],
                       int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transposeMatrix(int mat[MAX][MAX], int result[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result[j][i] = mat[i][j];
}

int main() {
    int choice, r1, c1, r2, c2;
    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];

    printf("===== Matrix Operations =====\n");
    printf("1. Matrix Addition\n2. Matrix Multiplication\n3. Transpose\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter rows and columns (both matrices must match): ");
            scanf("%d %d", &r1, &c1);
            inputMatrix(a, r1, c1, "A");
            inputMatrix(b, r1, c1, "B");
            addMatrices(a, b, result, r1, c1);
            printf("Result of Addition:\n");
            printMatrix(result, r1, c1);
            break;

        case 2:
            printf("Enter rows and columns of Matrix A: ");
            scanf("%d %d", &r1, &c1);
            printf("Enter rows and columns of Matrix B: ");
            scanf("%d %d", &r2, &c2);

            if (c1 != r2) {
                printf("Error: Columns of A must equal rows of B for multiplication.\n");
                break;
            }

            inputMatrix(a, r1, c1, "A");
            inputMatrix(b, r2, c2, "B");
            multiplyMatrices(a, b, result, r1, c1, c2);
            printf("Result of Multiplication:\n");
            printMatrix(result, r1, c2);
            break;

        case 3:
            printf("Enter rows and columns of Matrix: ");
            scanf("%d %d", &r1, &c1);
            inputMatrix(a, r1, c1, "A");
            transposeMatrix(a, result, r1, c1);
            printf("Transposed Matrix:\n");
            printMatrix(result, c1, r1);
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}