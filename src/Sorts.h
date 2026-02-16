#pragma once
#include <vector>
#include <stack>
#include <functional>

enum class SortAlgorithm {
    BUBBLE,
    SELECTION,
    INSERTION,
    MERGE,
    QUICK
};

struct SortState {
    std::vector<int>& arr;
    int comparisons = 0;
    int swaps = 0;
    bool done = false;

    // Highlighted indices for visualization
    int highlightA = -1;  // currently comparing / accessing
    int highlightB = -1;  // currently comparing / accessing
    int sortedUpTo = -1;  // for algorithms that build sorted region

    std::vector<bool> sorted; // per-element sorted flag

    SortState(std::vector<int>& a) : arr(a), sorted(a.size(), false) {}
};

// ----- Bubble Sort -----
class BubbleSorter {
public:
    BubbleSorter(SortState& state);
    void step(); // perform one comparison/swap step
private:
    SortState& st;
    int i = 0, j = 0;
    int n;
};

// ----- Selection Sort -----
class SelectionSorter {
public:
    SelectionSorter(SortState& state);
    void step();
private:
    SortState& st;
    int i = 0, j = 0, minIdx = 0;
    int n;
    bool swapping = false;
};

// ----- Insertion Sort -----
class InsertionSorter {
public:
    InsertionSorter(SortState& state);
    void step();
private:
    SortState& st;
    int i = 1, j = 0;
    int n;
    int key = 0;
    bool inserting = false;
};

// ----- Merge Sort -----
struct MergeTask {
    int left, right;
    enum Phase { SPLIT, MERGE } phase;
};

class MergeSorter {
public:
    MergeSorter(SortState& state);
    void step();
private:
    SortState& st;
    int n;
    // iterative bottom-up merge sort
    int width = 1;
    int i = 0; // start of current merge
    // merge state
    bool merging = false;
    int mLeft, mMid, mRight;
    std::vector<int> temp;
    int li, ri, ti;
};

// ----- Quick Sort -----
struct QSFrame {
    int low, high;
    int pivotIdx;
    int i, j;
    enum Phase { PARTITION, RECURSE } phase;
};

class QuickSorter {
public:
    QuickSorter(SortState& state);
    void step();
private:
    SortState& st;
    int n;
    std::stack<QSFrame> stack;
};
