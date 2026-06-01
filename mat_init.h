#ifndef MAT_INIT_H
#define MAT_INIT_H

typedef struct {
    int rows;
    int cols;
    float* data;
} Matrix;

Matrix* create_matrix(int rows, int cols);
void init_mat_zero(Matrix* m);
void init_weights(Matrix* m, int in, int out);

#endif
