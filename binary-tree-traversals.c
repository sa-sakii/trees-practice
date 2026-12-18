#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void inorderIterative(struct Node* root) {
    struct Node* stack[MAX];
    int top = -1; 
    struct Node* curr = root;
    
    while (curr != NULL || top != -1) {
        while (curr != NULL) {
            stack[++top] = curr;
            curr = curr->left;
        }
        
        curr = stack[top--];
        printf("%d ", curr->data);
        curr = curr->right;
    }
}

void preorderIterative(struct Node* root) {
    if (root == NULL) return;
    
    struct Node* stack[MAX];
    int top = -1;
    stack[++top] = root;
    
    while (top != -1) {
        struct Node* curr = stack[top--];
        printf("%d ", curr->data);
        
        if (curr->right != NULL) {
            stack[++top] = curr->right;
        }
        
        if (curr->left != NULL) {
            stack[++top] = curr->left;
        }
    }
}

void postorderIterative(struct Node* root) {
    if (root == NULL) return;
    
    struct Node* stack1[MAX];
    struct Node* stack2[MAX];
    int top1 = -1, top2 = -1;
    
    stack1[++top1] = root;
    
    while (top1 != -1) {
        struct Node* curr = stack1[top1--];
        stack2[++top2] = curr;
        
        if (curr->left != NULL) {
            stack1[++top1] = curr->left;
        }
        
        if (curr->right != NULL) {
            stack1[++top1] = curr->right;
        }
    }
    
    while (top2 != -1) {
        printf("%d ", stack2[top2--]->data);
    }
}

int main()
{
    struct Node* root = createNode(50);
    root->left = createNode(30);
    root->right = createNode(70);
    root->left->left = createNode(20);
    root->left->right = createNode(40);

    printf("Inorder:   ");
    inorderIterative(root);
    printf("\n");

    printf("Preorder:  ");
    preorderIterative(root);
    printf("\n");

    printf("Postorder: ");
    postorderIterative(root);
    printf("\n");

    return 0;
}
