#include <vector>
#include <iostream>
#include <map>

#define TRUE (1)
#define FALSE (0)

using namespace std;

map<int, vector<int>> grafo = {};

int main(){
    int vert, arc, u, v, w;
    map<int, bool> vertices = {};
    
    cin >> vert;
    cin >> arc;
    
    for(int i=0; i<arc; i++){
        cin >> u >> v >> w;

        vertices.insert({u, true});

        if(grafo.find(u) != grafo.end()){
            grafo.insert({u, {}});
            grafo[u].push_back({v, w});
        }else{
            grafo[u].push_back({v, w});
        }

        if(grafo.find(v) != grafo.end()){
            grafo.insert({v, {}});
            vector<int> x = {u, w};
            grafo[v] = x;
        }else{
            grafo[v].push_back({u, w});
        }
    }

    

    return 0;
}