#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>

#include "Graph.h"

using namespace std;

/*@brief Reads file with name filename and inserts in the Graph
  @param filename name of input file
  @param g Graph to process
  @throws runtime_error if file cant be opened
*/
void readFileGraph(string filename, Graph& g){
    ifstream file(filename);
    if(!file.is_open()){
        throw runtime_error("File couldnt Open");
    }
    string line;
    while(getline(file,line)){
        if(!line.empty()){
            stringstream iss(line);
            int u, v;
            char separator;
            iss >> u;
            while(iss >> separator >> v){
                g.insert(u, v);
            }
        }
    }
}

int main(){
    Graph g(1500);
    int center = -1;
    try{
        readFileGraph("input.txt",g);
        center = g.findCenter();
    }catch(const exception& e){
        cerr << "Error: " << e.what() << endl;
    }
    cout << "Part 1 -> Most Central Node:" << center << endl;
    return 0;
}