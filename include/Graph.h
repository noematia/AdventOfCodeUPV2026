#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <limits>

using namespace std;

/*@brief Graph of undirected nodes
  @param neigh vector<vector<int>> array of nodes with their neighbors*/
class Graph{
    private:
        vector<vector<int>> neigh;

        // @brief private function that resizes list if too small for node
        void resize(int node){
            if(node >= neigh.size()){
                neigh.resize(node+1);
            }
        }
    public:
        /*@brief Initializes graph of size n
          @param max starting max size of graph*/
        Graph(int max){
            this->neigh.resize(max);
        }
        /*@brief inserts node u connected to node v
          @param u first node, must be positive
          @param v second node, must be positive*/
        void insert(int u, int v){
            resize(max(u,v));
            neigh[u].push_back(v);
            neigh[v].push_back(u);
        }
        /*@brief returns max size of graph
          @returns integer of max size*/
        int size(){
            return neigh.size();
        }
        /*@brief returns neighbors of node u
          @param u neighbors of this node
          @returns std::vector<int> that contains the neighbors of u*/
        vector<int>& neighbors(int u){
            return neigh[u];
        }

        /*@brief calculates shortest distance between two nodes via bfs
          @param u first node
          @param v second node
          @returns integer of shortest path distance between both nodes or -1 if not found
          @throws out_of_range if an unreachable node (less than 0 or greater or equal to graph.size()) is introduced
          @note Since the graph is undirected, the order of u and v does not matter*/
        long long distance(int u, int v){
            if(u == v){
                return 0;
            }
            if(u < 0 ||  u >= size() || v < 0 || v>= size()){
                throw out_of_range("Introduced unreachable node");
            }
            
            vector<long long> distance(size(),-1);
            queue<int> Q;
            
            Q.push(u);
            distance[u] = 0;

            while(!Q.empty()){
                int node = Q.front();
                Q.pop();
                for(int i = 0; i < neigh[node].size(); i++){
                    int neighbor = neigh[node][i];
                    if(distance[neighbor] == -1){
                        distance[neighbor] = distance[node]+1;
                        if(neighbor == v){
                            return distance[neighbor];
                        }
                        Q.push(neighbor);
                    }
                }
            }
            return -1;
        }
        /*@brief calculates sum of shortest distances from node x to all other nodes
          @param x starting node
          @returns long long sum of shortest distances from x to all nodes
          @throws out_of_range if x is unreachable (less than 0 or greater or equal to graph.size())*/
        long long totalDistance(int x){
            if(x < 0 || x >= size()){
                throw out_of_range("Introduced unreachable node");
            }

            vector<int> distance(size(),-1);
            queue<int> Q;
            
            Q.push(x);
            distance[x] = 0;
            long long sum = 0;

            while(!Q.empty()){
                int node = Q.front();
                Q.pop();
                for(int i = 0; i < neigh[node].size(); i++){
                    int neighbor = neigh[node][i];
                    if(distance[neighbor] == -1){
                        distance[neighbor] = distance[node]+1;
                        sum += distance[neighbor];
                        Q.push(neighbor);
                    }
                }
            }
            return sum;
        }

        /*@brief finds most central node in graph
          @returns id of most central node*/
        int findCenter(){
            int center = 0;
            long long min = numeric_limits<long long>::max()/2;

            for(int i = 0; i < size(); i++){
                if(!neigh[i].empty()){
                    long long sum = totalDistance(i);
                    if(sum < min){
                        min = sum;
                        center = i;
                    }
                }
            }
            return center;
        }

};

#endif