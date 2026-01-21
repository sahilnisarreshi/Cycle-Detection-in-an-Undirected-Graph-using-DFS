#include<bits/stdc++.h>
using namespace std;
vector<list<int>> graph;
int v ; // no of vertices
void add_edge(int src,int dest,bool bi_dir = true){
    graph[src].push_back(dest); 
    if(bi_dir){
        graph[dest].push_back(src);
    }
}
void display(){
    for(int i=0;i<graph.size();i++){
        cout<<i<<" -> ";
        for(auto el : graph[i]){
            cout<<el<<" , ";
        } 
        cout<<endl;
    }
}
bool dfs(int src,int parent,unordered_set<int>& vis){
    vis.insert(src);
    for(auto neighbour:graph[src]){
        if(vis.count(neighbour) && neighbour != parent){ // visited hn but parent nhi hn
        //cycle detected
            return true;
        }
        if(! vis.count(neighbour)){
            dfs(neighbour,src,vis);
        }
    }
    return false;
}
bool has_cycle(){
    unordered_set<int> vis;
    bool result = false;
    for(int i = 0;i<v;i++){
        if(!vis.count(i)){
            result = dfs(i,-1,vis);
            if(result == true) return true;
        }
    }
    return false;
}
int main(){
    cout<<"no of vertices";
    cin>> v;
    graph.resize(v,list<int> ()); //Creates a vector of v(no of vertices) empty lists
    //initial graph stage = { {}, {}, {}, {}, {}, {}, {} }
    cout<<"no of edges";
    int e;
    cin>> e;
    while(e--){
        int src,dest;
        cin>>src>>dest;
        add_edge(src,dest); // unweighted undirected graph
        //add_edge(src,dest,false); // unweighted directed graph
    }
    //display();
    bool b = has_cycle();
    cout<<b<<endl;
}