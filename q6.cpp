#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
    Node(int k) {
        key = k;
        height = 1;
        left = nullptr;
        right = nullptr;
    }
};

int rotations = 0;
bool show = true;

int height(Node* n) {
    return n ? n->height : 0;
}

int getBalance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    rotations++;
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    rotations++;
    return y;
}

Node* rebalance(Node* node) {
    updateHeight(node);
    int b = getBalance(node);
    if (show) {
        cout << "  Node " << node->key << " balance factor: " << b << endl;
    }
    if (b > 1) {
        if (getBalance(node->left) >= 0) {
            if (show) {
                cout << "  LL case at " << node->key << endl;
            }
            return rightRotate(node);
        }
        if (show) {
            cout << "  LR case at " << node->key << endl;
        }
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (b < -1) {
        if (getBalance(node->right) <= 0) {
            if (show) {
                cout << "  RR case at " << node->key << endl;
            }
            return leftRotate(node);
        }
        if (show) {
            cout << "  RL case at " << node->key << endl;
        }
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

Node* insertAVL(Node* node, int key) {
    if (node == nullptr) {
        return new Node(key);
    }
    if (key < node->key) {
        node->left = insertAVL(node->left, key);
    } else if (key > node->key) {
        node->right = insertAVL(node->right, key);
    } else {
        return node;
    }
    return rebalance(node);
}

Node* minNode(Node* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

Node* deleteAVL(Node* root, int key) {
    if (root == nullptr) {
        return root;
    }
    if (key < root->key) {
        root->left = deleteAVL(root->left, key);
    } else if (key > root->key) {
        root->right = deleteAVL(root->right, key);
    } else {
        if (root->left == nullptr || root->right == nullptr) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        Node* succ = minNode(root->right);
        root->key = succ->key;
        root->right = deleteAVL(root->right, succ->key);
    }
    return rebalance(root);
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
        cout << "(empty)";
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

void printBalances(Node* root) {
    if (root == nullptr) {
        return;
    }
    printBalances(root->left);
    cout << root->key << "(" << getBalance(root) << ") ";
    printBalances(root->right);
}

int main() {
    Node* root = nullptr;
    int ins[] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};
    for (int v : ins) {
        cout << "Insert " << v << endl;
        root = insertAVL(root, v);
    }
    int del[] = {75, 65, 55};
    for (int v : del) {
        cout << "Delete " << v << endl;
        root = deleteAVL(root, v);
    }
    cout << "Inorder: ";
    inorder(root);
    cout << endl << "Level order: ";
    levelOrder(root);
    cout << endl;
    return 0;
}
