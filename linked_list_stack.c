#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node* next;
};

struct node *top=NULL;

void push(){
    int val;
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    if(newnode==NULL){
        printf("List Full");
    }
    printf("Enter value: ");
    scanf("%d",&val);

    newnode->data=val;
    newnode->next=top;
    top=newnode;
    printf("%d pushed into the stack",val);
}

void pop(){
if(top==NULL){
    printf("List is Empty");
    return;
}
struct node*temp=top;
printf("Poped element %d",top->data);
top=top->next;
free(temp);

}

void display(){
    if(top==NULL){
    printf("List is Empty");
    return;
    }
    struct node *temp=top;
    printf("Stack Elements:\n");
    while(temp!=NULL){
        printf("%d\n",temp->data);
         temp=temp->next;
    }


}


int main(){
    int n;
    while(1){
        printf("\n===Linked list & Stack===\n1.Push\n2.Pop.\n3.Display\n0.Exit!!\n");
        printf("Enter Your Choice: ");
        scanf("%d",&n);
    
    switch(n){
        case 1: push(); break;
        case 2: pop(); break;
        case 3: display(); break;
        case 0: return 0;
        default: printf("Invalid choice!!");
    }
    }
    return 0;
}
