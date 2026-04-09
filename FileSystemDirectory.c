#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for directory node
struct Node {
    char name[50];
    struct Node *left;   // subdirectory
    struct Node *right;  // sibling directory
};

// Create new directory
struct Node* createNode(char name[]) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->name, name);
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert subdirectory (left = child, right = sibling)
struct Node* insert(struct Node* root, char parent[], char child[]) {
    if (root == NULL)
        return NULL;

    if (strcmp(root->name, parent) == 0) {
        if (root->left == NULL) {
            root->left = createNode(child);
        } else {
            struct Node* temp = root->left;
            while (temp->right != NULL)
                temp = temp->right;
            temp->right = createNode(child);
        }
        return root;
    }

    insert(root->left, parent, child);
    insert(root->right, parent, child);

    return root;
}

// Preorder Traversal
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%s ", root->name);
        preorder(root->left);
        preorder(root->right);
    }
}

// Inorder Traversal
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%s ", root->name);
        inorder(root->right);
    }
}

// Postorder Traversal
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%s ", root->name);
    }
}

// Reverse Preorder (Root → Right → Left)
void rev_preorder(struct Node* root) {
    if (root != NULL) {
        printf("%s ", root->name);
        rev_preorder(root->right);
        rev_preorder(root->left);
    }
}

// Reverse Inorder (Right → Root → Left)
void rev_inorder(struct Node* root) {
    if (root != NULL) {
        rev_inorder(root->right);
        printf("%s ", root->name);
        rev_inorder(root->left);
    }
}

// Reverse Postorder (Right → Left → Root)
void rev_postorder(struct Node* root) {
    if (root != NULL) {
        rev_postorder(root->right);
        rev_postorder(root->left);
        printf("%s ", root->name);
    }
}

// Main Function
int main() {
    struct Node* root = createNode("Root");
    int choice;
    char parent[50], child[50];

    while (1) {
        printf("\n--- Directory System ---\n");
        printf("1. Insert Subdirectory\n");
        printf("2. Preorder\n");
        printf("3. Inorder\n");
        printf("4. Postorder\n");
        printf("5. Reverse Preorder\n");
        printf("6. Reverse Inorder\n");
        printf("7. Reverse Postorder\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Parent Directory: ");
                scanf("%s", parent);
                printf("Enter Subdirectory Name: ");
                scanf("%s", child);
                insert(root, parent, child);
                break;

            case 2:
                printf("Preorder: ");
                preorder(root);
                break;

            case 3:
                printf("\nInorder: ");
                inorder(root);
                break;

            case 4:
                printf("\nPostorder: ");
                postorder(root);
                break;

            case 5:
                printf("\nReverse Preorder: ");
                rev_preorder(root);
                break;

            case 6:
                printf("\nReverse Inorder: ");
                rev_inorder(root);
                break;

            case 7:
                printf("\nReverse Postorder: ");
                rev_postorder(root);
                break;

            case 8:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
