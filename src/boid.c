#include <math.h>

#include "headers/boid.h"
#include "headers/window.h"
#include "headers/predator.h"

void update_boids(boid_t *boids, predator_t *predators, int boid_count, int predator_count, float delta_time) {
    // Modify each boid's velocity based on boid rules
    for (int i = 0; i < boid_count; i++) {

        // Update boid's velocity
        apply_boid_rules(&boids[i], boids, boid_count, i);
        avoid_predators(&boids[i], predators, predator_count);
        
        // Apply acceleration to counteract velocity changes
        boids[i].velocity.x *= boids[i].acceleration;
        boids[i].velocity.y *= boids[i].acceleration;
        
        // Clamp velocity to max speed
        float speed_squared = boids[i].velocity.x * boids[i].velocity.x + boids[i].velocity.y * boids[i].velocity.y;
        if (speed_squared > boids[i].max_speed * boids[i].max_speed) {
            float speed = sqrtf(speed_squared);
            boids[i].velocity.x = (boids[i].velocity.x / speed) * boids[i].max_speed;
            boids[i].velocity.y = (boids[i].velocity.y / speed) * boids[i].max_speed;
        }

        // Move the boids according to their velocity
        boids[i].position.x += boids[i].velocity.x * delta_time;
        boids[i].position.y += boids[i].velocity.y * delta_time;

        // Keep boids within bounds
        contain_boid_within_bounds(&boids[i], WIDTH, HEIGHT);
    }
}

void apply_boid_rules(boid_t *current_boid, boid_t *boids, int boid_count, int i) {

    float ally_perception_radius_squared = current_boid->ally_perception_radius * current_boid->ally_perception_radius;
    float distance_threshold_squared = current_boid->distance_threshold * current_boid->distance_threshold;
    vector2_t avg_velocity = {0.0f, 0.0f};
    vector2_t avg_position = {0.0f, 0.0f};
    int neighbor_count = 0;

    for(int j = 0; j < boid_count; j++) {
        // Skip self
        if (i == j) continue;

        // Get distance squared between boids
        boid_t other_boid = boids[j];
        float dx = other_boid.position.x - current_boid->position.x;
        float dy = other_boid.position.y - current_boid->position.y;
        float distance_squared = dx * dx + dy * dy;

        // If within ally_perception radius
        if (distance_squared < ally_perception_radius_squared) {

            // If too close, apply separation
            if (distance_squared < distance_threshold_squared) {
                // Separation
                current_boid->velocity.x -= dx * current_boid->ally_reactivity;
                current_boid->velocity.y -= dy * current_boid->ally_reactivity;
            }

            // Alignment
            avg_velocity.x += other_boid.velocity.x;
            avg_velocity.y += other_boid.velocity.y;

            // Cohesion
            avg_position.x += other_boid.position.x;
            avg_position.y += other_boid.position.y;

            neighbor_count++;
        }
    }

    // Apply alignment and cohesion if there are neighbors
    if (neighbor_count > 0) {
        // Alignment
        avg_velocity.x /= neighbor_count;
        avg_velocity.y /= neighbor_count;
        current_boid->velocity.x += (avg_velocity.x - current_boid->velocity.x) * current_boid->ally_reactivity;
        current_boid->velocity.y += (avg_velocity.y - current_boid->velocity.y) * current_boid->ally_reactivity;
        // Cohesion
        avg_position.x /= neighbor_count;
        avg_position.y /= neighbor_count;
        current_boid->velocity.x += (avg_position.x - current_boid->position.x) * current_boid->ally_reactivity;
        current_boid->velocity.y += (avg_position.y - current_boid->position.y) * current_boid->ally_reactivity;
    }
}

void avoid_predators(boid_t *current_boid, predator_t *predators, int predator_count) {
    float predator_perception_radius_squared = current_boid->predator_perception_radius * current_boid->predator_perception_radius;

    for(int j = 0; j < predator_count; j++) {
        // Get distance squared between boid and predator
        predator_t predator = predators[j];
        float dx = predator.position.x - current_boid->position.x;
        float dy = predator.position.y - current_boid->position.y;
        float distance_squared = dx * dx + dy * dy;

        // If within predator_perception radius, flee
        if (distance_squared < predator_perception_radius_squared) {
            current_boid->velocity.x -= dx * current_boid->predator_reactivity;
            current_boid->velocity.y -= dy * current_boid->predator_reactivity;
        }
    }
}

void contain_boid_within_bounds(boid_t *boid, float width, float height) {
    if (boid->position.x < 0) boid->position.x += width;
    if (boid->position.x >= width) boid->position.x -= width;
    if (boid->position.y < 0) boid->position.y += height;
    if (boid->position.y >= height) boid->position.y -= height;
}