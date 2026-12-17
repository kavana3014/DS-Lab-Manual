#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* newNode(int x) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = x; n->left = n->right = NULL;
    return n;
}

struct Node* insert(struct Node* root, int x) {
    if (root == NULL) return newNode(x);
    if (x < root->data) root->left = insert(root->left, x);
    else if (x > root->data) root->right = insert(root->right, x);
    return root;
}

struct Node* search(struct Node* root, int x) {
    if (root == NULL || root->data == x) return root;
    if (x < root->data) return search(root->left, x);
    return search(root->right, x);
}

struct Node* findMin(struct Node* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

struct Node* deleteNode(struct Node* root, int x) {
    if (root == NULL) return root;
    if (x < root->data) root->left = deleteNode(root->left, x);
    else if (x > root->data) root->right = deleteNode(root->right, x);
    else {
        // 1. No child
        if (root->left == NULL && root->right == NULL) {
            free(root); return NULL;
        }
        // 2. One child
        if (root->left == NULL) { struct Node* t = root->right; free(root); return t; }
        if (root->right == NULL) { struct Node* t = root->left; free(root); return t; }
        // 3. Two children - replace with inorder successor
        struct Node* t = findMin(root->right);
        root->data = t->data;
        root->right = deleteNode(root->right, t->data);
    }
    return root;
}

void inorder(struct Node* root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct Node* root = NULL;
    int ch, x;
    while (1) {
        printf("\n1.Insert 2.Search 3.Delete 4.Display 5.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) { printf("Enter value: "); scanf("%d", &x); root = insert(root, x); }
        else if (ch == 2) {
            printf("Enter to search: "); scanf("%d", &x);
            printf(search(root, x) ? "Found\n" : "Not Found\n");
        }
        else if (ch == 3) { printf("Enter to delete: "); scanf("%d", &x); root = deleteNode(root, x); }
        else if (ch == 4) { printf("Inorder: "); inorder(root); printf("\n"); }
        else break;
    }
    return 0;
}
