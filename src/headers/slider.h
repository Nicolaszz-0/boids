# pragma once

#include <SDL2/SDL.h>
#include <stdbool.h>

typedef struct Slider{
    SDL_Rect track;
    SDL_Rect handle;
    float min_value;
    float max_value;
    float current_value;
    float **linked_variables;
    int linked_variable_count;
    bool is_dragging;
} slider_t;

/* Set the slider handle position based on a given value */
void set_handle_to_value(slider_t *slider, float value);

/* Update sliders based on SDL events */
void update_sliders(slider_t *sliders, int slider_count, SDL_Event *event);