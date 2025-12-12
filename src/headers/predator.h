#pragma once

#include "vector2.h"

// Forward declaration
typedef struct boid boid_t;

typedef struct predator
{
    vector2_t position;
    vector2_t velocity;
    float prey_perception_radius;
    float max_speed;
    float acceleration;
    float reactivity;
}predator_t;

/* Updates the state of an array of predators based on neigboring preys and elapsed time */
void update_predator(predator_t *predators, boid_t *preys, int predator_count, int prey_count, float delta_time);

/* Applies predator rules (chasing preys) to a single predator */
void apply_predator_rules(predator_t *current_predator, boid_t *preys, int prey_count);

/* Keeps the predator within the defined bounds by wrapping around */
void contain_predator_within_bounds(predator_t *predator, float width, float height);