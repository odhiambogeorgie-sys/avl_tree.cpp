#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    int height;
    Node *left, *right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* n) { return n ? n->height : 0; }

int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

void updateHeight(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

// Right rotation (fixes Left-Left imbalance)
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);
    return x; // new subtree root
}

// Left rotation (fixes Right-Right imbalance)
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);
    return y; // new subtree root
}

Node* insert(Node* node, int key) {
    // 1. Normal BST insertion
    if (!node) return new Node(key);
    if (key < node->key)       node->left  = insert(node->left, key);
    else if (key > node->key)  node->right = insert(node->right, key);
    else return node;          // duplicates not allowed

    // 2. Update height of this ancestor
    updateHeight(node);

    // 3. Check balance
    int bf = balanceFactor(node);

    // 4. Fix imbalance (4 cases)
    // Left-Left
    if (bf > 1 && key < node->left->key)
        return rotateRight(node);

    // Right-Right
    if (bf < -1 && key > node->right->key)
        return rotateLeft(node);

    // Left-Right
    if (bf > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // Right-Left
    if (bf < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node; // already balanced
}

void inorder(Node* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

void preorder(Node* n) {
    if (!n) return;
    cout << n->key << "(bf=" << balanceFactor(n) << ") ";
    preorder(n->left);
    preorder(n->right);
}

int main() {
    Node* root = nullptr;
    int keys[] = {10, 20, 30, 40, 50, 25};

    for (int k : keys) {
        root = insert(root, k);
        cout << "Inserted " << k << " -> root = " << root->key << endl;
    }

    cout << "\nInorder:  "; inorder(root);
    cout << "\nPreorder: "; preorder(root);
    cout << "\nTree height: " << height(root) << endl;

    return 0;
}
