#include <iostream>
using namespace std;

void countsort(int arr[],int n){
    int mv=arr[0];
    for (int i=1;i<n;i++){
        if(arr[i]>mv)
            mv=arr[i];

    }
    int count[mv+1]={0};
    for (int i=0;i<n;i++){
        count[arr[i]]++;
    }
    for (int i=1;i<=mv;i++){
        count[i]+=count[i-1];
    }
    int output[n];
    for (int i=n-1;i>=0;i--){
        output[count[arr[i]]-1]=arr[i];
        count[arr[i]]--;
    }
    for (int i=0;i<n;i++){
        arr[i]=output[i];
    }
}
int main(){
    
    int arr[6]={8,3,6,2,9,1};

    countsort(arr,6);
    
    for (int i=0;i<6;i++){
        cout<<arr[i]<<' ';
    }

    return 0;

}