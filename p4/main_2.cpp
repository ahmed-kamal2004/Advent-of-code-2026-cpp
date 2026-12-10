#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <queue>
#include <unordered_map>
#include <mio/mio.hpp>
#include <string_view>

using namespace std;

int main() {

    auto start = chrono::steady_clock::now();

    std::error_code error;
    mio::mmap_source file = mio::make_mmap_source("data.txt", error);

    std::string_view line(file.data(), file.size());

    std::string cleaned;
    cleaned.reserve(line.size());
    std::remove_copy(
        line.begin(), line.end(),
        std::back_inserter(cleaned),
        '\n'
    );


    int j = 1;
    bool no_f = false;
    for (; j <= cleaned.size(); j++){
        no_f = false;
        unordered_map<int, char> hashmap;
        for(int i = 0; i + j < cleaned.size(); i++) {
            if(cleaned[i] == '?') {
                if(hashmap.contains(i)) {
                    if(cleaned[i+j] == '?') {
                        hashmap[i+j] = hashmap[i];
                    } else {
                        if(cleaned[i+j] != hashmap[i]) {
                            no_f = true;
                            break;
                        }
                    }
                }
                continue;
            } else if (cleaned[i+j] == '?') {
                hashmap[i + j] = cleaned[i];
                continue;
            }
            

            if(cleaned[i] != cleaned[i + j]){
                no_f = true;
                break;
            }

        }
        if(!no_f)
            break;
    }
    cout<<j<<endl;
    auto end = chrono::steady_clock::now();
    cerr << "Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " ms" << endl;

    return 0;
}