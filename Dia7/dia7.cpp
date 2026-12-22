#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>

#include "BST.h"

using namespace std;

/*@brief helper function that reads coordinates from a given string
  @param temp string to read
  @returns pair<long long, long long> of coordinates*/
pair<long long, long long> getCoords(const string& temp){
    istringstream iss(temp);
    long long x = 0; long long y = 0;
    char aux;
    iss >> x >> aux >> y;
    return {x,y};
}

/*@brief Function that reads input file, evaluates and extracts all nodes, storing them in a pool
  @param filename name of input file
  @returns vector<Node*> pool of pointers to BST nodes
  @throws runtime_error if file couldnt be opened*/
vector<Node*> readFileTree(string filename){
    ifstream file(filename);
    if(!file.is_open()){
        throw runtime_error("File Could not Open");
    }
    vector<Node*> p;
    string line;
    while(getline(file,line)){
        if(!line.empty()){
            istringstream iss(line);
            string name; string is; string third;
            iss >> name >> is >> third;
            if(third == "at"){
                string coordString;
                iss >> coordString;
                pair<long long, long long> coords = getCoords(coordString);
                p.push_back(new Node(name, AT, coords.first, coords.second));
            } else if(third == "between"){
                string p1; string AND;  string p2;
                iss >> p1 >> AND >> p2;
                p.push_back(new Node(name, BETWEEN, 0, 0, p1, p2));
            } else {
                string from; string p1;
                iss >> from >> p1;
                pair<long long, long long> diff = getCoords(third);
                p.push_back(new Node(name,FROM,diff.first,diff.second,p1));
            }
        }
    }
    file.close();
    return p;
}

int main(){
    BST tree;
    vector<Node*> p;
    try{
        p =readFileTree("input.txt");
        tree.build("SHOVEL",p);
    }catch(const exception& e){
        cerr << "Error:" << e.what() << endl;
    }  
    tree.solve();
    cout << tree << endl;;
    cout << "Part 1: SHOVEL coordinates: " << tree.printRoot() << endl;

    for(int i = 0; i < p.size(); i++){
        delete p[i];
    }

    return 0;
}