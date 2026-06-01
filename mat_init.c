#include <stdlib.h>
#include <math.h>
#include "mat_init.h"

Matrix* create_matrix(int rows, int cols){
    Matrix *m = malloc(sizeof(Matrix));

    m->rows = rows;
    m->cols = cols;
    m->data = malloc(rows * cols * sizeof(float));

    return m;
}

void init_mat_zero(Matrix* m){
    for(int i = 0; i < m->rows * m->cols; i++){
        m->data[i] = 0.0f;
    }
}

void init_weights(Matrix* m, int in, int out){
    float xav = sqrt(6.0 / (in + out));

    for (int i = 0; i < m->rows * m->cols; i++){
        // ratio will be random lul
        float ratio = ((float)rand() / (float)RAND_MAX) * 2.0f - 2.0f;

        m->data[i] = ratio * xav;
    }
}
