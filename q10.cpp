#include <iostream>
#include <queue>
#include <vector>
#include <set>
#include <algorithm>
#include <cstdlib>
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

int rotations = 0;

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

int height(Node* n) {
    if (n == nullptr) {
        return 0;
    }
    return 1 + max(height(n->left), height(n->right));
}

int getBalance(Node* n) {
    if (n == nullptr) {
        return 0;
    }
    return height(n->left) - height(n->right);
}

void printBalances(Node* root) {
    if (root == nullptr) {
        return;
    }
    printBalances(root->left);
    cout << root->key << "(" << getBalance(root) << ") ";
    printBalances(root->right);
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void levelOrder(Node* root) {
    if (root == nullptr) {
        return;
    }
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();
        cout << curr->key << " ";
        if (curr->left) {
            q.push(curr->left);
        }
        if (curr->right) {
            q.push(curr->right);
        }
    }
}

void collectNodes(Node* root, set<Node*>& s) {
    if (root == nullptr) {
        return;
    }
    collectNodes(root->left, s);
    s.insert(root);
    collectNodes(root->right, s);
}

void collectKeys(Node* root, vector<int>& v) {
    if (root == nullptr) {
        return;
    }
    collectKeys(root->left, v);
    v.push_back(root->key);
    collectKeys(root->right, v);
}

bool isAVL(Node* root) {
    if (root == nullptr) {
        return true;
    }
    if (abs(getBalance(root)) > 1) {
        return false;
    }
    return isAVL(root->left) && isAVL(root->right);
}

void compress(Node* scanner, int count) {
    for (int i = 0; i < count; i++) {
        Node* child = scanner->right;
        scanner->right = child->right;
        scanner = scanner->right;
        child->right = scanner->left;
        scanner->left = child;
        rotations++;
    }
}

Node* convertToAVL(Node* root) {
    Node pseudo(0);
    pseudo.right = root;
    Node* parent = &pseudo;
    Node* curr = pseudo.right;
    while (curr != nullptr) {
        if (curr->left != nullptr) {
            Node* x = curr->left;
            curr->left = x->right;
            x->right = curr;
            parent->right = x;
            curr = x;
            rotations++;
        } else {
            parent = curr;
            curr = curr->right;
        }
    }
    int n = 0;
    for (Node* q = pseudo.right; q != nullptr; q = q->right) {
        n++;
    }
    int m = 1;
    while (m * 2 <= n + 1) {
        m *= 2;
    }
    m--;
    compress(&pseudo, n - m);
    for (int s = m; s > 1; s /= 2) {
        compress(&pseudo, s / 2);
    }
    return pseudo.right;
}

int main() {
    Node* root = nullptr;
    for (int x = 100; x >= 10; x -= 10) {
        root = insert(root, x);
    }
    set<Node*> before, after;
    collectNodes(root, before);
    cout << "Height before: " << height(root) << endl;
    cout << "Balance factors before: ";
    printBalances(root);
    cout << endl;
    root = convertToAVL(root);
    collectNodes(root, after);
    vector<int> keys;
    collectKeys(root, keys);
    cout << "Rotations: " << rotations << endl;
    cout << "Level order: ";
    levelOrder(root);
    cout << endl << "Inorder: ";
    inorder(root);
    cout << endl << "Height after: " << height(root) << endl;
    cout << "Balance factors after: ";
    printBalances(root);
    cout << endl;
    cout << "Inorder sorted: " << (is_sorted(keys.begin(), keys.end()) ? "yes" : "no") << endl;
    cout << "All balance factors in -1..1: " << (isAVL(root) ? "yes" : "no") << endl;
    cout << "All original nodes preserved: " << (before == after ? "yes" : "no") << endl;
    return 0;
}
