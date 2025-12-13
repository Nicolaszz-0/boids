#include <SDL2/SDL.h>
#include <stdint.h>
#include <math.h>

#include "headers/boid.h"
#include "headers/predator.h"
#include "headers/slider.h"

void build_boid_vertices(boid_t *boid, uint32_t color, SDL_Vertex *out_vertices, int *out_indices, int vertex_offset){
    // Boid attributes
    float x = boid->position.x;
    float y = boid->position.y;
    float boid_angle = atan2f(boid->velocity.y, boid->velocity.x);

    // Define the vertices of the boid (triangle shape)
    out_vertices[0].position.x = x;
    out_vertices[0].position.y = y;

    out_vertices[1].position.x = x - 10*cosf(boid_angle) - 5*sinf(boid_angle);
    out_vertices[1].position.y = y - 10*sinf(boid_angle) + 5*cosf(boid_angle);

    out_vertices[2].position.x = x - 7*cosf(boid_angle);
    out_vertices[2].position.y = y - 7*sinf(boid_angle);

    out_vertices[3].position.x = x - 10*cosf(boid_angle) + 5*sinf(boid_angle);
    out_vertices[3].position.y = y - 10*sinf(boid_angle) - 5*cosf(boid_angle);

    out_vertices[0].color.r = (color >> 24) & 0xFF;
    out_vertices[0].color.g = (color >> 16) & 0xFF;
    out_vertices[0].color.b = (color >> 8) & 0xFF;
    out_vertices[0].color.a = color & 0xFF;
    out_vertices[1].color = out_vertices[0].color;
    out_vertices[2].color = out_vertices[0].color; 
    out_vertices[3].color = out_vertices[0].color;

    // Define triangle indices for two triangles forming the boid shape
    out_indices[0] = vertex_offset + 0;
    out_indices[1] = vertex_offset + 1;
    out_indices[2] = vertex_offset + 2;
    out_indices[3] = vertex_offset + 0;
    out_indices[4] = vertex_offset + 2;
    out_indices[5] = vertex_offset + 3;
}


void draw_boids_batch(SDL_Renderer *renderer, boid_t *boids, int count, uint32_t color) {
    SDL_Vertex *vertices = malloc(count * 4 * sizeof(SDL_Vertex));
    int *indices = malloc(count * 6 * sizeof(int));
    
    for (int i = 0; i < count; i++) {
        build_boid_vertices(&boids[i], color, &vertices[i * 4], &indices[i * 6], i * 4);
    }
    
    SDL_RenderGeometry(renderer, NULL, vertices, count * 4, indices, count * 6);
    
    free(vertices);
    free(indices);
}

void build_predator_vertices(predator_t *predator, uint32_t color, SDL_Vertex *out_vertices, int *out_indices, int vertex_offset){
    // Predator attributes
    float x = predator->position.x;
    float y = predator->position.y;
    float predator_angle = atan2f(predator->velocity.y, predator->velocity.x);

    // Define the vertices of the predator (larger triangle shape)
    out_vertices[0].position.x = x;
    out_vertices[0].position.y = y;

    out_vertices[1].position.x = x - 20*cosf(predator_angle) - 10*sinf(predator_angle);
    out_vertices[1].position.y = y - 20*sinf(predator_angle) + 10*cosf(predator_angle);

    out_vertices[2].position.x = x - 15*cosf(predator_angle);
    out_vertices[2].position.y = y - 15*sinf(predator_angle);

    out_vertices[3].position.x = x - 20*cosf(predator_angle) + 10*sinf(predator_angle);
    out_vertices[3].position.y = y - 20*sinf(predator_angle) - 10*cosf(predator_angle);

    out_vertices[0].color.r = (color >> 24) & 0xFF;
    out_vertices[0].color.g = (color >> 16) & 0xFF;
    out_vertices[0].color.b = (color >> 8) & 0xFF;
    out_vertices[0].color.a = color & 0xFF;
    out_vertices[1].color = out_vertices[0].color;
    out_vertices[2].color = out_vertices[0].color; 
    out_vertices[3].color = out_vertices[0].color;

    // Define triangle indices for two triangles forming the predator shape
    out_indices[0] = vertex_offset + 0;
    out_indices[1] = vertex_offset + 1;
    out_indices[2] = vertex_offset + 2;
    out_indices[3] = vertex_offset + 0;
    out_indices[4] = vertex_offset + 2;
    out_indices[5] = vertex_offset + 3;
}

void draw_predators_batch(SDL_Renderer *renderer, predator_t *predators, int count, uint32_t color) {
    SDL_Vertex *vertices = malloc(count * 4 * sizeof(SDL_Vertex));
    int *indices = malloc(count * 6 * sizeof(int));
    
    for (int i = 0; i < count; i++) {
        build_predator_vertices(&predators[i], color, &vertices[i * 4], &indices[i * 6], i * 4);
    }
    
    SDL_RenderGeometry(renderer, NULL, vertices, count * 4, indices, count * 6);
    
    free(vertices);
    free(indices);
}

void draw_sliders(SDL_Renderer *renderer, slider_t *sliders, int slider_count){
    for(int i = 0; i < slider_count; i++){
        slider_t *slider = &sliders[i];
        // Draw track
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        SDL_RenderFillRect(renderer, &slider->track);
        // Draw handle
        SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
        SDL_RenderFillRect(renderer, &slider->handle);
    }
}