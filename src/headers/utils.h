#pragma once

#include <SDL2/SDL.h>
#include <stdint.h>

#include "boid.h"
#include "predator.h"
#include "slider.h"

/*Builds the vertices and indices representation for a single boid */
void build_boid_vertices(boid_t *boid, uint32_t color, SDL_Vertex *out_vertices, int *out_indices, int vertex_offset);

/* Draws a batch of boids to the renderer */
void draw_boids_batch(SDL_Renderer *renderer, boid_t *boids, int count, uint32_t color);

/*Builds the vertices and indices representation for a single predator */
void build_predator_vertices(predator_t *predator, uint32_t color, SDL_Vertex *out_vertices, int *out_indices, int vertex_offset);

/*Draws a batch of predators to the renderer */
void draw_predators_batch(SDL_Renderer *renderer, predator_t *predators, int count, uint32_t color);

/*Draws sliders to the renderer */
void draw_sliders(SDL_Renderer *renderer, slider_t *sliders, int slider_count);