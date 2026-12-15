#include<stdio.h>

void heapify(int a[],int n,int i){
    int largest=i;
    int left=2*i+1;
    int right=2*i+2;

    if(left<n && a[left]>a[largest]){
        largest=left;
    }

    if(right<n && a[right]>a[largest]){
        largest=right;
    }

    if(largest!=i){
        int temp=a[i];
        a[i]=a[largest];
        a[largest]=temp;

        heapify(a,n,largest);
    }
}

void heapSort(int a[],int n){

    // Build Max Heap
    for(int i=n/2-1;i>=0;i--){
        heapify(a,n,i);
    }

    // Sorting
    for(int i=n-1;i>0;i--){
        int temp=a[0];
        a[0]=a[i];
        a[i]=temp;

        heapify(a,i,0);
    }
}

int main(){

    int a[]={5,2,3,4,6,7,8,9};
    int n=8;

    heapSort(a,n);

    printf("Sorted Array: ");

    for(int i=0;i<n;i++){
        printf("%d ",a[i]);
    }

    return 0;
}
