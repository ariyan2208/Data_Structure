#include<stdio.h>
int main(){
int a[]={1,3,2,4,5,2,3,2},n=8;
int i,key;
int count=0;
//int found=0;

printf("Enter key: ");
scanf("%d",&key);

for(i=0;i<n;i++){
if(a[i]==key){
count++;
}

//ount++;
}

printf("%d Found %d times",key,count);

for(int i=1;i<count;i++){
printf("\n Index %d ",a[i]);
}


return 0;
}
