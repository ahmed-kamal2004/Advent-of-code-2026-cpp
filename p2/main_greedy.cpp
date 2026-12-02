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

int dis(int curr, int next) {
    if (next > curr) {
        return (next - curr);
    } else {
        return (6 - curr + next);
    }
}

int main() {

    unordered_map<char, int> graph_map = {
        {'r', 1},
        {'o', 2},
        {'y', 3},
        {'g', 4},
        {'b', 5},
        {'v', 6}
    }; 

    ifstream file("program2.txt");
    unordered_map<char, int> color_count;

    string program;

    getline(file, program);

    for (auto t: program) {
        color_count[t]++;
    }

    long long max_o_dis = 0;
    char current = 'r';
    while (true) {
        if(color_count.empty()) {
            break;
        }
        // first, I need to get the max to the current.
        int max_dis = 0;
        char next_max; 
        for(auto t: color_count) {
            if (max_dis < dis(graph_map[current], graph_map[t.first])) {
                max_dis = dis(graph_map[current], graph_map[t.first]);
                next_max = t.first;
            }
        }

        max_o_dis += (dis(graph_map[current], graph_map[next_max]) + 6 * (color_count[next_max] - 1));
        color_count.erase(next_max);
        current = next_max;
    }

    cout << max_o_dis << endl;
    file.close();
    return 0;
}