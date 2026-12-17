#include <stdio.h>
#include <stdlib.h>
#define MAX 100

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* newNode(int x) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x; n->left = n->right = NULL;
    return n;
}

struct Node* build() {
    int x; printf("Enter root (-1 for NULL): ");
    scanf("%d", &x);
    if (x == -1) return NULL;
    struct Node* root = newNode(x);
    printf("Enter left of %d: ", x);
    root->left = build();
    printf("Enter right of %d: ", x);
    root->right = build();
    return root;
}

void levelOrder(struct Node* root) {
    if (!root) return;
    struct Node* q[MAX]; int f = 0, r = 0;
    q[r++] = root;
    printf("Level Order: ");
    while (f < r) {
        struct Node* n = q[f++];
        printf("%d ", n->data);
        if (n->left) q[r++] = n->left;
        if (n->right) q[r++] = n->right;
    }
    printf("\n");
}

int height(struct Node* root) {
    if (!root) return 0;
    int lh = height(root->left);
    int rh = height(root->right);
    return (lh > rh ? lh : rh) + 1;
}

int main() {
    struct Node* root = build();
    levelOrder(root);
    printf("Height: %d\n", height(root));
    return 0;
}
