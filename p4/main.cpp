#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <queue>
#include <unordered_map>

using namespace std;

int main() {

    auto start = chrono::steady_clock::now();

    ifstream file("data.txt");

    string line;

    long long sum = 0;

    while (getline(file, line)) {
        int j = 1;
        bool no_f = false;
        for (; j <= line.size(); j++){
            no_f = false;
            unordered_map<int, char> hashmap;
            for(int i = 0; i + j < line.size(); i++) {
                if(line[i] == '?') {
                    if(hashmap.contains(i)) {
                        if(line[i+j] == '?') {
                            hashmap[i+j] = hashmap[i];
                        } else {
                            if(line[i+j] != hashmap[i]) {
                                no_f = true;
                                break;
                            }
                        }
                    }
                    continue;
                } else if (line[i+j] == '?') {
                    hashmap[i + j] = line[i];
                    continue;
                }
                

                if(line[i] != line[i + j]){
                    no_f = true;
                    break;
                }

                // cout << "curr_value: " << line[i] << endl;
            }
            if(!no_f)
                break;
        }
        cout<<j<<endl;
        sum += j;
    }


    cout << sum << endl;
    auto end = chrono::steady_clock::now();
    cerr << "Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    file.close();
    return 0;
}