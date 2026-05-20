#include <stdio.h>
#include <stdlib.h>

/* -------- Node Structure -------- */
struct Node {
    int key1, key2;          // Keys in node
    int keyCount;            // 1 or 2 keys

    struct Node *left;       // Left child
    struct Node *middle;     // Middle child
    struct Node *right;      // Right child
};

struct Node *root = NULL;

struct Node* createNode(int key) {
    struct Node *node = (struct Node*)malloc(sizeof(struct Node));

    node->key1 = key;
    node->key2 = 0;
    node->keyCount = 1;

    node->left = node->middle = node->right = NULL;

    return node;
}

void insertIntoNode(struct Node *node, int key, struct Node *child) {
    if (key < node->key1) {
        node->key2 = node->key1;
        node->key1 = key;

        node->right = node->middle;
        node->middle = child;
    } else {
        node->key2 = key;
        node->right = child;
    }

    node->keyCount = 2;
}

void insertIntoNode(struct Node *node, int key, struct Node *child) {
    if (key < node->key1) {
        node->key2 = node->key1;
        node->key1 = key;

        node->right = node->middle;
        node->middle = child;
    } else {
        node->key2 = key;
        node->right = child;
    }

    node->keyCount = 2;
}

struct Node* splitNode(struct Node *node, int key,
                       struct Node *child, int *promotedKey) {

    int a = node->key1;
    int b = node->key2;
    int c = key;

    // Sort the three keys
    if (a > b) { int t=a; a=b; b=t; }
    if (a > c) { int t=a; a=c; c=t; }
    if (b > c) { int t=b; b=c; c=t; }

    *promotedKey = b;

    // Left node keeps smallest key
    node->key1 = a;
    node->keyCount = 1;

    // Create right node with largest key
    struct Node *newRight = createNode(c);

    // Adjust children if not a leaf
    if (child != NULL) {
        newRight->left = node->right;
        newRight->middle = child;
        node->right = NULL;
    }

    return newRight;
}

struct Node* insertRecursive(struct Node *node, int key,
                             int *promotedKey, int *needSplit) {

    struct Node *newChild = NULL;

    // If leaf
    if (node->left == NULL) {
        if (node->keyCount == 1) {
            insertIntoNode(node, key, NULL);
            *needSplit = 0;
            return NULL;
        } else {
            *needSplit = 1;
            return splitNode(node, key, NULL, promotedKey);
        }
    }

    // Decide which child to traverse
    if (key < node->key1)
        newChild = insertRecursive(node->left, key, promotedKey, needSplit);
    else if (node->keyCount == 2 && key > node->key2)
        newChild = insertRecursive(node->right, key, promotedKey, needSplit);
    else
        newChild = insertRecursive(node->middle, key, promotedKey, needSplit);

    // Handle split from child
    if (*needSplit) {
        if (node->keyCount == 1) {
            insertIntoNode(node, *promotedKey, newChild);
            *needSplit = 0;
            return NULL;
        } else {
            return splitNode(node, *promotedKey, newChild, promotedKey);
        }
    }

    return NULL;
}

void insert(int key) {
    int promotedKey, needSplit = 0;

    if (root == NULL) {
        root = createNode(key);
        return;
    }

    struct Node *newChild =
        insertRecursive(root, key, &promotedKey, &needSplit);

    // If root splits, create new root
    if (needSplit) {
        struct Node *newRoot = createNode(promotedKey);
        newRoot->left = root;
        newRoot->middle = newChild;
        root = newRoot;
    }
}
void inorder(struct Node *node) {
    if (node == NULL) return;

    inorder(node->left);
    printf("%d ", node->key1);
    inorder(node->middle);

    if (node->keyCount == 2) {
        printf("%d ", node->key2);
        inorder(node->right);
    }
}
int main() {
    int keys[] = {12, 345, 55,60, 22, 908, 888, 1};

    for (int i = 0; i < 8; i++)
        insert(keys[i]);

    printf("Inorder Traversal:\n");
    inorder(root);

    return 0;
}
