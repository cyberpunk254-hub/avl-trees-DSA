/*
 * AVL tree in C
 * Q1: build the AVL tree for 40, 30, 50, 20, 60, 35, 45, 46, 41, 70, then insert 44
 * Q2: insert new keys, check for imbalance and correct it with rotations
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
    int height;
} Node;

int max(int a, int b) {
    return (a > b) ? a : b;
}

int height(Node *n) {
    if (n == NULL) {
        return 0;
    }
    return n->height;
}

int getBalance(Node *n) {
    if (n == NULL) {
        return 0;
    }
    return height(n->left) - height(n->right);
}

Node *newNode(int key) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

Node *rightRotate(Node *y) {
    Node *x = y->left;
    Node *moved = x->right;

    x->right = y;
    y->left = moved;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

Node *leftRotate(Node *x) {
    Node *y = x->right;
    Node *moved = y->left;

    y->left = x;
    x->right = moved;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

Node *insert(Node *node, int key) {
    // 1. Normal BST insert
    if (node == NULL) {
        return newNode(key);
    }

    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    } else {
        printf("Key %d already exists, ignored.\n", key);
        return node;
    }

    // 2. Update this node's height and find its balance factor
    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    // 3. If the node is unbalanced, find the case and rotate
    if (balance > 1 && key < node->left->key) {
        printf("Imbalance at node %d (BF = %d): LL case, right rotate at %d\n",
               node->key, balance, node->key);
        return rightRotate(node);
    }

    if (balance < -1 && key > node->right->key) {
        printf("Imbalance at node %d (BF = %d): RR case, left rotate at %d\n",
               node->key, balance, node->key);
        return leftRotate(node);
    }

    if (balance > 1 && key > node->left->key) {
        printf("Imbalance at node %d (BF = %d): LR case, left rotate at %d, then right rotate at %d\n",
               node->key, balance, node->left->key, node->key);
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < node->right->key) {
        printf("Imbalance at node %d (BF = %d): RL case, right rotate at %d, then left rotate at %d\n",
               node->key, balance, node->right->key, node->key);
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // 4. Balanced here, return this node unchanged
    return node;
}

void printTree(Node *root, int level) {
    if (root == NULL) {
        return;
    }
    printTree(root->right, level + 1);
    for (int i = 0; i < level; i++) {
        printf("      ");
    }
    printf("%d (BF %d)\n", root->key, getBalance(root));
    printTree(root->left, level + 1);
}

int main(void) {
    Node *root = NULL;
    int keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    int count = sizeof(keys) / sizeof(keys[0]);

    // Q1: build the tree from the given keys
    printf("=== Q1: build the AVL tree ===\n");
    for (int i = 0; i < count; i++) {
        root = insert(root, keys[i]);
    }
    printf("Tree after the 10 inserts (root on the left, right subtree on top):\n");
    printTree(root, 0);

    // Q1b: insert 44 and let insert() fix the imbalance
    printf("\n=== Q1b: insert 44 ===\n");
    root = insert(root, 44);
    printTree(root, 0);

    // Q2: keep inserting keys typed by the user
    printf("\n=== Q2: insert your own keys (type a letter to stop) ===\n");
    int key;
    while (1) {
        printf("Enter a key: ");
        if (scanf("%d", &key) != 1) {
            break;
        }
        root = insert(root, key);
        printTree(root, 0);
    }

    return 0;
}