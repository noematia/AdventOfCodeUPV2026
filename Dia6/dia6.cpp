#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>

#include "Graph.h"

using namespace std;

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


/*@brief Finds the coordinate of a node in a graph based on three other nodes in a Graph
  @param id integer id of the node to find
  @param a structure with the id and coordinates of the first node
  @param b structure with the id and coordinates of the second node
  @param c structure with the id and coordinates of the third node
  @param g Graph that includes all four nodes
  @returns Node structure with the coordinates of the node to find. If an error happens, they are -1.
  @details To avoid solving several absolute value equations, this method
  uses trialiteration, which "rotates" the coordinates by 45 degrees and 
  finds the intersection which always gives a single point unless they are colinear*/

 /*  NO VA Y ME RINDO QUE ES ESTO

Node trialiteration(int id, const Node& a, const Node& b, const Node& c, Graph& g){
    Node result;
    result.id = id;
    result.x = -1;
    result.y = -1;

    long long d1 = g.distance(a.id,id);
    long long d2 = g.distance(b.id,id);
    long long d3 = g.distance(c.id,id);
    cout << "test1"<<endl;
    int u1 = a.x +a.y; int v1 = a.x-a.y;
    int u2 = b.x +b.y; int v2 = b.x-b.y;
    int u3 = c.x +c.y; int v3 = c.x-c.y;
    cout << "test2"<<endl;
    int umin = max({u1-d1, u2-d2,u3-d3});
    int umax = min({u1+d1,u2+d2,u3+d3});
    int vmin = max({v1-d1,v2-d2,v3-d3});
    int vmax = min({v1+d1,v2+d2,v3+d2});
    cout << "test3"<<endl;
    int posU[2] = {umin, umax};
    int posV[2] = {vmin, vmax};
    for(int i = 0;  i < 2; i++){
        for(int j = 0; j < 2; j++){
            int cu = posU[i];
            int cv = posV[j];
            if((cu+cv%2) == 0){
                int cx = (cu+cv)/2;
                int cy = (cu-cv)/2;
                int dt1 = abs(cx-a.x) + abs(cy-a.y);
                int dt2 = abs(cx-b.x) + abs(cy-b.y);
                int dt3 = abs(cx-c.x) + abs(cy-c.y);
                cout << "test4"<<endl;
                if(dt1 == d1 && dt2 == d2 && dt3 == d3){
                    result.x = cx;
                    result.y = cy;
                    cout << "test1"<<endl;
                    return result;
                }
            }
        }
    }
    return result;
}
*/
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
    /*Node a;
    a.id = 1; a.x = 11; a.y = 20;
    Node b;
    b.id = 2; b.x = 10; b.y = 22;
    Node c;
    c.id = 3; c.x = 12; c.y = 20;
    Node result;
    result = trialiteration(2026,a,b,c,g);
    cout << "Part 2 -> 2026 coordinates: " << result.x << "," << result.y << endl;*/
    return 0;
}