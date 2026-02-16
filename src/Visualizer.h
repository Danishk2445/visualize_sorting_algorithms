#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "Sorts.h"
#include <vector>
#include <string>
#include <memory>

class Visualizer {
public:
    Visualizer(SDL_Renderer* renderer, TTF_Font* font, TTF_Font* fontSmall, SortAlgorithm algo);
    ~Visualizer();

    // Returns true if user wants to go back to menu
    bool handleEvent(const SDL_Event& e);
    void update();
    void render();

private:
    SDL_Renderer* renderer;
    TTF_Font* font;
    TTF_Font* fontSmall;
    SortAlgorithm algorithm;

    static constexpr int ARRAY_SIZE = 160;
    static constexpr int WIN_W = 1280;
    static constexpr int WIN_H = 720;
    static constexpr int BAR_AREA_TOP = 80;
    static constexpr int BAR_AREA_BOTTOM = 680;

    std::vector<int> arr;
    SortState* sortState = nullptr;

    // Sorter instances (only one active at a time)
    BubbleSorter* bubbleSorter = nullptr;
    SelectionSorter* selectionSorter = nullptr;
    InsertionSorter* insertionSorter = nullptr;
    MergeSorter* mergeSorter = nullptr;
    QuickSorter* quickSorter = nullptr;

    bool paused = false;
    int stepsPerFrame = 2;      // speed control
    Uint32 startTime = 0;
    Uint32 elapsedMs = 0;

    void generateArray();
    void initSorter();
    void cleanupSorter();
    void doStep();

    void renderBars();
    void renderStats();
    void renderText(const std::string& text, int x, int y, SDL_Color color,
                    TTF_Font* f = nullptr, bool centered = false);

    std::string algoName() const;
};
