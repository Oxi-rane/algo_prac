#include <iostream>
using namespace std;


int merge(int arr[],int l,int mid, int r){
    int comparisons=0;
    int ll=mid-l+1;
    int rl=r-mid;
    int L[ll],R[rl];
    for (int i=0;i<ll;i++){
        L[i]=arr[l+i];
    }
    for (int j=0;j<rl;j++){
        R[j]=arr[mid+1+j];
    }
    int i=0,j=0,k=l;
    while(i<ll && j<rl){
        comparisons++;
        if(L[i]<R[j])
            arr[k++]=L[i++];
        else
            arr[k++]=R[j++];
    }
     while(i<ll)
        arr[k++]=L[i++];
    while(j<rl)
        arr[k++]=R[j++];
    return comparisons;
}

int mergesort(int arr[],int l,int r){
    int comparisons=0;
    if (l<r){
        int mid=(r+l)/2;
        int lc=mergesort(arr,l,mid);
        int rc=mergesort(arr,mid+1,r);
        comparisons+=merge(arr,l,mid,r);
        comparisons+=lc+rc;
    }
    return comparisons;
}

int main(){
    int arr[6]={1,5,2,8,4,8};
    int c=mergesort(arr,0,5);
    for (int i=0;i<6;i++){
        cout<<arr[i]<<' ';
    }
    cout<<endl;
       cout<<"comp:"<<c; 
   
    return 0;
}