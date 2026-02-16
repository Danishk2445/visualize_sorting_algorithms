#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "Menu.h"
#include "Visualizer.h"
#include "Sorts.h"

enum class AppState {
    MENU,
    SORTING,
};

class App {
public:
    App(SDL_Window* window, SDL_Renderer* renderer, TTF_Font* font, TTF_Font* fontSmall);
    ~App();

    void handleEvent(const SDL_Event& e);
    void update();
    void render();

    bool shouldQuit() const { return quit; }

private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    TTF_Font* fontSmall;

    AppState state = AppState::MENU;
    Menu menu;
    Visualizer* visualizer = nullptr;

    bool quit = false;

    void startSorting(SortAlgorithm algo);
    void returnToMenu();
};
