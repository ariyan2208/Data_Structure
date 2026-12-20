#include<stdio.h>

//int top==-1;
void push(int a[]){
int top=-1;
int n=5;
if(top==n-1){
printf("Stack Full");
}
else{
top++;
}
}

void display(int a[],int n){
int i;

for(int i=top;i>=0;i--){
printf("%d ",a[i]);
}

}

void enq(int q[],int n){
int front=-1,rear=0;
if(int i=rear;i<n;i++){
scanf("%d",&q[i]);
}

}
void qdisplay(int q[]){
for(int i=0; i<n;i++){
printf("%d ",a[i]);
}
}

int main(){
int top=-1;

push(101);
push(102);
push(103);
push(104);
push(105);

int q[],m;
scanf("%d ",&m);
for(int i=0;i<m;i++){
scanf("%d",q[i]);
}
enq(q,m);

qdisplay(q);


return 0;
}
