#include <math.h>

#include "headers/vector2.h"

void scale_vector2(vector2_t *v, float scalar) {
    v->x *= scalar;
    v->y *= scalar;
}

void scale_array_vector2(vector2_t *vectors, int count, float scalar) {
    for (int i = 0; i < count; i++) {
        scale_vector2(&vectors[i], scalar);
    }
}

void normalize_vector2(vector2_t *v) {
    float magnitude = sqrtf(v->x * v->x + v->y * v->y);
    if (magnitude > 0.0f) {
        v->x /= magnitude;
        v->y /= magnitude;
    }
}

void normalize_array_vector2(vector2_t *vectors, int count) {
    for (int i = 0; i < count; i++) {
        normalize_vector2(&vectors[i]);
    }
}
