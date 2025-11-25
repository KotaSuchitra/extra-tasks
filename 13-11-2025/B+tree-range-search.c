#include <stdio.h>
#include <stdlib.h>

#define ORDER 3  


// Node Structure

typedef struct BPTreeNode {
    int keys[ORDER];
    struct BPTreeNode *children[ORDER + 1];
    int isLeaf;
    int keyCount;
    struct BPTreeNode *next;   
} BPTreeNode;

// Create Node

BPTreeNode* createNode(int isLeaf) {
    BPTreeNode *node = (BPTreeNode*)malloc(sizeof(BPTreeNode));
    node->isLeaf = isLeaf;
    node->keyCount = 0;
    node->next = NULL;

    for (int i = 0; i < ORDER; i++)
        node->children[i] = NULL;

    return node;
}

// Insert into Leaf Node (Simple Insert)

void insertInLeaf(BPTreeNode *leaf, int key) {
    int i = 0;
    while (i < leaf->keyCount && leaf->keys[i] < key) i++;

    for (int j = leaf->keyCount; j > i; j--)
        leaf->keys[j] = leaf->keys[j - 1];

    leaf->keys[i] = key;
    leaf->keyCount++;
}

// Simple Insert Function (NO SPLIT → For Demo Only)

void insert(BPTreeNode *root, int key) {
    BPTreeNode *temp = root;

    while (!temp->isLeaf)
        temp = temp->children[0];   

    insertInLeaf(temp, key);
}


void rangeSearch(BPTreeNode *root, int low, int high) {
    BPTreeNode *temp = root;

    while (!temp->isLeaf)
        temp = temp->children[0];

    printf("Keys in range [%d, %d]: ", low, high);

    while (temp) {
        for (int i = 0; i < temp->keyCount; i++) {
            if (temp->keys[i] >= low && temp->keys[i] <= high)
                printf("%d ", temp->keys[i]);
        }
        temp = temp->next;
    }
    printf("\n");
}


int main() {
    
    BPTreeNode *root = createNode(1);
    insert(root, 10);
    insert(root, 20);
    insert(root, 30);
    insert(root, 40);
    insert(root, 50);

    root->next = NULL;

    printf("Inserted keys: 10 20 30 40 50\n\n");

    rangeSearch(root, 15, 45);

    return 0;
}
