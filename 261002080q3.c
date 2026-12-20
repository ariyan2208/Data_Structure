#include<stdio.h>
#include<stdlib.h>

struct node{
int data;
struct node* left;
struct node* right;

};

struct node* insert(struct node* root,int val){
if(root==NULL){
struct node* newnode=(struct node*)malloc(sizeof(struct node));
root->data=val;
root->left=NULL;
root->right=NULL;
return 0;
}
if (val<root->data){
root->left=insert(root->left,val);
}
else{
root->right=insert(root->right,val);
}
return root;
}

void preorder(struct node* root){

//int temp=root;
printf("%d ",root->data);
preorder(root->left);
preorder(root->right);


}

/*void max(struct node* root){
struct node* temp=root;
while(temp->right!=NULL){
temp=temp->right;
}
//return root;
}*/

int main(){
struct node* root=NULL;

root=insert(root,50);
root=insert(root,30);
root=insert(root,80);
root=insert(root,70);
root=insert(root,20);
root=insert(root,40);
root=insert(root,60);
root=insert(root,10);

preorder(root);

//printf("Maximum Element: %d ",max(root));





return 0;
}
