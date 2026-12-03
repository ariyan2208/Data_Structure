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
    int sum=0;
    int odd=0,even=0;
    if(top==-1){
        printf("Stack is Empty!!");
        return;
    }
    else{
        printf("Display all value: ");
        for(i=0;i<=top;i++){
            printf("%d ", stack[i]);
            sum+=stack[i];
            if(stack[i]%2==0){
                even++;
            }
            else{
                odd++;
            }
        }
            printf("\nSum of all Element: %d\n",sum);
            printf("Even Element= %d\n",even);
            printf("odd Element= %d\n",odd);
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
