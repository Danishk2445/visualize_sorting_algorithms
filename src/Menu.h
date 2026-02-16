#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "Sorts.h"
#include <string>

struct MenuButton {
    SDL_Rect rect;
    std::string label;
    SortAlgorithm algo;
    bool hovered = false;
};

class Menu {
public:
    Menu(SDL_Renderer* renderer, TTF_Font* font);

    // Returns true if an algorithm was selected, filling `selected`
    bool handleEvent(const SDL_Event& e, SortAlgorithm& selected);
    void render();

private:
    SDL_Renderer* renderer;
    TTF_Font* font;

    static constexpr int BUTTON_COUNT = 5;
    MenuButton buttons[5];

    void renderText(const std::string& text, int x, int y, SDL_Color color, bool centered = false);
    void renderRoundedRect(const SDL_Rect& rect, SDL_Color fillColor, SDL_Color borderColor);
};
