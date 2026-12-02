#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <utility>

using namespace std;

struct comparator {
    bool operator() (const pair<int, int>& a, const pair<int, int>& b) {
        return a.second < b.second;
    }
};

int main() {

    unordered_map<char, int> graph_map = {
        {'r', 1},
        {'o', 2},
        {'y', 3},
        {'g', 4},
        {'b', 5},
        {'v', 6}
    }; 

    int current_color = 1;
    long long dist = 0;

    ifstream file("program.txt");

    string program;

    getline(file, program);

    for (auto t: program) {
        int next_color = graph_map[t];
        if (next_color > current_color) {
            dist += next_color - current_color;
        } else {
            dist += (6 - current_color + next_color);
        }
        current_color = next_color;
    }

    cout << dist << endl;
    file.close();
    return 0;
}