#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mat_init.h"


void matmul(const Matrix *input, const Matrix *bias, Matrix *output) {
    for (int i = 0; i < input->rows; i++) {
        for (int j = 0; j < bias->cols; j++) {
            output->data[i * output->cols + j] = 0.0f;
            for (int k = 0; k < input->cols; k++) {
                output->data[i * output->cols + j] += input->data[i * input->cols + k] * bias->data[k * bias->cols + j];
            }
        }
    }
}

void matadd(Matrix *a, const Matrix *b) {
    for (int i = 0; i < a->rows * a->cols; i++) {
        a->data[i] += b->data[i];
    }
}

void matcopy(Matrix* a, Matrix* b){
    for(int i = 0; i < a->rows * a->cols; i++){
        b->data[i] = a->data[i];
    }
}

void relu(Matrix* m) {
    for (int i = 0; i < m->rows * m->cols; i++) {
        if (m->data[i] < 0.0f) {
            m->data[i] = 0.0f;
        }
    }
}

void sigmoid(Matrix* m){
    for(int i = 0; i < m->rows * m->cols; i++){
        m->data[i] = 1.0f / (1.0f + expf(-m->data[i]));
    }
}

int main() {
    int input = 784, hidden = 128, output = 10;

    Matrix *x  = create_matrix(input, 1);

    Matrix *w1 = create_matrix(hidden, input);
    Matrix *b1 = create_matrix(hidden, 1);
    Matrix *z1 = create_matrix(hidden, 1);
    Matrix* a1 = create_matrix(hidden, 1);

    Matrix* w2 = create_matrix(output, hidden);
    Matrix* b2 = create_matrix(output, 1);
    Matrix* z2 = create_matrix(output, 1);
    Matrix* a2 = create_matrix(output, 1);

    init_weights(w1, input, hidden);
    init_mat_zero(b1);

    init_weights(w2, hidden, output);
    init_mat_zero(b2);

    matmul(w1, x, z1);
    matadd(z1, b1);

    matcopy(z1, a1);
    relu(z1);

    matmul(w2, a1, z2);
    matadd(z2, b2);

    matcopy(z2, a2);
    sigmoid(a2);

    printf("Output: %f\n", z1->data);

    free(x);

    free(w1);
    free(b1);
    free(z1);
    free(a1);

    free(w2);
    free(b2);
    free(z2);
    free(a2);

    return 0;
}


