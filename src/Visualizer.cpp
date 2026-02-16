#include "Visualizer.h"
#include <algorithm>
#include <random>
#include <cstdio>

Visualizer::Visualizer(SDL_Renderer* renderer, TTF_Font* font, TTF_Font* fontSmall, SortAlgorithm algo)
    : renderer(renderer), font(font), fontSmall(fontSmall), algorithm(algo) {
    generateArray();
    initSorter();
    startTime = SDL_GetTicks();
}

Visualizer::~Visualizer() {
    cleanupSorter();
}

void Visualizer::generateArray() {
    arr.resize(ARRAY_SIZE);
    int maxH = BAR_AREA_BOTTOM - BAR_AREA_TOP;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = (i + 1) * maxH / ARRAY_SIZE;
    }
    // shuffle
    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(arr.begin(), arr.end(), rng);
}

void Visualizer::initSorter() {
    cleanupSorter();
    sortState = new SortState(arr);

    switch (algorithm) {
        case SortAlgorithm::BUBBLE:
            bubbleSorter = new BubbleSorter(*sortState);
            break;
        case SortAlgorithm::SELECTION:
            selectionSorter = new SelectionSorter(*sortState);
            break;
        case SortAlgorithm::INSERTION:
            insertionSorter = new InsertionSorter(*sortState);
            break;
        case SortAlgorithm::MERGE:
            mergeSorter = new MergeSorter(*sortState);
            break;
        case SortAlgorithm::QUICK:
            quickSorter = new QuickSorter(*sortState);
            break;
    }
}

void Visualizer::cleanupSorter() {
    delete bubbleSorter; bubbleSorter = nullptr;
    delete selectionSorter; selectionSorter = nullptr;
    delete insertionSorter; insertionSorter = nullptr;
    delete mergeSorter; mergeSorter = nullptr;
    delete quickSorter; quickSorter = nullptr;
    delete sortState; sortState = nullptr;
}

void Visualizer::doStep() {
    if (!sortState || sortState->done) return;

    switch (algorithm) {
        case SortAlgorithm::BUBBLE:    if (bubbleSorter) bubbleSorter->step(); break;
        case SortAlgorithm::SELECTION: if (selectionSorter) selectionSorter->step(); break;
        case SortAlgorithm::INSERTION: if (insertionSorter) insertionSorter->step(); break;
        case SortAlgorithm::MERGE:     if (mergeSorter) mergeSorter->step(); break;
        case SortAlgorithm::QUICK:     if (quickSorter) quickSorter->step(); break;
    }
}

bool Visualizer::handleEvent(const SDL_Event& e) {
    if (e.type == SDL_KEYDOWN) {
        switch (e.key.keysym.sym) {
            case SDLK_ESCAPE:
                return true; // go back to menu
            case SDLK_SPACE:
                paused = !paused;
                break;
            case SDLK_r:
                generateArray();
                initSorter();
                paused = false;
                startTime = SDL_GetTicks();
                elapsedMs = 0;
                break;
            case SDLK_UP:
                stepsPerFrame = std::min(stepsPerFrame * 2, 64);
                break;
            case SDLK_DOWN:
                stepsPerFrame = std::max(stepsPerFrame / 2, 1);
                break;
        }
    }
    return false;
}

void Visualizer::update() {
    if (paused) return;
    if (sortState && !sortState->done) {
        elapsedMs = SDL_GetTicks() - startTime;
        for (int i = 0; i < stepsPerFrame; i++) {
            doStep();
            if (sortState->done) break;
        }
    }
}

void Visualizer::render() {
    renderBars();
    renderStats();
}

void Visualizer::renderBars() {
    float barW = (float)WIN_W / ARRAY_SIZE;
    int maxH = BAR_AREA_BOTTOM - BAR_AREA_TOP;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int h = arr[i];
        int x = (int)(i * barW);
        int y = BAR_AREA_BOTTOM - h;
        int w = std::max((int)barW - 1, 1);

        SDL_Color col;
        if (sortState && sortState->done) {
            // gradient green when done
            int g = 160 + (h * 95 / maxH);
            col = {0, (Uint8)g, (Uint8)(100 + h * 80 / maxH), 255};
        } else if (sortState && (i == sortState->highlightA || i == sortState->highlightB)) {
            // Highlight: magenta for active comparison
            col = {255, 50, 120, 255};
        } else if (sortState && sortState->sorted[i]) {
            // sorted: cyan
            col = {0, 232, 209, 255};
        } else {
            // default: gradient blue-purple based on height
            int r = 60 + h * 40 / maxH;
            int g = 60 + h * 30 / maxH;
            int b = 140 + h * 80 / maxH;
            col = {(Uint8)r, (Uint8)g, (Uint8)b, 255};
        }

        SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, col.a);
        SDL_Rect bar = { x, y, w, h };
        SDL_RenderFillRect(renderer, &bar);
    }
}

void Visualizer::renderStats() {
    // Semi-transparent stats panel
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 10, 10, 30, 200);
    SDL_Rect panel = { WIN_W - 310, 10, 300, 200 };
    SDL_RenderFillRect(renderer, &panel);

    // Panel border
    SDL_SetRenderDrawColor(renderer, 0, 232, 209, 180);
    SDL_RenderDrawRect(renderer, &panel);

    int tx = panel.x + 15;
    int ty = panel.y + 12;
    int lineH = 28;

    SDL_Color cyan = {0, 232, 209, 255};
    SDL_Color white = {220, 220, 240, 255};
    SDL_Color muted = {150, 150, 180, 255};

    renderText(algoName(), tx, ty, cyan, fontSmall);
    ty += lineH + 4;

    char buf[64];
    snprintf(buf, sizeof(buf), "Comparisons: %d", sortState ? sortState->comparisons : 0);
    renderText(buf, tx, ty, white, fontSmall);
    ty += lineH;

    snprintf(buf, sizeof(buf), "Swaps: %d", sortState ? sortState->swaps : 0);
    renderText(buf, tx, ty, white, fontSmall);
    ty += lineH;

    float secs = elapsedMs / 1000.0f;
    snprintf(buf, sizeof(buf), "Time: %.1fs", secs);
    renderText(buf, tx, ty, white, fontSmall);
    ty += lineH;

    snprintf(buf, sizeof(buf), "Speed: %dx", stepsPerFrame);
    renderText(buf, tx, ty, muted, fontSmall);
    ty += lineH;

    if (sortState && sortState->done) {
        renderText("SORTED!", tx, ty, {0, 255, 140, 255}, fontSmall);
    } else if (paused) {
        renderText("PAUSED", tx, ty, {255, 200, 50, 255}, fontSmall);
    }

    // Controls hint at bottom
    renderText("SPACE: Pause | R: Reset | ESC: Menu | UP / DOWN: Speed",
               WIN_W / 2, WIN_H - 20, muted, fontSmall, true);
}

void Visualizer::renderText(const std::string& text, int x, int y, SDL_Color color,
                            TTF_Font* f, bool centered) {
    TTF_Font* useFont = f ? f : font;
    SDL_Surface* surf = TTF_RenderUTF8_Blended(useFont, text.c_str(), color);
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

std::string Visualizer::algoName() const {
    switch (algorithm) {
        case SortAlgorithm::BUBBLE:    return "Bubble Sort";
        case SortAlgorithm::SELECTION: return "Selection Sort";
        case SortAlgorithm::INSERTION: return "Insertion Sort";
        case SortAlgorithm::MERGE:     return "Merge Sort";
        case SortAlgorithm::QUICK:     return "Quick Sort";
    }
    return "Unknown";
}
