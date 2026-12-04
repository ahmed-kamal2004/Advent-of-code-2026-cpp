#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <future>
#include <chrono>

using namespace std;

int get_squares(promise<int> prom, int thr_id, int m, const vector<vector<int>>& grph) {

    auto start = chrono::steady_clock::now();
    int sqrs = 0;
    for(int i = 0; i < grph.size(); i++) {
        for(int j = m; j < grph[i].size(); j++) {
            if (!(i + m + thr_id < grph.size() && i + m < grph.size() && j + thr_id < grph[i + m].size() && i + thr_id < grph.size() && j + thr_id - m < grph[i + m + thr_id].size())) {
                continue;
            }  
            if (!grph[i][j] || !grph[i + m][j+thr_id] || !grph[i + m + thr_id][j + thr_id - m] || !grph[i + thr_id][j - m]) {
                continue;
            }
            sqrs++;
        }
    }

    auto end = chrono::steady_clock::now();

    auto duration = chrono::duration<double, milli>(end - start);

    cout << "Thread " << thr_id << " finished with " << sqrs << " squares. in duration " << duration.count() << " ms." << endl;
    prom.set_value(sqrs);
    return sqrs;
}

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

    vector<thread> threads;
    vector<future<int>> futures;
    threads.reserve(max_len);
    futures.reserve(max_len);

    for (int m = 0; m < max_len; m++) {
        for(int k = 1; k <= max_len; k++) {
            promise<int>prom;
            future<int> fut = prom.get_future();
            threads.emplace_back(get_squares, move(prom), k, m, cref(grph));
            futures.push_back(move(fut));
        }
    }

    for(auto& t : threads) {
        t.join();
    }
    for(auto& f : futures) {
        sqrs += f.get();
    }
    cout << sqrs << endl;
    auto end = chrono::steady_clock::now();
    auto duration = chrono::duration<double, milli>(end - start);
    cout << "Total duration: " << duration.count() << " ms." << endl;

    file.close();
    return 0;
}