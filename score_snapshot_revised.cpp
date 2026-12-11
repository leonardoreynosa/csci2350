// CSCI 2350 - Assignment 2 - Task C
// Name: TODO
// R number: TODO
#include <iostream>
#include <new>

int maxScore(const int* scores, int count);
bool updateScore(int* scores, int count, int index, int replacement);

int* cloneScores(const int* source, int count) {
    if (source == nullptr || count <= 0) {
        return nullptr;
    }

    int* clone = new (std::nothrow) int[count];
    if (clone == nullptr) {
        return nullptr;
    }

    for (int i = 0; i < count; ++i) {
        clone[i] = source[i];
    }
    return clone;
}

void curveScores(int* scores, int count) {
    if (scores == nullptr || count <= 0) {
        return;
    }

    for (int i = 0; i < count; ++i) {
        scores[i] += 5;
        if (scores[i] > 100) {
            scores[i] = 100;
        }
    }
}

void printScores(const int* scores, int count) {
    for (int i = 0; i < count; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << scores[i];
    }
    std::cout << '\n';
}


int main() {
    int count = 0;
    int* working = nullptr;
    int* snapshot = nullptr;

    if (!(std::cin >> count) || count < 1 || count > 20) {
        std::cout << "Invalid score count\n";
        return 0;
    }

    working = new (std::nothrow) int[count];
    if (working == nullptr) {
        std::cout << "Unable to allocate scores\n";
        return 0;
    }

    for (int i = 0; i < count; ++i) {
        if (!(std::cin >> working[i]) || working[i] < 0 || working[i] > 100) {
            std::cout << "Invalid score data\n";
            delete[] working;
            return 0;
        }
    }

    snapshot = cloneScores(working, count);
    if (snapshot == nullptr) {
        std::cout << "Unable to allocate snapshot\n";
        delete[] working;
        return 0;
    }

    int index = 0;
    int replacement = 0;
    if (!(std::cin >> index >> replacement)) {
        std::cout << "Invalid correction data\n";
        delete[] working;
        delete[] snapshot;
        return 0;
    }

    const bool corrected = updateScore(working, count, index, replacement);
    std::cout << "correction applied: " << (corrected ? "true" : "false") << '\n';
    std::cout << "working scores: ";
    printScores(working, count);
    std::cout << "working max: " << maxScore(working, count) << '\n';

    curveScores(working, count);
    std::cout << "curved scores: ";
    printScores(working, count);
    std::cout << "curved max: " << maxScore(working, count) << '\n';

    delete[] working;
    working = nullptr;
    std::cout << "snapshot after working release: ";
    printScores(snapshot, count);
    std::cout << "snapshot max: " << maxScore(snapshot, count) << '\n';
    delete[] snapshot;
    snapshot = nullptr;
    std::cout << "owners cleared: "
              << (working == nullptr && snapshot == nullptr ? "true" : "false") << '\n';

    return 0;
}
