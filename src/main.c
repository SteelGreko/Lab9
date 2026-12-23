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
	Matrix * A = NULL;
	Matrix * b = NULL;
	Matrix * x = NULL;
	Matrix * y = NULL;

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

	result = eliminate(A,b);
	if (result != 0) {
		fprintf(stderr, "Blad! Macierz osobliwa - dzielenie przez zero lub zly rozmiar macierzy.\n");
		status = -3;
		goto cleanup;
	}

	x = createMatrix(b->row_num, 1);
	y = createMatrix(b->row_num, 1);
	if (x == NULL || y == NULL) {
		fprintf(stderr,"Błąd! Nie mogłem utworzyć wektora wynikowego x.\n");
		status = -4;
		goto cleanup;
	}

	result = backsubst(y,A,b);
	if (result == 1) {
		fprintf(stderr, "Blad! Dzielenie przez zero w podstawieniu wsteczym.\n");
		status = -5;
		goto cleanup;
	}
	if (result == 2) {
		fprintf(stderr, "Blad! Dzielenie przez zero w podstawieniu wsteczym.\n");
		status = -5;
		goto cleanup;
	}
	restore(y, x);
	printToScreen(x);

cleanup:
	freeMatrix(y);
	freeMatrix(x);
	freeMatrix(b);
	freeMatrix(A);
	return status;
}
