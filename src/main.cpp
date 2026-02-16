#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "App.h"
#include <cstdio>
#include <cstdlib>

static const int WIN_W = 1280;
static const int WIN_H = 720;

int main(int /*argc*/, char* /*argv*/[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init failed: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Sorting Algorithm Visualizer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIN_W, WIN_H,
        SDL_WINDOW_SHOWN
    );
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Try multiple font paths (common Linux locations)
    const char* fontPaths[] = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/usr/share/fonts/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf",
        "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf",
        "/usr/share/fonts/noto/NotoSans-Regular.ttf",
        nullptr
    };

    TTF_Font* font = nullptr;
    TTF_Font* fontSmall = nullptr;

    for (int i = 0; fontPaths[i]; i++) {
        font = TTF_OpenFont(fontPaths[i], 28);
        if (font) {
            fontSmall = TTF_OpenFont(fontPaths[i], 18);
            if (!fontSmall) {
                TTF_CloseFont(font);
                font = nullptr;
                continue;
            }
            break;
        }
    }

    if (!font) {
        fprintf(stderr, "Could not find a suitable TTF font.\n"
                        "Install fonts: sudo apt install fonts-dejavu-core\n");
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    {
        App app(window, renderer, font, fontSmall);

        while (!app.shouldQuit()) {
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                app.handleEvent(e);
            }
            app.update();
            app.render();
        }
    }

    TTF_CloseFont(fontSmall);
    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
