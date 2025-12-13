
#include <SDL2/SDL.h>

#include "headers/slider.h"

/*Update sliders based on SDL events */
void update_sliders(slider_t *sliders, int slider_count, SDL_Event *event){
    // Get mouse position
    SDL_Point mouse_pos = {event->button.x, event->button.y};

    // Loop through sliders
    for (int i = 0; i < slider_count; i++) {
        slider_t *slider = &sliders[i];
        if(event->type == SDL_MOUSEBUTTONDOWN && SDL_PointInRect(&mouse_pos, &slider->handle)){
            slider->is_dragging = true;
        }
        else if(event->type == SDL_MOUSEBUTTONUP){
            slider->is_dragging = false;
        }
        else if(event->type == SDL_MOUSEMOTION && slider->is_dragging){
            // Update handle position
            slider->handle.x = mouse_pos.x - slider->handle.w / 2;
            // Clamp handle position within track
            if(slider->handle.x < slider->track.x)
                slider->handle.x = slider->track.x;
            if(slider->handle.x > slider->track.x + slider->track.w - slider->handle.w)
                slider->handle.x = slider->track.x + slider->track.w - slider->handle.w;
            // Update current value
            float ratio = (float)(slider->handle.x - slider->track.x) / (slider->track.w - slider->handle.w);
            slider->current_value = slider->min_value + ratio * (slider->max_value - slider->min_value);
            // Update linked variables
            for (int i = 0; i < slider->linked_variable_count; i++)
                *slider->linked_variables[i] = slider->current_value;
        }
    }
}

void set_handle_to_value(slider_t *slider, float value){
    // Clamp value within min and max
    if(value < slider->min_value) value = slider->min_value;
    if(value > slider->max_value) value = slider->max_value;
    slider->current_value = value;
    // Calculate handle position
    float ratio = (value - slider->min_value) / (slider->max_value - slider->min_value);
    slider->handle.x = slider->track.x + ratio * (slider->track.w - slider->handle.w);
}