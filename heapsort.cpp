#include <iostream>
using namespace std;


void swap(int arr[],int a,int b){
    int temp=arr[a];
    arr[a]=arr[b];
    arr[b]=temp;
}

void heapify(int arr[],int n, int i){
    int largest=i;
    int lc=2*i+1;
    int rc=2*i+2;
    if (lc<n){
        if (arr[lc]>arr[largest])
            largest=lc;

    }
    if (rc<n){
        if (arr[rc]>arr[largest])
            largest=rc;
        
    }
    if (largest!=i){
        swap(arr,i,largest);
        heapify(arr,n,largest);
    }

}
void heapsort(int arr[], int n){
    for (int i=n/2-1;i>=0;i--){
        heapify(arr,n,i);
    }
    for (int i=n-1;i>0;i--){
        swap(arr,0,i);
        heapify(arr,i,0);

    }
}
int main(){
    
    int arr[6]={8,3,6,2,9,1};

    heapsort(arr,6);
    
    for (int i=0;i<6;i++){
        cout<<arr[i]<<' ';
    }
    cout<<endl;
    return 0;

}