#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

const int N = 16;
int col[N];
long long solutions = 0;

bool isSafe(int row) {
    for (int i = 0; i < row; i++) {
        if (col[i] == col[row] ||
            abs(col[i] - col[row]) == abs(i - row))
            return false;
    }
    return true;
}

void backtrack(int row) {
    if (row == N) {
        solutions++;
        return;
    }

    for (int c = 0; c < N; c++) {
        col[row] = c;
        if (isSafe(row)) {
            backtrack(row + 1);
        }
    }
}

int main() {
    auto start = high_resolution_clock::now();

    backtrack(0);

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);

    cout << "Backtracking solutions: " << solutions << endl;
    cout << "Time: " << duration.count() << " ms\n";
}
