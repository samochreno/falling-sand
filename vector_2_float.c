#include "vector_2_float.h"

#include <math.h>

vector_2_float_t vector_2_difference(vector_2_float_t t_a, vector_2_float_t t_b) {
    return (vector_2_float_t){ 
        t_a.x - t_b.x,
        t_a.y - t_b.y, 
    };
}

float vector_2_float_distance(vector_2_float_t t_a, vector_2_float_t t_b) {
    const vector_2_float_t difference = vector_2_difference(t_a, t_b);
    return sqrt(pow(difference.x, 2) + pow(difference.y, 2));
}
