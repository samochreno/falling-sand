#ifndef VECTOR_2_FLOAT
#define VECTOR_2_FLOAT

typedef struct vector_2_float_t {
    float x;
    float y;
} vector_2_float_t;

vector_2_float_t vector_2_difference(vector_2_float_t t_a, vector_2_float_t t_b);

float vector_2_float_distance(vector_2_float_t t_a, vector_2_float_t t_b);

#endif
