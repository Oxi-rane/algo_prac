#include <iostream>
using namespace std;

void swap (int arr[],int a, int b){
    int temp=arr[a];
    arr[a]=arr[b];
    arr[b]=temp;

}
int partition(int arr[], int l, int r,int &comparisons) {
    int pivot = arr[r];
    int i = l - 1;

    for(int j = l; j < r; j++) {
        comparisons++;
        if(arr[j] < pivot) {
            i++;
            swap(arr, i, j);
        }
    }

    swap(arr, i+1, r);
    return i+1;
}
int quicksort(int arr[],int l,int r){
    int comparisons=0;
    if(l<r){
        int pi=partition(arr,l,r,comparisons);
        int lc=quicksort(arr,l,pi-1);
        int rc=quicksort(arr,pi+1,r);
        comparisons+=lc+rc;

    }
    return comparisons;
    
}
int main(){
    
    int arr[10]={8,3,6,2,9,1,0,2,1,5};

    int c=quicksort(arr,0,10);
    
    for (int i=0;i<10;i++){
        cout<<arr[i]<<' ';
    }
    cout<<endl;
    cout<<"Comp:"<<c<<endl;
    return 0;

}