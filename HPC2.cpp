#include <iostream>
#include <vector>
#include <omp.h>
using namespace std;

void addEdge(vector<vector<int>> &graph,int u,int v){
    graph[u].push_back(v);
    graph[v].push_back(u);
}
void ParallelDFSUtil(vector<vector<int>> &graph,vector<bool> &visited, int node){
    bool flag=false;

    #pragma omp critical
    {
        if(!visited[node]){
            visited[node]=true;
            flag=true;
            cout<<node<<" ";
        }
    } 
    if(!flag) return;
    for(int neighbor:graph[node]){
        if(!visited[neighbor]){
            #pragma omp task
            ParallelDFSUtil(graph,visited,neighbor);
        }
    }
}
void ParallelDFS(vector<vector<int>> &graph, int start){
    int n=graph.size();
    vector<bool> visited(n,false);

    #pragma omp parallel
    {
        #pragma omp single
        ParallelDFSUtil(graph,visited,start);
    }
}
int main(){
    int n=6;
    vector<vector<int>> graph(n);
    addEdge(graph,0,1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 5);

    double start=omp_get_wtime();
    ParallelDFS(graph,0);
    double end=omp_get_wtime();
    cout<<end-start<<"\n";
    return 0;
}