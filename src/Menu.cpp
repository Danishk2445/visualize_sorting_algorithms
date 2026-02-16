#include "Menu.h"
#include <cstring>

Menu::Menu(SDL_Renderer* renderer, TTF_Font* font)
    : renderer(renderer), font(font) {

    const char* labels[] = {
        "Bubble Sort", "Selection Sort", "Insertion Sort",
        "Merge Sort", "Quick Sort"
    };
    SortAlgorithm algos[] = {
        SortAlgorithm::BUBBLE, SortAlgorithm::SELECTION,
        SortAlgorithm::INSERTION, SortAlgorithm::MERGE,
        SortAlgorithm::QUICK
    };

    int btnW = 320, btnH = 60;
    int startY = 220;
    int gap = 20;
    int centerX = 640 - btnW / 2;

    for (int i = 0; i < BUTTON_COUNT; i++) {
        buttons[i].rect = { centerX, startY + i * (btnH + gap), btnW, btnH };
        buttons[i].label = labels[i];
        buttons[i].algo = algos[i];
    }
}

bool Menu::handleEvent(const SDL_Event& e, SortAlgorithm& selected) {
    if (e.type == SDL_MOUSEMOTION) {
        int mx = e.motion.x, my = e.motion.y;
        for (int i = 0; i < BUTTON_COUNT; i++) {
            SDL_Point p = { mx, my };
            buttons[i].hovered = SDL_PointInRect(&p, &buttons[i].rect);
        }
    }

    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
        int mx = e.button.x, my = e.button.y;
        for (int i = 0; i < BUTTON_COUNT; i++) {
            SDL_Point p = { mx, my };
            if (SDL_PointInRect(&p, &buttons[i].rect)) {
                selected = buttons[i].algo;
                return true;
            }
        }
    }

    return false;
}

void Menu::render() {
    // Title
    renderText("Sorting Algorithm Visualizer", 640, 80, {0, 232, 209, 255}, true);

    // Subtitle
    renderText("Select an algorithm to begin", 640, 140, {150, 150, 180, 255}, true);

    for (int i = 0; i < BUTTON_COUNT; i++) {
        SDL_Color fill, border;
        if (buttons[i].hovered) {
            fill = {40, 42, 84, 255};
            border = {0, 232, 209, 255};
        } else {
            fill = {30, 30, 60, 255};
            border = {60, 60, 120, 255};
        }
        renderRoundedRect(buttons[i].rect, fill, border);

        SDL_Color textCol = buttons[i].hovered
            ? SDL_Color{0, 232, 209, 255}
            : SDL_Color{220, 220, 240, 255};

        renderText(buttons[i].label,
                   buttons[i].rect.x + buttons[i].rect.w / 2,
                   buttons[i].rect.y + buttons[i].rect.h / 2 - 10,
                   textCol, true);
    }

    // Footer
    renderText("Controls:  SPACE = Pause  |  R = Reset  |  ESC = Back  |  UP/DOWN = Speed",
               640, 670, {100, 100, 140, 255}, true);
}

void Menu::renderText(const std::string& text, int x, int y, SDL_Color color, bool centered) {
    SDL_Surface* surf = TTF_RenderText_Blended(font, text.c_str(), color);
    if (!surf) return;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect dst;
    dst.w = surf->w;
    dst.h = surf->h;
    if (centered) {
        dst.x = x - surf->w / 2;
        dst.y = y - surf->h / 2;
    } else {
        dst.x = x;
        dst.y = y;
    }
    SDL_FreeSurface(surf);
    SDL_RenderCopy(renderer, tex, nullptr, &dst);
    SDL_DestroyTexture(tex);
}

void Menu::renderRoundedRect(const SDL_Rect& rect, SDL_Color fillColor, SDL_Color borderColor) {
    // Fill
    SDL_SetRenderDrawColor(renderer, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    SDL_RenderFillRect(renderer, &rect);

    // Border (2px)
    SDL_SetRenderDrawColor(renderer, borderColor.r, borderColor.g, borderColor.b, borderColor.a);
    SDL_RenderDrawRect(renderer, &rect);
    SDL_Rect inner = { rect.x + 1, rect.y + 1, rect.w - 2, rect.h - 2 };
    SDL_RenderDrawRect(renderer, &inner);
}
