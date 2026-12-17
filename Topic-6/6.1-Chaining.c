#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

struct Node {
    int data;
    struct Node* next;
};

struct Node* table[SIZE];

int hash(int key) {
    return key % SIZE;
}

void insert(int key) {
    int idx = hash(key);
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = key;
    n->next = table[idx];
    table[idx] = n;
    printf("%d inserted at %d\n", key, idx);
}

void search(int key) {
    int idx = hash(key);
    struct Node* temp = table[idx];
    while (temp) {
        if (temp->data == key) {
            printf("%d Found at index %d\n", key, idx);
            return;
        }
        temp = temp->next;
    }
    printf("%d Not Found\n", key);
}

void display() {
    printf("\nHash Table (Chaining):\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d -> ", i);
        struct Node* temp = table[i];
        while (temp) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

int main() {
    for (int i = 0; i < SIZE; i++) table[i] = NULL;
    int ch, key;
    while (1) {
        printf("\n1.Insert 2.Search 3.Display 4.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) { printf("Enter key: "); scanf("%d", &key); insert(key); }
        else if (ch == 2) { printf("Enter key: "); scanf("%d", &key); search(key); }
        else if (ch == 3) display();
        else break;
    }
    return 0;
}
