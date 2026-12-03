#include<stdio.h>
#include<stdlib.h>
#define size 5

int stack[size],top=-1;

void push(){
int val;
printf("Enter a value for Push: ");
scanf("%d",&val);
if(top>=size-1){
    printf("Stack is Full");
    return;
}
top++;
stack[top]=val;
printf("Inserted value %d Successfully.",stack[top]);
}

void pop(){
if(top==-1){
    printf("Stack is Empty!!");
    return;
}
printf("Deleted value %d",stack[top]);
top--;
}

void display(){
    int i;
    if(top==-1){
        printf("Stack is Empty!!");
        return;
    }
    else{
        printf("Display alll value: ");
        for(i=0;i<=top;i++){
            printf("%d-",stack[i]);
        }
    }
}

int main(){
int n;
while(1){
    printf("\n====Stack====\n1.Push\n2.Pop\n3.Display\n0.Exit!!\n");
    printf("Enter your choice:");
    scanf("%d",&n);

    switch(n){
        case 1: push(); break;
        case 2: pop(); break;
        case 3: display(); break;
        case 0: return 0;
        default: printf("Invalid Choice!!");
    }
}
    return 0;
}
