#pragma once

#include <map>
#include<utility>
#include <string>
#include <set>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// Edugator problem 13.9 for help
struct Edge {
    int src;
    int dest;
    int weight;
    bool open; // additional validation

    Edge(int _src, int _dest, int _weight) {
        src = _src;
        dest = _dest;
        weight = _weight;
        open = true;
    }
};

class Graph {

    private:
        
        int numVerticies = 0;
        vector<vector<Edge>> adjlist;

        // helper function
        Edge* findEdge(int src, int dest) {

            if  (src >= numVerticies) { 
                return nullptr;
            }
            
            // Goes through each outthrough from that edge
            for (Edge &e : adjlist[src]) {

                if(e.dest == dest){
                    return &e;
                }
            }

            return nullptr;
        }



    public:


        Graph () {}

        Graph (const vector<Edge>& edges, int vertices) {
            numVerticies = vertices;
            adjlist.resize(vertices);

            for (auto &edge : edges) {

                adjlist[edge.src].push_back(Edge(edge.src, edge.dest, edge.weight));
                adjlist[edge.dest].push_back(Edge(edge.dest, edge.src, edge.weight));
            }
        }

        void addEdge(int src, int dest, int weight) {

            int high = max(src, dest);
            if (high >= numVerticies) {
                numVerticies = high + 5;
                adjlist.resize(numVerticies);
            }

            // remeber to add both ways
            adjlist[src].push_back(Edge(src, dest, weight));
            adjlist[dest].push_back(Edge(dest, src, weight));
        }
    
        // following functions are helper functions that are called in the functions.cpp 
        bool hasNode(int node) {

            if (adjlist[node].empty()){
                return false;
            } else {
                return true;
            }
        }
        
        // changes both sides of the edges to closed or open
        // Also a helper function
        void toggleEdge(int u, int v) {
            
            Edge* toDestination = findEdge(u, v);
            Edge* fromDestination = findEdge(v, u);

            if (toDestination) {
                toDestination->open = !toDestination->open;
            }
            if (fromDestination) {
                fromDestination->open = !fromDestination->open;
            }
        }

        string edgeStatus(int u, int v) {

            Edge* val = findEdge(u, v);

            // There is a third destinction where we report DNE
            if (!val) {

                return "DNE";
            }

            if (val->open) {
                
                return "open";
            } else {

                return "closed";
            }
        }

        // Basic BFS algorithm 
        // PPT 8A - page 69
        bool isConnected(int start, int end) {

            set<int> visited;
            queue<int> q;

            q.push(start);
            visited.insert(start);

            while(!q.empty()) {

                int u = q.front();
                q.pop();

                if (u == end){
                    return true;
                }
                vector<Edge> neighbors = adjlist[u];
                for (Edge next : neighbors) {

                    if (next.open && !visited.count(next.dest)) {
                        visited.insert(next.dest);
                        q.push(next.dest);
                    }
                }

            }
            return false;
        }

        // Next two algorithms are cited off of PPT 8b

        // basically the dijakstra's algorithm 
        map<int, int> shortestEdges(int start, map<int, int> &parent) {
            
            map<int, int> dist;

            vector<int> d(numVerticies, -1);
            vector<int> p(numVerticies, -1);
            set<pair<int, int>> pq;

            d[start] = 0;
            pq.insert({0, start});

            while (!pq.empty()) {
                int u = pq.begin() -> second;
                pq.erase(pq.begin());

                for (Edge &e : adjlist[u]) {
                    if (!e.open) {
                        continue;
                    }

                    int v = e.dest;
                    int w = e.weight;
                    if (d[v] == -1 || d[u] + w < d[v]) {
                        pq.erase({d[v], v});
                        d[v] = d[u] + w;
                        p[v] = u;
                        pq.insert({d[v], v});
                    }
                }
            }

            for (int v = 0; v < numVerticies; v++) {
                if (d[v] != -1 ) {
                    dist[v] = d[v];
                    if (v != start) {
                        parent[v] = p[v];
                    }
                }
            }
            return dist;
        }


        // This is prim's algorithm to find mst;
        int studentZone(const set<int> &nodes) {

            if(nodes.empty()) {
                return 0;
            }

            set<int> t;
            t.insert(*nodes.begin());
            int total = 0;

            for (int j = 1; j < nodes.size(); j++){

                int highest = -1 ;
                int highestNode = -1 ;

                for (int u : t) {
                    for (Edge &e : adjlist[u]) {
                        int v = e.dest;
                        if (e.open && nodes.count(v) && !t.count(v)) {
                            if(highest == -1 || e.weight < highest) {
                                highest = e.weight;
                                highestNode = v;
                            }
                        }
                    }
                }

                if (highest ==  -1){
                    break;
                }

                total += highest;
                t.insert(highestNode);
            }

            return total;
        }
};