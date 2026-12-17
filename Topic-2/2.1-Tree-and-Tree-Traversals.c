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

// Build tree from array: -1 = NULL, level order input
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

void inorderIter(struct Node* root) {
    struct Node* st[MAX]; int top = -1;
    struct Node* curr = root;
    printf("Inorder: ");
    while (curr || top != -1) {
        while (curr) { st[++top] = curr; curr = curr->left; }
        curr = st[top--];
        printf("%d ", curr->data);
        curr = curr->right;
    }
    printf("\n");
}

void preorderIter(struct Node* root) {
    if (!root) return;
    struct Node* st[MAX]; int top = -1;
    st[++top] = root;
    printf("Preorder: ");
    while (top != -1) {
        struct Node* n = st[top--];
        printf("%d ", n->data);
        if (n->right) st[++top] = n->right;
        if (n->left) st[++top] = n->left;
    }
    printf("\n");
}

void postorderIter(struct Node* root) {
    if (!root) return;
    struct Node* st1[MAX], *st2[MAX];
    int t1 = -1, t2 = -1;
    st1[++t1] = root;
    while (t1 != -1) {
        struct Node* n = st1[t1--];
        st2[++t2] = n;
        if (n->left) st1[++t1] = n->left;
        if (n->right) st1[++t1] = n->right;
    }
    printf("Postorder: ");
    while (t2 != -1) printf("%d ", st2[t2--]->data);
    printf("\n");
}

int main() {
    struct Node* root = build();
    inorderIter(root);
    preorderIter(root);
    postorderIter(root);
    return 0;
}
