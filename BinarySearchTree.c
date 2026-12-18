
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int value) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

struct Node* insert(struct Node *root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    }
    else if (value > root->data) {
        root->right = insert(root->right, value);
    }

    return root;
}

void inorder(struct Node *root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct Node *root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int findMin(struct Node *root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root->data;
}

int findMax(struct Node *root) {
    while (root->right != NULL) {
        root = root->right;
    }
    return root->data;
}

int height(struct Node *root) {
    if (root == NULL) {
        return -1;
    }

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    }
    else {
        return rightHeight + 1;
    }
}

int countLeafNodes(struct Node *root) {
    if (root == NULL) {
        return 0;
    }

    if (root->left == NULL && root->right == NULL) {
        return 1;
    }

    return countLeafNodes(root->left) +
           countLeafNodes(root->right);
}

void freeTree(struct Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main() {
    FILE *file;
    struct Node *root = NULL;
    int n, value, i;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Cannot open input.txt\n");
        return 1;
    }

    fscanf(file, "%d", &n);

    for (i = 0; i < n; i++) {
        if (fscanf(file, "%d", &value) != 1) {
            printf("Invalid input file.\n");
            fclose(file);
            freeTree(root);
            return 1;
        }

        root = insert(root, value);
    }

    fclose(file);

    if (root == NULL) {
        printf("The tree is empty.\n");
        return 0;
    }

    printf("Inorder: ");
    inorder(root);

    printf("\nPreorder: ");
    preorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nMinimum: %d", findMin(root));
    printf("\nMaximum: %d", findMax(root));
    printf("\nHeight: %d", height(root));
    printf("\nLeaf Nodes: %d\n", countLeafNodes(root));

    freeTree(root);

    return 0;
}
