#ifndef _GAUSS_H
#define _GAUSS_H

#include "mat_io.h"

/**
 * Zwraca 0 - elimnacja zakonczona sukcesem
 * Zwraca 1 - macierz osobliwa - dzielenie przez 0
 */
void restore(Matrix *y, Matrix *x);

int eliminate(Matrix *mat, Matrix *b);

#endif
