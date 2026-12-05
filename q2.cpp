#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
    }
};

Node* insert(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);
    }
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    return root;
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

Node* search(Node* root, int key) {
    if (root == nullptr || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

int main() {
    Node* root = nullptr;
    int vals[] = {45, 25, 65, 15, 35, 55, 75};
    for (int v : vals) {
        root = insert(root, v);
    }
    for (int i = 0; i < 2; i++) {
        int x;
        cout << "Enter book ID: ";
        cin >> x;
        if (search(root, x) != nullptr) {
            cout << "Book exists" << endl;
        } else {
            cout << "Book does not exist" << endl;
        }
    }
    return 0;
}
