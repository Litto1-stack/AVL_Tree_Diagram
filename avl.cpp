#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key, height;
    struct Node *left, *right;
};

int height(struct Node *n) {
    if (n == NULL)
        return 0;
    return n->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

struct Node* newNode(int key) {
    struct Node* n = malloc(sizeof(struct Node));

    n->key = key;
    n->left = n->right = NULL;
    n->height = 1;

    return n;
}

int balance(struct Node *n) {
    if (n == NULL)
        return 0;

    return height(n->left) - height(n->right);
}

// Right rotation
struct Node* rightRotate(struct Node *y) {
    struct Node *x = y->left;
    struct Node *t = x->right;

    x->right = y;
    y->left = t;

    y->height = 1 + max(height(y->left),
                        height(y->right));

    x->height = 1 + max(height(x->left),
                        height(x->right));

    return x;
}

// Left rotation
struct Node* leftRotate(struct Node *x) {
    struct Node *y = x->right;
    struct Node *t = y->left;

    y->left = x;
    x->right = t;

    x->height = 1 + max(height(x->left),
                        height(x->right));

    y->height = 1 + max(height(y->left),
                        height(y->right));

    return y;
}

// AVL insertion
struct Node* insert(struct Node *root, int key) {

    if (root == NULL)
        return newNode(key);

    if (key < root->key)
        root->left = insert(root->left, key);

    else if (key > root->key)
        root->right = insert(root->right, key);

    else
        return root;

    root->height = 1 + max(height(root->left),
                           height(root->right));

    int b = balance(root);

    // LL Case
    if (b > 1 && key < root->left->key)
        return rightRotate(root);

    // RR Case
    if (b < -1 && key > root->right->key)
        return leftRotate(root);

    // LR Case
    if (b > 1 && key > root->left->key) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (b < -1 && key < root->right->key) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

int main() {
    struct Node *root = NULL;

    int a[] = {40, 30, 50, 20, 60,
               35, 45, 46, 41, 70};

    int n = 10;

    for (int i = 0; i < n; i++)
        root = insert(root, a[i]);

    root = insert(root, 44);

    printf("Inorder traversal: ");
    inorder(root);

    return 0;
}
