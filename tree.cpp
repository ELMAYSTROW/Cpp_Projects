#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int val) {
    Node* newnode = new Node;
    newnode->data = val;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

Node* insert(Node* root, int val) {
    if (root == NULL)
        return createNode(val);

    if (val <= root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);

    return root;
}

void search(Node* root, int val) {
    if (root == NULL) cout << "Not found";
    if (root->data == val) cout << "found";

    else if (val < root->data)
        return search(root->left, val);
    else
        return search(root->right, val);
}

// min recursive
int findMin(Node* root) {
    if (root == NULL) return -1;
    if (root->left == NULL)
        return root->data;
    return findMin(root->left);
}

// max recursive
int findMax(Node* root) {
    if (root == NULL) return -1;
    if (root->right == NULL)
        return root->data;
    return findMax(root->right);
}

// count recursive
int countElements(Node* root) {
    if (root == NULL) return 0;
    return 1 + countElements(root->left) + countElements(root->right);
}

int main() {
    Node* root = NULL;

    root = insert(root, 50);
    root = insert(root, 20);
    root = insert(root, 70);
    root = insert(root, 10);
    root = insert(root, 30);

    cout << "Min: " << findMin(root) << endl;
    cout << "Max: " << findMax(root) << endl;
    cout << "Count: " << countElements(root) << endl;
    cout << "Search 30: ";
    search(root, 30);

    return 0;
}
