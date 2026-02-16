#include "App.h"

App::App(SDL_Window* window, SDL_Renderer* renderer, TTF_Font* font, TTF_Font* fontSmall)
    : window(window), renderer(renderer), font(font), fontSmall(fontSmall),
      menu(renderer, font) {}

App::~App() {
    delete visualizer;
}

void App::handleEvent(const SDL_Event& e) {
    if (e.type == SDL_QUIT) {
        quit = true;
        return;
    }

    if (state == AppState::MENU) {
        SortAlgorithm selected;
        if (menu.handleEvent(e, selected)) {
            startSorting(selected);
        }
    } else if (state == AppState::SORTING) {
        if (visualizer) {
            if (visualizer->handleEvent(e)) {
                returnToMenu();
            }
        }
    }
}

void App::update() {
    if (state == AppState::SORTING && visualizer) {
        visualizer->update();
    }
}

void App::render() {
    // dark background
    SDL_SetRenderDrawColor(renderer, 0x1a, 0x1a, 0x2e, 0xFF);
    SDL_RenderClear(renderer);

    if (state == AppState::MENU) {
        menu.render();
    } else if (state == AppState::SORTING) {
        if (visualizer) {
            visualizer->render();
        }
    }

    SDL_RenderPresent(renderer);
}

void App::startSorting(SortAlgorithm algo) {
    delete visualizer;
    visualizer = new Visualizer(renderer, font, fontSmall, algo);
    state = AppState::SORTING;
}

void App::returnToMenu() {
    delete visualizer;
    visualizer = nullptr;
    state = AppState::MENU;
}
