#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mat_init.h"

void matmul(Matrix* input, Matrix* output, Matrix* bias){
    for(int i = 0; i < input->rows; i++){
        for (int j = 0; j < bias->cols; j++){
            for(int k = 0; k < output->cols; k++){
                output->data[i * output->cols + j] += input->data[i * input->cols + k] * bias->data[k * bias->cols + j]; 
            }
        }
    }
}

void ReLU(Matrix* x){
    for(int i = 0; i < x->rows * x->cols; i++){
        if (x->data[i] < 0.0f){
            x->data[i] = 0.0f;
        }
    }
}


int main(int argc, char* argv){
    int in_size = 764;
    int hid_size = 128;
    int out_size = 10;

    Matrix* w1 = create_matrix(hid_size, in_size);
    Matrix* b1 = create_matrix(hid_size, 1);

    Matrix* w2 = create_matrix(out_size, hid_size);
    Matrix* b2 = create_matrix(out_size, 1);

    init_weights(w1, in_size, hid_size);
    init_mat_zero(b1);

    init_weights(w2, out_size, hid_size);
    init_mat_zero(b2);

    

    free(w1);
    free(b1);
    free(w2);
    free(b2);
    printf("Hello World!\n");
    return 0;
}
