#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;

    Node(int v) : data(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int v) {
    if (!root)
        return new Node(v);

    if (v < root->data)
        root->left = insert(root->left, v);
    else if (v > root->data)
        root->right = insert(root->right, v);

    return root;
}

Node* deleteNode(Node* root, int v) {
    if (!root)
        return root;

    if (v < root->data)
        root->left = deleteNode(root->left, v);
    else if (v > root->data)
        root->right = deleteNode(root->right, v);
    else {
        if (!root->left)
            return root->right;

        if (!root->right)
            return root->left;

        Node* temp = root->right;
        while (temp->left)
            temp = temp->left;

        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

void inorder(Node* root) {
    if (!root)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;

    int arr[] = {50, 30, 70, 20, 40, 60, 80};

    for (int v : arr)
        root = insert(root, v);

    cout << "Inorder: ";
    inorder(root);
    cout << endl;

    root = deleteNode(root, 20);
    root = deleteNode(root, 50);

    cout << "After deletion: ";
    inorder(root);
    cout << endl;

    return 0;
}
