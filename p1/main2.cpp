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

    ifstream file("data2.txt");

    string line;

    unordered_map<int, int> numCount;
    priority_queue<pair<int, int>, vector<pair<int, int>>, comparator> maxHeap;

    while (getline(file, line)) {
        int num = std::stoi(line);
        numCount[num]--;
    }

    for(auto pair : numCount){
        maxHeap.push(pair);
        cout << pair.first << " " << pair.second << endl;
    }

    int counter = 0;
    long long multi = 1;

    while (!maxHeap.empty() && counter < 3) {
        multi *= maxHeap.top().first;
        maxHeap.pop();
        counter++;
    }
    cout << multi << endl;


    file.close();
    return 0;
}