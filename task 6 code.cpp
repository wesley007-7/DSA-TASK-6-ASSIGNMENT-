#include <iostream>
#include <algorithm>

using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int val) : key(val), left(nullptr), right(nullptr), height(1) {}
};

int getHeight(Node* node) {
    return node ? node->height : 0;
}

int getBalance(Node* node) {
    return node ? getHeight(node->left) - getHeight(node->right) : 0;
}

void updateHeight(Node* node) {
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node* insert(Node* node, int key) {
    if (!node) return new Node(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    updateHeight(node);
    int bf = getBalance(node);

    if (bf > 1 && key < node->left->key) {
        cout << "Imbalance at " << node->key << " (bf=" << bf << ") -> LL rotation\n";
        return rightRotate(node);
    }

    if (bf < -1 && key > node->right->key) {
        cout << "Imbalance at " << node->key << " (bf=" << bf << ") -> RR rotation\n";
        return leftRotate(node);
    }

    if (bf > 1 && key > node->left->key) {
        cout << "Imbalance at " << node->key << " (bf=" << bf << ") -> LR rotation\n";
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (bf < -1 && key < node->right->key) {
        cout << "Imbalance at " << node->key << " (bf=" << bf << ") -> RL rotation\n";
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void preOrder(Node* root) {
    if (!root) return;
    cout << root->key << " ";
    preOrder(root->left);
    preOrder(root->right);
}

int main() {
    Node* root = nullptr;
    int values[] = {10, 20, 30, 40, 50, 25};

    for (int v : values) {
        cout << "Inserting " << v << ":\n";
        root = insert(root, v);
    }

    cout << "\nPreorder traversal of balanced AVL tree: ";
    preOrder(root);
    cout << "\n";

    return 0;
}