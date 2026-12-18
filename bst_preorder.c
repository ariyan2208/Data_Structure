#include<stdio.h>
#include<stdlib.h>

struct node{
    int data ;
    struct node *left;
    struct node * right;
};
struct node *insert(struct node* root,int val){
if(root==NULL){
struct node* newnode=(struct node*)malloc(sizeof(struct node));

    newnode->data=val;
    newnode->left=NULL;
    newnode->right=NULL;
    return newnode;
}
if(val<root->data){
    root->left=insert(root->left,val);
}
else{
    root->right=insert(root->right,val);
}
return root;
}

void preorder(struct node *root){
    if(root!=NULL){
     printf("%d ",root->data);
     preorder(root->left);
     preorder(root->right);
    }
}

int main(){
struct node* root=NULL;
root=insert(root,50);
root=insert(root,89);
root=insert(root,33);
root=insert(root,50);

preorder(root);


    return 0;
}
