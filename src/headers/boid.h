#pragma once

#include "vector2.h"

// Forward declaration
typedef struct predator predator_t;

typedef struct boid
{
    vector2_t position;
    vector2_t velocity;
    float max_speed;
    float acceleration;
    float ally_perception_radius;
    float predator_perception_radius;
    float distance_threshold;
    float ally_reactivity;
    float predator_reactivity;
}boid_t;

/* Updates the state of a single boid based on its neighbors and elapsed time */
void update_boids(boid_t *boids, predator_t *predators, int boid_count, int predator_count, float delta_time);

/* Applies boid rules (separation, alignment, cohesion) to a single boid */
void apply_boid_rules(boid_t *current_boid, boid_t *boids, int boid_count, int i);

/* Makes the boid avoid nearby predators */
void avoid_predators(boid_t *current_boid, predator_t *predators, int predator_count);

/* Keeps the boid within the defined bounds by wrapping around */
void contain_boid_within_bounds(boid_t *boid, float width, float height);