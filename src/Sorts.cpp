#include "Sorts.h"
#include <algorithm>

// ============================================================
// Bubble Sort
// ============================================================
BubbleSorter::BubbleSorter(SortState& state) : st(state), n(state.arr.size()) {}

void BubbleSorter::step() {
    if (st.done) return;

    if (i >= n - 1) {
        st.done = true;
        st.highlightA = st.highlightB = -1;
        std::fill(st.sorted.begin(), st.sorted.end(), true);
        return;
    }

    if (j >= n - 1 - i) {
        // mark the last element of this pass as sorted
        st.sorted[n - 1 - i] = true;
        i++;
        j = 0;
        if (i >= n - 1) {
            st.sorted[0] = true;
            st.done = true;
            st.highlightA = st.highlightB = -1;
        }
        return;
    }

    st.highlightA = j;
    st.highlightB = j + 1;
    st.comparisons++;

    if (st.arr[j] > st.arr[j + 1]) {
        std::swap(st.arr[j], st.arr[j + 1]);
        st.swaps++;
    }
    j++;
}

// ============================================================
// Selection Sort
// ============================================================
SelectionSorter::SelectionSorter(SortState& state) : st(state), n(state.arr.size()) {}

void SelectionSorter::step() {
    if (st.done) return;

    if (i >= n - 1) {
        st.done = true;
        st.highlightA = st.highlightB = -1;
        std::fill(st.sorted.begin(), st.sorted.end(), true);
        return;
    }

    if (!swapping) {
        if (j <= i) {
            // starting new pass
            j = i + 1;
            minIdx = i;
        }

        if (j < n) {
            st.highlightA = minIdx;
            st.highlightB = j;
            st.comparisons++;
            if (st.arr[j] < st.arr[minIdx]) {
                minIdx = j;
            }
            j++;
        } else {
            swapping = true;
        }
    }

    if (swapping) {
        if (minIdx != i) {
            st.highlightA = i;
            st.highlightB = minIdx;
            std::swap(st.arr[i], st.arr[minIdx]);
            st.swaps++;
        }
        st.sorted[i] = true;
        i++;
        j = 0;
        swapping = false;
        if (i >= n - 1) {
            st.sorted[n - 1] = true;
            st.done = true;
            st.highlightA = st.highlightB = -1;
        }
    }
}

// ============================================================
// Insertion Sort
// ============================================================
InsertionSorter::InsertionSorter(SortState& state) : st(state), n(state.arr.size()) {
    st.sorted[0] = true;
}

void InsertionSorter::step() {
    if (st.done) return;

    if (i >= n) {
        st.done = true;
        st.highlightA = st.highlightB = -1;
        std::fill(st.sorted.begin(), st.sorted.end(), true);
        return;
    }

    if (!inserting) {
        key = st.arr[i];
        j = i - 1;
        inserting = true;
    }

    if (j >= 0) {
        st.highlightA = j;
        st.highlightB = j + 1;
        st.comparisons++;
        if (st.arr[j] > key) {
            st.arr[j + 1] = st.arr[j];
            st.swaps++;
            j--;
            return; // yield — one shift per step
        }
    }

    // insert the key
    st.arr[j + 1] = key;
    st.sorted[i] = true;
    i++;
    inserting = false;
}

// ============================================================
// Merge Sort (iterative bottom-up)
// ============================================================
MergeSorter::MergeSorter(SortState& state) : st(state), n(state.arr.size()) {}

void MergeSorter::step() {
    if (st.done) return;

    if (!merging) {
        // find next merge pair
        if (i >= n) {
            width *= 2;
            i = 0;
            if (width >= n) {
                st.done = true;
                st.highlightA = st.highlightB = -1;
                std::fill(st.sorted.begin(), st.sorted.end(), true);
                return;
            }
        }

        mLeft = i;
        mMid = std::min(i + width, n);
        mRight = std::min(i + 2 * width, n);
        i = mRight;

        if (mMid >= mRight) return; // nothing to merge

        // start merging
        temp.clear();
        li = mLeft;
        ri = mMid;
        merging = true;
    }

    if (merging) {
        if (li < mMid && ri < mRight) {
            st.highlightA = li;
            st.highlightB = ri;
            st.comparisons++;
            if (st.arr[li] <= st.arr[ri]) {
                temp.push_back(st.arr[li++]);
            } else {
                temp.push_back(st.arr[ri++]);
                st.swaps++;
            }
        } else if (li < mMid) {
            temp.push_back(st.arr[li++]);
        } else if (ri < mRight) {
            temp.push_back(st.arr[ri++]);
        }

        if (li >= mMid && ri >= mRight) {
            // copy back
            for (int k = 0; k < (int)temp.size(); k++) {
                st.arr[mLeft + k] = temp[k];
            }
            merging = false;
        }
    }
}

// ============================================================
// Quick Sort (iterative with explicit stack)
// ============================================================
QuickSorter::QuickSorter(SortState& state) : st(state), n(state.arr.size()) {
    if (n > 1) {
        QSFrame f;
        f.low = 0;
        f.high = n - 1;
        f.phase = QSFrame::PARTITION;
        // median-of-three pivot selection
        int mid = (f.low + f.high) / 2;
        // sort low, mid, high
        if (st.arr[f.low] > st.arr[mid]) { std::swap(st.arr[f.low], st.arr[mid]); st.swaps++; }
        if (st.arr[f.low] > st.arr[f.high]) { std::swap(st.arr[f.low], st.arr[f.high]); st.swaps++; }
        if (st.arr[mid] > st.arr[f.high]) { std::swap(st.arr[mid], st.arr[f.high]); st.swaps++; }
        std::swap(st.arr[mid], st.arr[f.high]); st.swaps++;
        f.pivotIdx = f.high;
        f.i = f.low;
        f.j = f.low;
        stack.push(f);
    }
}

void QuickSorter::step() {
    if (st.done) return;

    if (stack.empty()) {
        st.done = true;
        st.highlightA = st.highlightB = -1;
        std::fill(st.sorted.begin(), st.sorted.end(), true);
        return;
    }

    QSFrame& f = stack.top();

    if (f.phase == QSFrame::PARTITION) {
        if (f.j < f.high) {
            st.highlightA = f.j;
            st.highlightB = f.pivotIdx;
            st.comparisons++;
            if (st.arr[f.j] < st.arr[f.pivotIdx]) {
                if (f.i != f.j) {
                    std::swap(st.arr[f.i], st.arr[f.j]);
                    st.swaps++;
                }
                f.i++;
            }
            f.j++;
        } else {
            // place pivot
            std::swap(st.arr[f.i], st.arr[f.high]);
            st.swaps++;
            st.sorted[f.i] = true;

            int pivotPos = f.i;
            int low = f.low;
            int high = f.high;
            stack.pop();

            // push right then left so left is processed first
            if (pivotPos + 1 < high) {
                QSFrame rf;
                rf.low = pivotPos + 1;
                rf.high = high;
                rf.phase = QSFrame::PARTITION;
                // median-of-three for right sub
                if (rf.high - rf.low >= 2) {
                    int m = (rf.low + rf.high) / 2;
                    if (st.arr[rf.low] > st.arr[m]) { std::swap(st.arr[rf.low], st.arr[m]); st.swaps++; }
                    if (st.arr[rf.low] > st.arr[rf.high]) { std::swap(st.arr[rf.low], st.arr[rf.high]); st.swaps++; }
                    if (st.arr[m] > st.arr[rf.high]) { std::swap(st.arr[m], st.arr[rf.high]); st.swaps++; }
                    std::swap(st.arr[m], st.arr[rf.high]); st.swaps++;
                }
                rf.pivotIdx = rf.high;
                rf.i = rf.low;
                rf.j = rf.low;
                stack.push(rf);
            } else if (pivotPos + 1 == high) {
                st.sorted[high] = true;
            }

            if (low < pivotPos - 1) {
                QSFrame lf;
                lf.low = low;
                lf.high = pivotPos - 1;
                lf.phase = QSFrame::PARTITION;
                if (lf.high - lf.low >= 2) {
                    int m = (lf.low + lf.high) / 2;
                    if (st.arr[lf.low] > st.arr[m]) { std::swap(st.arr[lf.low], st.arr[m]); st.swaps++; }
                    if (st.arr[lf.low] > st.arr[lf.high]) { std::swap(st.arr[lf.low], st.arr[lf.high]); st.swaps++; }
                    if (st.arr[m] > st.arr[lf.high]) { std::swap(st.arr[m], st.arr[lf.high]); st.swaps++; }
                    std::swap(st.arr[m], st.arr[lf.high]); st.swaps++;
                }
                lf.pivotIdx = lf.high;
                lf.i = lf.low;
                lf.j = lf.low;
                stack.push(lf);
            } else if (low == pivotPos - 1) {
                st.sorted[low] = true;
            }
        }
    }
}
