#include<iostream>
#include<omp.h>
#include<queue>
#include<vector>
using namespace std;

void addEdge(vector<vector<int>> &graph,int u,int v){
    graph[u].push_back(v);
    graph[v].push_back(u);
}

void ParallelBFS(vector<vector<int>> &graph, int start){
    int n=graph.size();
    vector<bool> visited(n,false);
    queue<int> q;
    q.push(start);
    visited[start]=true;

    while(!q.empty()){
        int s=q.size();
        vector<int> currLevel;

        for(int i=0;i<s;i++){
            int node=q.front();
            cout<<node<<" ";
            q.pop();
            currLevel.push_back(node);
        }

        #pragma omp parallel for 
        for(int i=0;i<currLevel.size();i++){
            int node=currLevel[i];
            for(int neighbor:graph[node]){
                if(!visited[neighbor]){
                    #pragma omp critical
                    {
                        if(!visited[neighbor]){
                            visited[neighbor]=true;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
    }
    cout<<endl;
}
int main(){
    int n=6;
    vector<vector<int>> graph(n);
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 5);

    double start= omp_get_wtime();
    ParallelBFS(graph,0);
    double end=omp_get_wtime();

    cout<<end-start;

    return 0;
}