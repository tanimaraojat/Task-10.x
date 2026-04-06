#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

void RenderFillCircle(SDL_Renderer* renderer, float x, float y, float radius) {
    for (float w = 0; w < radius * 2; w++) {
        for (float h = 0; h < radius * 2; h++) {
            float dx = radius - w;
            float dy = radius - h;
            if ((dx * dx + dy * dy) <= (radius * radius)) {
                SDL_RenderPoint(renderer, x + dx, y + dy);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    int winW = 640;
    int winH = 480;
    SDL_Window* window = SDL_CreateWindow("Growing Circle", winW, winH, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    float initial_radius = 10.0f;
    float current_radius = initial_radius;
    float growth_speed = 0.5f;

    bool quit = false;
    SDL_Event event;

    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) quit = true;
        }

        current_radius += growth_speed;

        if (current_radius >= (winW / 2.0f) || current_radius >= (winH / 2.0f)) {
            current_radius = initial_radius;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        RenderFillCircle(renderer, winW / 2.0f, winH / 2.0f, current_radius);

        SDL_RenderPresent(renderer);
        
        SDL_Delay(1); 
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}