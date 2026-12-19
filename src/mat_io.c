#include "mat_io.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Zwraca <> NULL - udalo sie wczytac
 * Zwraca == NULL - podczas wczytywania wystapil blad
 */
Matrix * readFromFile(char * fname) {
	int row_num, column_num;
	int row_counter, column_counter;
	FILE * fin =  fopen(fname,"r");
	Matrix * mat = NULL;

	if (fin == NULL) {
		fprintf(stderr,"Nie mogę otworzyć pliku o nazwie: %s\n", fname);
		return NULL;
	}

	fscanf(fin, "%d %d", &row_num, &column_num);
	mat = createMatrix(row_num, column_num);

	if (mat == NULL) {
		fprintf(stderr,"Wystąpił problem podczas tworzenia macierzy o rozmiarach %d x %d dla danych z pliku: %s\n", row_num, column_num, fname);
		fclose(fin);
		return NULL;
	}

	for (row_counter = 0; row_counter < row_num; row_counter++) 
		for (column_counter = 0; column_counter < column_num; column_counter++)
			fscanf(fin, "%lf", &(mat->data[row_counter][column_counter]));

	fclose(fin);
	return mat;
}

void printToScreen(Matrix *mat) {
	int row_counter, column_counter;
	printf("[ \n");
	for (row_counter= 0; row_counter < mat->row_num; row_counter++) {
		printf("  ");
		for (column_counter = 0; column_counter< mat->column_num; column_counter++) {
			printf("%f ", mat->data[row_counter][column_counter]);
		}
		printf("; \n");
	}
	printf("]\n");
}

Matrix * createMatrix(int row_num, int column_num) {
		int row_counter;
		Matrix * mat = (Matrix*) malloc(sizeof(Matrix));
		if (mat != NULL) {
			mat->row_num = row_num;
			mat->column_num = column_num;
			mat->data = (double**) malloc(sizeof(double*) * row_num);
			for (row_counter=0; row_counter< row_num; row_counter++) {
					mat->data[row_counter] = (double*) malloc(sizeof(double) * column_num);
			}
		}

		return mat;
}

void freeMatrix(Matrix * mat) {
  int row_counter;
	if (mat == NULL) return;
	for (row_counter=0;row_counter< mat->row_num; row_counter++)
		free(mat->data[row_counter]);
	free(mat->data);
	free(mat);
}

