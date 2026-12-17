#include<stdio.h>
int main(){
int a[]={1,2,4,5,7,8,9},n=7;
int found=0;
int i,target;
printf("Enter target: ");
scanf("%d",&target);

for(i=0;i<n;i++){
    if(a[i]==target){
        found=1;
        break;
    }
}

if(found){
    printf("Data Found at %d index",i);
}
else{
    printf("Data not found");
}
   return 0;
}
