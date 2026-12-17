#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread; // 1 = thread, 0 = child
};

struct Node* newNode(int x) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x;
    n->left = n->right = NULL;
    n->lthread = n->rthread = 1;
    return n;
}

// Insert in Inorder Threaded BST
struct Node* insert(struct Node* root, int x) {
    struct Node* curr = root;
    struct Node* parent = NULL;

    while (curr != NULL) {
        if (x == curr->data) {
            printf("Duplicate %d not allowed\n", x);
            return root;
        }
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
    if (parent == NULL) {
        root = n;
    } else if (x < parent->data) {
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

int main() {
    struct Node* root = NULL;
    int n, x;
    printf("How many nodes? ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &x);
        root = insert(root, x);
    }
    printf("Insertion done.\n");
    return 0;
}
