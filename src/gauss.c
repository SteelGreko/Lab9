#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - eliminacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */

int eliminate(Matrix *mat, Matrix *b, int *col_perm){
    int n = mat->row_num;
    int i, col, row;
    int max_row, max_col;
    double max_value, wsp, tmp1;
    double *tmp2;
    int tmp_perm;

    for (i = 0; i < n; i++) {
        col_perm[i] = i;
    }

    if (mat->row_num != mat->column_num || b->row_num != mat->row_num) {
        return 1;
    }

    for (i = 0; i < n - 1; i++) {
        max_row = i;
        max_col = i;
        max_value = fabs(mat->data[i][i]);
        for (row = i; row < n; row++) {
            for (col = i; col < n; col++) {
                if (fabs(mat->data[row][col]) > max_value) {
                    max_value = fabs(mat->data[row][col]);
                    max_row = row;
                    max_col = col;
                }
            }
        }

        if (max_value == 0) {
            return 1;
        }

        if (max_row != i) {
            tmp2 = mat->data[max_row];
            mat->data[max_row] = mat->data[i];
            mat->data[i] = tmp2;

            tmp2 = b->data[max_row];
            b->data[max_row] = b->data[i];
            b->data[i] = tmp2;
        }
        if (max_col != i) {
            for (row = 0; row < n; row++) {
                tmp1 = mat->data[row][i];
                mat->data[row][i] = mat->data[row][max_col];
                mat->data[row][max_col] = tmp1;
            }
            tmp_perm = col_perm[i];
            col_perm[i] = col_perm[max_col];
            col_perm[max_col] = tmp_perm;
        }

        for (row = i + 1; row < n; row++) {
            wsp = mat->data[row][i] / mat->data[i][i];

            for (col = i; col < n; col++) {
                mat->data[row][col] -= wsp * mat->data[i][col];
            }
            for (col = 0; col < b->column_num; col++) {
                b->data[row][col] -= wsp * b->data[i][col];
            }
        }
    }

    if (fabs(mat->data[n - 1][n - 1]) == 0) {
        return 1;
    }

    return 0;
}
