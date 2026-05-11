#include <iostream>
using namespace std;
int max(int a,int b){
    if (a>b)
        return a;
    else
         return b;
}
int main(){
    int P[5]={0,1,2,5,6};
    int W[5]={0,2,3,4,5};
    int m=8;
    int n=4;
    int K[5][9];
    for (int i=0;i<=n;i++){
        for (int j=0;j<=m;j++){
            if (i==0|| j==0){
                K[i][j]=0;
            }
            else if(j>=W[i]){
                K[i][j]=max(K[i-1][j],P[i]+K[i-1][j-W[i]]);
      
            }
            else{
                K[i][j]=K[i-1][j];
            }
        }   
    }
    cout<<"MAx Profit="<<K[n][m]<<endl;

    int i=n,j=m;
    while (i>0 && j>0){
        if (K[i][j]==K[i-1][j]){
            cout<<i<<"- 0"<<endl;
        }
        else {
            cout<<i<<"- 1"<<endl;
            j-=W[j];
        }
        i--;

    }

    return 0;
}