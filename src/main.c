#include "gauss.h"
#include "backsubst.h"
#include "mat_io.h"
#include <stdlib.h>
#include <stdio.h>

// program obliczajacy rownanie Ax = b
// gdzie:	A - macierz
// 		x - macierz szukanych zmiennych
// 		b - macierz

int main(int argc, char ** argv) {
	int result;
	int status = 0;
    int *col_perm = NULL;
	Matrix * A = NULL;
	Matrix * b = NULL;
	Matrix * x = NULL;

	if (argc != 3){
		fprintf(stderr, "Uzycie: %s <plik_A> <plik_b>\n", argv[0]);
		return -1;
	}
	A = readFromFile(argv[1]);
	if (A == NULL) return -1;

	b = readFromFile(argv[2]);
	if (b == NULL) {
		status = -2;
		goto cleanup;
	}

	printToScreen(A);
	printToScreen(b);

    col_perm = malloc((int)A->row_num * sizeof(int));
    if (col_perm == NULL) {
        fprintf(stderr, "Blad! Nie udalo sie zaalokowac tablicy permutacji.\n");
        status = -6;
        goto cleanup;
    }

	result = eliminate(A,b, col_perm);
	if (result != 0) {
		fprintf(stderr, "Blad! Macierz osobliwa - dzielenie przez zero lub zly rozmiar macierzy.\n");
		status = -3;
		goto cleanup;
	}

	x = createMatrix(b->row_num, 1);
	if (x == NULL) {
		fprintf(stderr,"Bład! Nie mogłem utworzyc wektora wynikowego x.\n");
		status = -4;
		goto cleanup;
	}

	result = backsubst(x, A, b, col_perm);
	if (result == 1) {
		fprintf(stderr, "Blad! Dzielenie przez zero w podstawieniu wsteczym.\n");
		status = -5;
		goto cleanup;
	}
	if (result == 2) {
		fprintf(stderr, "Blad! Nieprawidlowe rozmiary macierzy\n");
		status = -5;
		goto cleanup;
	}
	printToScreen(x);

cleanup:
	freeMatrix(x);
	freeMatrix(b);
	freeMatrix(A);
    free(col_perm);
	return status;
}
