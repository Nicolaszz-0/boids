#pragma once

typedef struct vector2
{
    float x;
    float y;
} vector2_t;

/* Add two vectors 2D together */
void add_vector2(vector2_t *v1, vector2_t *v2);

/* Subtract vector v2 from v1 */
void subtract_vector2(vector2_t *v1, vector2_t *v2);

/* Multiply vector v by a scalar */
void scale_vector2(vector2_t *v, float scalar);

/* Multiply array of vectors by a scalar */
void scale_array_vector2(vector2_t *vectors, int count, float scalar);

/* Normalizes vector v */
void normalize_vector2(vector2_t *v);

/* Normalizes an array of vectors */
void normalize_array_vector2(vector2_t *vectors, int count);