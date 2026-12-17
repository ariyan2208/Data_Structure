#include<stdio.h>
int main(){
int a[]={1,2,4,5,7,8,9},n=7;
int mid,low=0,high=n-1;
int found=0;
int target;
printf("Enter target: ");
scanf("%d",&target);

while(low<=high){
    mid=(low+high)/2;
    if(a[mid]==target){
        found=1;
        break;
    }
    else if (a[mid]<target){
        low=mid+1;
    }
    else{
        high=mid-1;
    }
}
if(found){
    printf("Data Found at %d index",mid);
}
else{
    printf("Data not found");
}
   return 0;
}
