#include <iostream>
using namespace std;



int insertionsort(int arr[],int n){
    int count=0;
    for (int i=1;i<n;i++){
        int key=arr[i];

        int j=i-1;
        while(j>=0){
            count++;
            if(arr[j]>key){
                arr[j+1]=arr[j];
                j--;
            }
            else 
                break;
        }
        arr[j+1]=key;   
    }
    return count;
}
int main(){
    int arr[6]={4,2,7,1,8,9};
    int c=insertionsort(arr,6);
    cout<<"[";
    for (int i=0;i<6;i++){
        cout<<arr[i]<<" ";
    }
    cout<<"]"<<endl;

    return 0;
}