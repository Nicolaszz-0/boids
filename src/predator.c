#include <math.h>

#include "headers/predator.h"
#include "headers/boid.h"
#include "headers/window.h"

void update_predator(predator_t *predators, boid_t *preys, int predator_count, int prey_count, float delta_time) {
    // Modify each predator's velocity based on predator rules
    for (int i = 0; i < predator_count; i++) {

        // Update predator's velocity
        apply_predator_rules(&predators[i], preys, prey_count);
        
        // Apply acceleration to counteract velocity changes
        predators[i].velocity.x *= predators[i].acceleration;
        predators[i].velocity.y *= predators[i].acceleration;
        
        // Clamp velocity to max speed
        float speed_squared = predators[i].velocity.x * predators[i].velocity.x + predators[i].velocity.y * predators[i].velocity.y;
        if (speed_squared > predators[i].max_speed * predators[i].max_speed) {
            float speed = sqrtf(speed_squared);
            predators[i].velocity.x = (predators[i].velocity.x / speed) * predators[i].max_speed;
            predators[i].velocity.y = (predators[i].velocity.y / speed) * predators[i].max_speed;
        }

        // Move the predators according to their velocity
        predators[i].position.x += predators[i].velocity.x * delta_time;
        predators[i].position.y += predators[i].velocity.y * delta_time;

        // Keep predators within bounds
        contain_predator_within_bounds(&predators[i], WIDTH, HEIGHT);
    }
}

void apply_predator_rules(predator_t *current_predator, boid_t *preys, int prey_count) {

    float prey_perception_radius_squared = current_predator->prey_perception_radius * current_predator->prey_perception_radius;
    vector2_t avg_prey_position = {0.0f, 0.0f};
    int neighbor_count = 0;

    for(int j = 0; j < prey_count; j++) {

        // Get distance squared between predator and prey
        boid_t prey = preys[j];
        float dx = prey.position.x - current_predator->position.x;
        float dy = prey.position.y - current_predator->position.y;
        float distance_squared = dx * dx + dy * dy;

        // If within prey_perception radius
        if (distance_squared < prey_perception_radius_squared) {
            avg_prey_position.x += prey.position.x;
            avg_prey_position.y += prey.position.y;
            neighbor_count++;
        }
    }

    // If there are nearby preys, chase them
    if (neighbor_count > 0) {
        avg_prey_position.x /= neighbor_count;
        avg_prey_position.y /= neighbor_count;

        // Calculate direction towards average prey position
        vector2_t direction_to_prey;
        direction_to_prey.x = avg_prey_position.x - current_predator->position.x;
        direction_to_prey.y = avg_prey_position.y - current_predator->position.y;

        // Normalize direction
        float magnitude = sqrtf(direction_to_prey.x * direction_to_prey.x + direction_to_prey.y * direction_to_prey.y);
        if (magnitude > 0.0f) {
            direction_to_prey.x /= magnitude;
            direction_to_prey.y /= magnitude;

            // Adjust predator's velocity towards prey
            current_predator->velocity.x += direction_to_prey.x * current_predator->reactivity;
            current_predator->velocity.y += direction_to_prey.y * current_predator->reactivity;
        }
    }
}

void contain_predator_within_bounds(predator_t *predator, float width, float height) {
    if (predator->position.x < 0) predator->position.x += width;
    if (predator->position.x >= width) predator->position.x -= width;
    if (predator->position.y < 0) predator->position.y += height;
    if (predator->position.y >= height) predator->position.y -= height;
}