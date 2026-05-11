#include <iostream>

#include <climits>
using namespace std;

int minkey(int dist[],bool visited[],int v){
    int min_val=INT_MAX, min_index;
    for (int i=0;i<v;i++){
        if (!visited[i] && dist[i]<min_val){
            min_val=dist[i];
            min_index=i;
        }
    }
    return min_index;
}
void prim(int **gr,int v){
    int *dist=new int[v];
    bool *visited=new bool[v];
    int *parent=new int[v];
    for(int i=0;i<v;i++){
        dist[i]=INT_MAX;
        visited[i]=false;
    }
    dist[0]=0;
    parent[0]=-1;
    for (int i=0;i<v-1;i++){
        int u=minkey(dist,visited,v);
        visited[u]=true;
        
        for (int j=0;j<v;j++){
        if (gr[u][j] && !visited[j] && gr[u][j]<dist[j]){
            dist[j]=gr[u][j];
            parent[j]=u;
            }
        }    
    }
    cout<<"Edge\t\tWeight"<<endl;
    for (int i=1;i<v;i++){
        cout<<parent[i]<<"-"<<i<<"\t\t"<<gr[i][parent[i]]<<endl;
    }

    
}
int main(){
    int **gr = new int*[5];
    for (int i = 0; i < 5; i++)
        gr[i] = new int[5];

    // example graph
    int temp[5][5] = {
        {0,2,0,6,0},
        {2,0,3,8,5},
        {0,3,0,0,7},
        {6,8,0,0,9},
        {0,5,7,9,0}
    };

    // copy temp to dynamic array
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            gr[i][j] = temp[i][j];
    prim(gr,5);
    return 0;
}
