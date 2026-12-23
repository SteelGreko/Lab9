#include "gauss.h"
#include <math.h>
#include <stdlib.h>

int *kol = NULL;

void restore(Matrix *y, Matrix *x){
    int i;
    for (i = 0; i < y->row_num; i++) {
        x->data[kol[i]][0] = y->data[i][0];
    }
    free(kol);
    kol = NULL;
}

int eliminate(Matrix *mat, Matrix *b){
    int n = mat->row_num;
    int i, j, k, max, maxk, p;
    double wmax, t, wsp;

    if (mat->row_num != mat->column_num || b->row_num != n) {
        return 1;
    }

    kol = malloc(n * sizeof(int));
    if (kol == NULL) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        kol[i] = i;
    }

    for (k = 0; k < n - 1; k++) {
        max = k;
        maxk = k;
        wmax = fabs(mat->data[k][k]);
        for (i = k; i < n; i++) {
            for (j = k; j < n; j++) {
                if (fabs(mat->data[i][j]) > wmax) {
                    wmax = fabs(mat->data[i][j]);
                    max = i;
                    maxk = j;
                }
            }
        }

        if (wmax == 0) {
            free(kol);
	    kol = NULL;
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

        if (maxk != k) {
            for (i = 0; i < n; i++) {
                t = mat->data[i][k];
                mat->data[i][k] = mat->data[i][maxk];
                mat->data[i][maxk] = t;
            }
            p = kol[k];
            kol[k] = kol[maxk];
            kol[maxk] = p;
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
        free(kol);
	kol = NULL;
        return 1;
    }

    return 0;
}
