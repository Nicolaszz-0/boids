#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>

#include "headers/boid.h"
#include "headers/predator.h"
#include "headers/utils.h"
#include "headers/window.h"

#define TRUE 1
#define FALSE 0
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
    predator_t *predator = malloc(sizeof(predator_t));
    predator->position.x = WIDTH / 2;
    predator->position.y = HEIGHT / 2;
    predator->velocity.x = 0.0f;
    predator->velocity.y = 0.0f;
    predator->prey_perception_radius = 100.0f;
    predator->max_speed = 220.0f;
    predator->acceleration = 1.02f;
    predator->reactivity = 7.0f;

    // UPDATE
    SDL_Event event;
    int is_running = TRUE;
    while (is_running){
        // Polling events
        while (SDL_PollEvent(&event)){
            if(event.type == SDL_QUIT) is_running = FALSE;
        }
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        update_predator(predator, boids, 1, BOID_COUNT, 0.016f);
        draw_predators_batch(renderer, predator, 1, COLOR_RED);

        update_boids(boids, predator, BOID_COUNT, 1, 0.016f);
        draw_boids_batch(renderer, boids, BOID_COUNT, COLOR_WHITE);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // ~60 FPS
    }

    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}