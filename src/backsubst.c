#include "backsubst.h"
#include <stddef.h>

/**
 * Zwraca 0 - wsteczne podstawienie zakonczone sukcesem
 * Zwraca 1 - błąd dzielenia przez 0 (element na diagonali = 0)
 * Zwraca 2 - błąd nieprawidłowych rozmiarów macierzy
 */
int backsubst(Matrix *x, Matrix *mat, Matrix *b) {
	int i, j, k;
	int n;
	double suma;

	if (x == NULL || mat == NULL || b == NULL)
		return 2;

	n = mat->r;
	if (mat->c != n || b->r != n || x->r != n || x->c != b->c)
		return 2;

	for (k = 0; k < b->c; k++) {
		for (i = n - 1; i >= 0; i--) {
			if (mat->data[i][i] == 0.0)
				return 1;

			suma = b->data[i][k];
			for (j = i + 1; j < n; j++)
				suma -= mat->data[i][j] * x->data[j][k];

			x->data[i][k] = suma / mat->data[i][i];
		}
	}

	return 0;
}
