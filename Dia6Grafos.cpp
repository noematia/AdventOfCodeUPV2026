#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <vector>
#include <algorithm>
#include "Graph.h"
#include "HashTable.h"

using namespace std;

bool existeNodo(int nodo, HashTable<vector<int>>& Memoria) {
    return (Memoria.search(to_string(nodo)) != nullptr);
}

bool yaConectados(int u, int v, HashTable<vector<int>>& Memoria) {
    vector<int>* vecinos = Memoria.search(to_string(u));
    if (vecinos == nullptr) return false;
    return find(vecinos->begin(), vecinos->end(), v) != vecinos->end();
}

void agregarConexion(int nodo1, int nodo2, HashTable<vector<int>>& Memoria) {
    string clave1 = to_string(nodo1);
    vector<int>* vecinos1 = Memoria.search(clave1);
    if (vecinos1 == nullptr) {
        Memoria.insert(clave1, vector<int>{nodo2});
    } else if (find(vecinos1->begin(), vecinos1->end(), nodo2) == vecinos1->end()) {
        vecinos1->push_back(nodo2);
    }

    string clave2 = to_string(nodo2);
    vector<int>* vecinos2 = Memoria.search(clave2);
    if (vecinos2 == nullptr) {
        Memoria.insert(clave2, vector<int>{nodo1});
    } else if (find(vecinos2->begin(), vecinos2->end(), nodo1) == vecinos2->end()) {
        vecinos2->push_back(nodo1);
    }
}

void readFileGraph(string filename, Graph& g, HashTable<vector<int>>& Memoria){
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
                if (!yaConectados(u, v, Memoria)) {
                    agregarConexion(u, v, Memoria);
                    g.insert(u, v);
                }
            }
        }
    }
}

int main(){
    Graph g(1500);
    HashTable<vector<int>> Memoria(5000);
    int center = -1;
    try{
        readFileGraph("inputDia6.txt",g, Memoria);
        center = g.findCenter();
    }catch(const exception& e){
        cerr << "Error: " << e.what() << endl;
    }
    cout << "Part 1 -> Most Central Node:" << center << endl;
    
    return 0;
}
