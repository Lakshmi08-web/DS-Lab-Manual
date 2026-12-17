#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node* newNode(int x) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x;
    n->left = n->right = NULL;
    n->lthread = n->rthread = 1;
    return n;
}

struct Node* insert(struct Node* root, int x) {
    struct Node* curr = root;
    struct Node* parent = NULL;
    while (curr != NULL) {
        if (x == curr->data) return root;
        parent = curr;
        if (x < curr->data) {
            if (curr->lthread == 0) curr = curr->left;
            else break;
        } else {
            if (curr->rthread == 0) curr = curr->right;
            else break;
        }
    }
    struct Node* n = newNode(x);
    if (parent == NULL) root = n;
    else if (x < parent->data) {
        n->left = parent->left;
        n->right = parent;
        parent->lthread = 0;
        parent->left = n;
    } else {
        n->left = parent;
        n->right = parent->right;
        parent->rthread = 0;
        parent->right = n;
    }
    return root;
}

// Leftmost node
struct Node* leftmost(struct Node* n) {
    if (n == NULL) return NULL;
    while (n->lthread == 0) n = n->left;
    return n;
}

// Inorder using threads - NO recursion, NO stack
void inorderThreaded(struct Node* root) {
    struct Node* curr = leftmost(root);
    printf("Inorder: ");
    while (curr != NULL) {
        printf("%d ", curr->data);
        if (curr->rthread == 1)
            curr = curr->right; // follow thread to successor
        else
            curr = leftmost(curr->right);
    }
    printf("\n");
}

int main() {
    struct Node* root = NULL;
    int arr[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) root = insert(root, arr[i]);
    inorderThreaded(root);
    return 0;
}
