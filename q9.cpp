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

Node* search(Node* root, int key) {
    if (root == nullptr || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

void getLeaves(Node* root, vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    getLeaves(root->left, out);
    if (root->left == nullptr && root->right == nullptr) {
        out.push_back(root->key);
    }
    getLeaves(root->right, out);
}

int main() {
    show = false;
    Node* root = nullptr;
    int init[] = {40, 20, 60, 10, 30, 50, 70, 25, 35};
    for (int v : init) {
        root = insertAVL(root, v);
    }
    int keys[] = {25, 55, 70};
    for (int k : keys) {
        if (search(root, k) != nullptr) {
            cout << k << " found" << endl;
        } else {
            cout << k << " not found" << endl;
        }
    }
    root = deleteAVL(root, root->key);
    int more[] = {15, 5, 65, 75, 80};
    for (int v : more) {
        root = insertAVL(root, v);
    }
    vector<int> leaves;
    getLeaves(root, leaves);
    for (int k : leaves) {
        if (k > 60) {
            root = deleteAVL(root, k);
        }
    }
    cout << "Level order: ";
    levelOrder(root);
    cout << endl << "Inorder: ";
    inorder(root);
    cout << endl << "Height: " << height(root) << endl;
    leaves.clear();
    getLeaves(root, leaves);
    cout << "Leaves (ascending): ";
    for (int k : leaves) {
        cout << k << " ";
    }
    cout << endl;
    return 0;
}
