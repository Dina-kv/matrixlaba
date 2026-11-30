#include <stdlib.h>
#include <stdio.h>
#include <math.h>

int is_natural_string(const char *str) {
    if (str[0] == '\0' || str[0] == '0' || str[0] == '-') return 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') return 0;
    }
    return 1;
}

int main() {
    char *N_str = NULL;
    char *M_str = NULL;
    int M = 0, N = 0;

    while (1) {
        printf("Введите N: ");
        if (scanf("%ms", &N_str) != 1) { continue; }
        if (is_natural_string(N_str)) { N = atoi(N_str); free(N_str); break; } 
        else { printf("Число должно быть натуральным!\n"); free(N_str); }
    }

    while (1) {
        printf("Введите M: ");
        if (scanf("%ms", &M_str) != 1) { continue; }
        if (is_natural_string(M_str)) { M = atoi(M_str); free(M_str); break; } 
        else { printf("Число должно быть натуральным!\n"); free(M_str); }
    }
    double matrix[N][M];
    int i, j;
    double S = 0.0;
    double maxChislo = 0.0;
    int maxRow = 0;
    int maxCol = 0;

    printf("\nВведите элементы матрицы:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("matrix[%d][%d] = ", i, j);
            while (scanf("%lf", &matrix[i][j]) != 1) {
                printf("Ошибка! Введите число: ");
                while (getchar() != '\n'); 
            }
        }
    }
    printf("\nДоооо:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%8.2f", matrix[i][j]);
        }
        printf("\n");
    }

    for (i = 0; i < N; i++) {
        for (j = 0; j < M - 1; j++) {
            double chislitel = matrix[i][j];
            double znamenatel = matrix[i][j + 1];
            if (znamenatel == 0) {
                printf("Не делится на нуль!\n");
                return 1;
            }
            double exponent = chislitel * (chislitel / znamenatel);
            S += exp(exponent);
        }
    }
    printf("\nПолученное S: %.4f\n", S);

    maxChislo = matrix[0][0];
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (matrix[i][j] > maxChislo) {
                maxChislo = matrix[i][j];
                maxRow = i;
                maxCol = j;
            }
        }
    }
    printf("Максимальное: %.2f\n", maxChislo);

    matrix[maxRow][maxCol] = S;

    printf("\nПослееее:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%8.2f", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}
