#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

void Draw(SDL_Renderer* rnd, float x, float y, float r) {
    for (float dx = -r; dx < r; dx++) {
        for (float dy = -r; dy < r; dy++) {
            if (dx * dx + dy * dy < r * r) {
                SDL_RenderPoint(rnd, x + dx, y + dy);
            }
        }
    }
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("Simple Collision", 640, 480, 0);
    SDL_Renderer* rnd = SDL_CreateRenderer(win, NULL);

    float x1 = 0, y1 = 240, r1 = 30;  
    float x2 = 320, y2 = 40, r2 = 30;   
    const bool* keys = SDL_GetKeyboardState(NULL);

    bool quit = false;
    while (!quit) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) if (e.type == SDL_EVENT_QUIT) quit = true;

        
        x1 += 2.0f; if (x1 > 670) x1 = -30;
        if (keys[SDL_SCANCODE_UP])    y2 -= 4;
        if (keys[SDL_SCANCODE_DOWN])  y2 += 4;
        if (keys[SDL_SCANCODE_LEFT])  x2 -= 4;
        if (keys[SDL_SCANCODE_RIGHT]) x2 += 4;

        float dx = x1 - x2;
        float dy = y1 - y2;
        bool hit = (dx * dx + dy * dy) < (r1 + r2) * (r1 + r2);

        SDL_SetRenderDrawColor(rnd, 0, 0, 0, 255); 
        SDL_RenderClear(rnd);

        if (hit) {
            SDL_SetRenderDrawColor(rnd, 255, 255, 0, 255); 
            Draw(rnd, x1, y1, r1 + 5);
            Draw(rnd, x2, y2, r2 + 5);
        } else {
            SDL_SetRenderDrawColor(rnd, 255, 0, 0, 255);   
            Draw(rnd, x1, y1, r1);
            SDL_SetRenderDrawColor(rnd, 0, 150, 255, 255);
            Draw(rnd, x2, y2, r2);
        }

        SDL_RenderPresent(rnd);
        SDL_Delay(10);
    }

    SDL_Quit();
    return 0;
}