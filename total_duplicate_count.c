#include<stdio.h>
int main(){
int a[]={1,3,2,3,6,6,1,3,2},n=9,count=0;

for(int i=0;i<n;i++){
    int dup=0;
    for(int j=0;j<i;j++){
        if(a[i]==a[j]){
            dup=1;
            break;
        }
    }

    if(dup==0){
        for(int j=i+1;j<n;j++){
            if(a[i]==a[j]){
                count++;
                break;
            }
        }
    } 
}
printf("Total duplicate number: %d",count);
return 0;
}
