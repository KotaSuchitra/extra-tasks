#include <stdio.h>
#include <stdlib.h>

#define MAX 2   // max keys in a node (order 3)

typedef struct BTreeNode {
    int keys[MAX + 1];        
    int count;                
    struct BTreeNode *child[MAX + 2];
} BTreeNode;

BTreeNode *root = NULL;

// Create a new empty node
BTreeNode* newNode() {
    BTreeNode* node = (BTreeNode*)malloc(sizeof(BTreeNode));
    node->count = 0;
    for (int i = 0; i < MAX + 2; i++)
        node->child[i] = NULL;
    return node;
}

// Add key in the node at position
void insertInNode(int key, BTreeNode *node, int pos, BTreeNode *child) {
    for (int i = node->count; i > pos; i--) {
        node->keys[i] = node->keys[i - 1];
        node->child[i + 1] = node->child[i];
    }
    node->keys[pos] = key;
    node->child[pos + 1] = child;
    node->count++;
}

// Split a node
void splitNode(int key, BTreeNode *node, int pos,
               BTreeNode *child, int *median, BTreeNode **newNodeOut) {

    int tempKeys[MAX + 1];
    BTreeNode* tempChild[MAX + 2];

    for (int i = 0; i < MAX; i++)
        tempKeys[i] = node->keys[i];
    
    for (int i = 0; i <= MAX; i++)
        tempChild[i] = node->child[i];

    for (int i = MAX; i > pos; i--) {
        tempKeys[i] = tempKeys[i - 1];
        tempChild[i + 1] = tempChild[i];
    }
    tempKeys[pos] = key;
    tempChild[pos + 1] = child;

    *median = tempKeys[1];      

    BTreeNode *newNode = newNode();
    node->count = 1;            
    newNode->count = 1;       

    node->keys[0] = tempKeys[0];
    newNode->keys[0] = tempKeys[2];

    node->child[0] = tempChild[0];
    node->child[1] = tempChild[1];
    newNode->child[0] = tempChild[2];
    newNode->child[1] = tempChild[3];

    *newNodeOut = newNode;
}

// Insert recursively
int insertRec(int key, BTreeNode *node, int *median, BTreeNode **newNode) {
    if (node == NULL) {
        *median = key;
        *newNode = NULL;
        return 1;
    }

    int pos = 0;
    while (pos < node->count && key > node->keys[pos])
        pos++;

    if (pos < node->count && key == node->keys[pos]) {
        printf("Duplicate key\n");
        return 0;
    }

    int flag = insertRec(key, node->child[pos], median, newNode);
    if (!flag) return 0;

    if (node->count < MAX) {
        insertInNode(*median, node, pos, *newNode);
        return 0;
    }

    splitNode(*median, node, pos, *newNode, median, newNode);
    return 1;
}

void insert(int key) {
    int median;
    BTreeNode *newNode;

    if (insertRec(key, root, &median, &newNode)) {
        BTreeNode *newRoot = newNode();
        newRoot->keys[0] = median;
        newRoot->count = 1;
        newRoot->child[0] = root;
        newRoot->child[1] = newNode;
        root = newRoot;
    }

    printf("\nInserted %d\n", key);
}

// Print tree level by level
void printLevel(BTreeNode *node, int level) {
    if (node == NULL) return;

    printf("Level %d: ", level);
    for (int i = 0; i < node->count; i++)
        printf("%d ", node->keys[i]);
    printf("\n");

    for (int i = 0; i <= node->count; i++)
        printLevel(node->child[i], level + 1);
}

int main() {
    int arr[] = {10, 20, 5, 6, 12};
    int n = 5;

    for (int i = 0; i < n; i++) {
        insert(arr[i]);
        printf("\nCurrent Tree:\n");
        printLevel(root, 0);
    }

    return 0;
}

