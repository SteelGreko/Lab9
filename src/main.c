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
	Matrix * A = readFromFile(argv[1]);
	Matrix * b = readFromFile(argv[2]);
	Matrix * x;

	if (A == NULL) return -1;
	if (b == NULL) return -2;
	printToScreen(A);
	printToScreen(b);

	result = eliminate(A,b);
	x = createMatrix(b->row_num, 1);

	if (x == NULL) {
		fprintf(stderr,"Błąd! Nie mogłem utworzyć wektora wynikowego x.\n");
		freeMatrix(A);
		freeMatrix(B);
		return -3;
	}

	result = backsubst(x,A,b);

	printToScreen(x);
	freeMatrix(x);
	freeMatrix(A);
	freeMatrix(b);

	return 0;
}
