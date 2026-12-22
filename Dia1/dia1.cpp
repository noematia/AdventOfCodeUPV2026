#include <iostream>
#include <fstream>
#include <string>
#include <exception>
#include <algorithm>
#include "HashTable.h"
#include "TableEntry.h"

using namespace std;

/*@brief boolean compares values of TableEntries a > b
  @param a first data to compare
  @param b second data to compare
  @returns boolean, evaluates to true if a > b*/
bool compareGreater(const TableEntry<int>& a, const TableEntry<int>& b){
        return a.value > b.value;
}

/*@brief boolean compares values of TableEntries a < b
  @param a first data to compare
  @param b second data to compare
  @returns boolean, evaluates to true if a < b*/
bool compareLesser(const TableEntry<int>& a, const TableEntry<int>& b){
        return a.value < b.value;
}

int main(){
    HashTable<int> h(2003);
    ifstream file("input.txt");
    try{
        if(!file.is_open()){
            throw runtime_error("input.txt not opened");
        }
        string line;
        while(getline(file,line)){
            if(h.search(line) == nullptr){
                h.insert(line,1);
            } else {
                h[line]++;
            }
        }
    }
    catch(const exception& e){
        cerr << "Error: " << e.what() << endl;
    }
    auto frequencies = h.to_vector();
    sort(frequencies.begin(), frequencies.end(),compareGreater);
    long long result = 1;
    for(int i = 0; i < 3; i++){
        result *= stoll(frequencies[i].key);
    }
    cout << "Part 1: " << result << endl;
    sort(frequencies.begin(),frequencies.end(),compareLesser);
    result = 1;
    for(int i = 0; i < 3; i++){
        result *= stoll(frequencies[i].key);
    }
    cout << "Part 2: " << result << endl;
    file.close();
    return 0;
}