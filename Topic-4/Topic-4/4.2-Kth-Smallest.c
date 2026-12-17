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

// Inorder of BST is sorted, so count till k
void kthSmallestUtil(struct Node* root, int k, int *count, int *ans) {
    if (root == NULL || *ans != -1) return;
    kthSmallestUtil(root->left, k, count, ans);
    (*count)++;
    if (*count == k) { *ans = root->data; return; }
    kthSmallestUtil(root->right, k, count, ans);
}

int kthSmallest(struct Node* root, int k) {
    int count = 0, ans = -1;
    kthSmallestUtil(root, k, &count, &ans);
    return ans;
}

int main() {
    struct Node* root = NULL;
    int arr[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) root = insert(root, arr[i]);

    int k;
    printf("Enter k: ");
    scanf("%d", &k);
    int res = kthSmallest(root, k);
    if (res == -1) printf("k is out of range\n");
    else printf("%dth smallest = %d\n", k, res);
    return 0;
}
