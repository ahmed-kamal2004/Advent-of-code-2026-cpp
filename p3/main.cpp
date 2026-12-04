#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>

using namespace std;

int main() {

    auto start = chrono::steady_clock::now();

    ifstream file("data.txt");

    string line;

    vector<vector<int>> grph;

    while (getline(file, line)) {
        grph.push_back(vector<int>());
        for (char c : line) {
            if (c == '#') {
                grph.back().push_back(1);
            } else {
                grph.back().push_back(0);
            }
        }
    }

    int max_len = min(grph.size(), grph[0].size());
    long long sqrs = 0;

    for(int i = 0; i < grph.size(); i++) {
        for(int j = 0; j < grph[i].size(); j++) {
            for(int k = 1; k <= max_len; k++) {
                if (!(i + k < grph.size() && j + k < grph[i].size())) {
                    continue;
                }         
                if (!grph[i][j] || !grph[i+k][j] || !grph[i][j+k] || !grph[i+k][j+k]) {
                    continue;
                }
                sqrs++;
            }
        }
    }

    cout << sqrs << endl;
    auto end = chrono::steady_clock::now();
    cerr << "Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    file.close();
    return 0;
}