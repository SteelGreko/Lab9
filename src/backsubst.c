#include "backsubst.h"
#include <stdlib.h>
/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */

static double wartosc_niewiadomych( int row_counter, Matrix *x, Matrix *mat ) {
	double wartosc_niewiadomych = 0.0;
	int column_counter = row_counter;
	while( ++column_counter < mat->column_num ) {
		wartosc_niewiadomych += mat->data[row_counter][column_counter] * x->data[column_counter][0];
	}
	return wartosc_niewiadomych;
}

static void oblicz_x( int row_counter, Matrix *x, Matrix *mat, Matrix *b) {
	x->data[row_counter][0] = (b->data[row_counter][0] - wartosc_niewiadomych( row_counter, x, mat )) / mat->data[row_counter][row_counter];
}

int  backsubst(Matrix *x, Matrix *mat, Matrix *b, const int *col_perm) {
	int row_counter = mat->row_num - 1;

	if( x->row_num != mat->row_num || mat->row_num != b->row_num ) {
		return 2;
	}
	if( mat->row_num != mat->column_num ) {
		return 2;
	}
	if( (x->column_num != 1) || (b->column_num != 1) ) {
		return 2;
	}

	while( row_counter >= 0 ) {
		if (mat->data[row_counter][row_counter] == 0) {
			return 1;
		}
		oblicz_x(row_counter, x, mat, b);
		row_counter--;
	}

    if (col_perm != NULL) {
        int i;
        double temp[mat->row_num];
        for (i = 0; i < mat->row_num; i++) {
            temp[col_perm[i]] = x->data[i][0];
        }
        for (i = 0; i < mat->row_num; i++) {
            x->data[i][0] = temp[i];
        }
    }
	return 0;
}
