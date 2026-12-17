#include <stdio.h>
#define SIZE 10
#define EMPTY -1

int table[SIZE];

int hash(int key) {
    return key % SIZE;
}

void init() {
    for (int i = 0; i < SIZE; i++) table[i] = EMPTY;
}

void insert(int key) {
    int idx = hash(key);
    int start = idx;
    while (table[idx] != EMPTY) {
        if (table[idx] == key) { printf("Duplicate\n"); return; }
        idx = (idx + 1) % SIZE;
        if (idx == start) { printf("Table Full\n"); return; }
    }
    table[idx] = key;
    printf("%d inserted at %d\n", key, idx);
}

void search(int key) {
    int idx = hash(key);
    int start = idx;
    while (table[idx] != EMPTY) {
        if (table[idx] == key) {
            printf("%d Found at %d\n", key, idx);
            return;
        }
        idx = (idx + 1) % SIZE;
        if (idx == start) break;
    }
    printf("%d Not Found\n", key);
}

void display() {
    printf("\nHash Table (Linear Probing):\n");
    for (int i = 0; i < SIZE; i++) {
        if (table[i] == EMPTY) printf("%d -> EMPTY\n", i);
        else printf("%d -> %d\n", i, table[i]);
    }
}

int main() {
    init();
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
