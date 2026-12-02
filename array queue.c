#include<stdio.h>
#include<stdlib.h>
#define size 5

int q[size],rear=-1,front=-1;

void enque(){
    int val;
    printf("Enter a value for enque: ");
    scanf("%d",&val);

    if(rear==size-1){
        printf("Queue is Full");
        return;
    }
    else if(rear==-1){
        rear=0;front=0;
        q[rear]=val;
        printf("inserted value %d",q[rear]);
    }
    else {
        rear++;
        q[rear]=val;
        printf("inserted value: %d",q[rear]);
    }
}

void deque(){
if(front==-1){
    printf("Queue is Empty!!");
    return;
}
else if(front==rear){
    printf("Deque value %d",q[front]);
    front=-1;rear=-1;
}
else{
    printf("Deque value %d",q[front]);
    front++;
}

}

void display(){
int i;

if(front==-1){
    printf("Queue is Empty!!");
}
else{
printf("All Elements: ");
for(i=front;i<=rear;i++){
    printf("%d ",q[i]);
}
}
}

int main(){
int n;
while(1){
    printf("\n===Queue===\n");
    printf("1.Enque\n2.Deque\n3.Display\n0.Exit!!\n");
    printf("Enter your choice:");
    scanf("%d",&n);

    switch(n){
    case 1: enque(); break;
    case 2: deque(); break;
    case 3: display(); break;
    case 0: return 0;
    default : printf("Invalid choice!!");
    }
}

    return 0;
}
