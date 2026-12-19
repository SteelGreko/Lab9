#include "gauss.h"
#include <math.h>

/**
 * Zwraca 0 - eliminacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */

int eliminate(Matrix *mat, Matrix *b){
    int n = mat->row_num;
    int i, j, k, max;
    double wmax, t, wsp;

    if (mat->row_num != mat->column_num || b->row_num != n) {
        return 1;
    }

    for (k = 0; k < n - 1; k++) {
        max = k;
      	wmax = fabs(mat->data[k][k]);
        for (i = k + 1; i < n; i++) {
            if (fabs(mat->data[i][k]) > wmax) {
                wmax = fabs(mat->data[i][k]);
                max = i;
            }
        }

        if (wmax == 0) {
            return 1;
        }

        if (max != k) {
            for (j = 0; j < n; j++) {
                t = mat->data[k][j];
                mat->data[k][j] = mat->data[max][j];
                mat->data[max][j] = t;
            }
            for (j = 0; j < b->column_num; j++) {
                t = b->data[k][j];
                b->data[k][j] = b->data[max][j];
                b->data[max][j] = t;
            }
        }

        for (i = k + 1; i < n; i++) {
            wsp = mat->data[i][k] / mat->data[k][k];

            for (j = k; j < n; j++) {
                mat->data[i][j] -= wsp * mat->data[k][j];
            }
            for (j = 0; j < b->column_num; j++) {
                b->data[i][j] -= wsp * b->data[k][j];
            }
        }
    }

    if (fabs(mat->data[n - 1][n - 1]) == 0) {
        return 1;
    }

    return 0;
}

