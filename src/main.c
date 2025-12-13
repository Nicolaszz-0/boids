#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>
#include <stdbool.h>

#include "headers/boid.h"
#include "headers/predator.h"
#include "headers/utils.h"
#include "headers/window.h"
#include "headers/vector2.h"
#include "headers/slider.h"

#define COLOR_WHITE 0xFFFFFFFF
#define COLOR_BLACK 0x00000000
#define COLOR_GREY 0x80808080
#define COLOR_RED 0xFF0000FF
#define delta_time 0.030f;

#ifndef BOID_COUNT
#define BOID_COUNT 250
#endif

#ifndef PREDATOR_COUNT
#define PREDATOR_COUNT 1
#endif

int main(){

    // INIT
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Boids", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    boid_t *boids = malloc(BOID_COUNT * sizeof(boid_t));
    // Boids initialization
    for (int i = 0; i < BOID_COUNT; i++) {
        boids[i].position.x = rand() % WIDTH;
        boids[i].position.y = rand() % HEIGHT;
        boids[i].velocity.x = (rand() % 200 - 100) / 1.0f;
        boids[i].velocity.y = (rand() % 200 - 100) / 1.0f;
        boids[i].ally_perception_radius = 50.0f;
        boids[i].ally_reactivity = 0.07f;
        boids[i].predator_perception_radius = 50.0f;
        boids[i].predator_reactivity = 2.0f;
        boids[i].max_speed = 200.0f;
        boids[i].acceleration = 1.01f;
        boids[i].distance_threshold = 20.0f;
    }
    // Predator initialization
    predator_t *predator = malloc(sizeof(predator_t));
    predator->position.x = WIDTH / 2;
    predator->position.y = HEIGHT / 2;
    predator->velocity.x = 0.0f;
    predator->velocity.y = 0.0f;
    predator->prey_perception_radius = 100.0f;
    predator->max_speed = 220.0f;
    predator->acceleration = 1.02f;
    predator->reactivity = 7.0f;
    // Slider for ally distance threshold
    slider_t *sliders = malloc(sizeof(slider_t));
    sliders[0].track = (SDL_Rect){50, HEIGHT - 60, 200, 10};
    sliders[0].handle = (SDL_Rect){50, HEIGHT - 65, 20, 20};
    sliders[0].min_value = 10.0f;
    sliders[0].max_value = 100.0f;
    sliders[0].current_value = 50.0f;
    float **linked_variables = malloc(sizeof(float*)*BOID_COUNT);
    for(int i=0; i<BOID_COUNT; i++){
        linked_variables[i] = &boids[i].distance_threshold;
    }
    sliders[0].linked_variables = linked_variables;
    sliders[0].linked_variable_count = BOID_COUNT;
    sliders[0].is_dragging = false;
    set_handle_to_value(&sliders[0], boids[0].distance_threshold);

    // UPDATE
    SDL_Event event;
    int is_running = true;
    while (is_running){
        // Polling events
        while (SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT) is_running = false;

            if(event.type == SDL_MOUSEBUTTONDOWN || event.type == SDL_MOUSEBUTTONUP || event.type == SDL_MOUSEMOTION){
                update_sliders(sliders, 1, &event);
            }
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        update_predator(predator, boids, 1, BOID_COUNT, 0.016f);
        draw_predators_batch(renderer, predator, 1, COLOR_RED);

        update_boids(boids, predator, BOID_COUNT, 1, 0.016f);
        draw_boids_batch(renderer, boids, BOID_COUNT, COLOR_WHITE);

        draw_sliders(renderer, sliders, 1);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}