#include <bits/stdc++.h>
using namespace std;
using namespace chrono;

const int N = 16;

int conflicts(vector<int> &board) {
    int cnt = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (board[i] == board[j] ||
                abs(board[i] - board[j]) == abs(i - j))
                cnt++;
        }
    }
    return cnt;
}

vector<int> hillClimbing() {
    vector<int> board(N);

    for (int i = 0; i < N; i++)
        board[i] = rand() % N;

    while (true) {
        int currentConf = conflicts(board);
        if (currentConf == 0)
            return board;

        vector<int> best = board;
        int bestConf = currentConf;

        for (int row = 0; row < N; row++) {
            int original = board[row];

            for (int col = 0; col < N; col++) {
                if (col == original) continue;

                board[row] = col;
                int newConf = conflicts(board);

                if (newConf < bestConf) {
                    bestConf = newConf;
                    best = board;
                }
            }

            board[row] = original;
        }

        if (bestConf >= currentConf)
            return board;

        board = best;
    }
}

void printBoard(vector<int> &board) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i] == j) cout << "Q ";
            else cout << ". ";
        }
        cout << endl;
    }
}

int main() {
    srand(time(NULL));

    auto start = high_resolution_clock::now();

    vector<int> solution;
    int attempts = 0;

    while (true) {
        attempts++;
        solution = hillClimbing();
        if (conflicts(solution) == 0)
            break;
    }

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);

    cout << "Hill Climbing found solution\n";
    cout << "Attempts: " << attempts << endl;
    cout << "Time: " << duration.count() << " ms\n\n";

    printBoard(solution);
}
