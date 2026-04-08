#include <bits/stdc++.h>
using namespace std;

enum Color { RED, BLACK };

struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int val) {
        data = val;
        color = RED;   // new node is always red
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
private:
    Node* root;

    // Left Rotate
    void leftRotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nullptr)
            y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    // Right Rotate
    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != nullptr)
            y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;
        y->right = x;
        x->parent = y;
    }

    // Fix violations after insertion
    void fixInsert(Node* z) {
        while (z->parent != nullptr && z->parent->color == RED) {
            Node* parent = z->parent;
            Node* grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;
                // Case 1: Uncle is red
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // if uncle is nullptr or black
                    // Case 2A: z is right child -> rotate left
                    if (z == parent->right) {//lr case
                        z = parent;
                        leftRotate(z);
                        parent = z->parent;
                        grandparent = parent->parent;
                    }
                    // Case 2B: z is left child -> rotate right
                    // LL CASE 
                    parent->color = BLACK;
                    grandparent->color = RED;
                    rightRotate(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;
                // Case 1: Uncle is red
                if (uncle != nullptr && uncle->color == RED) {
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Case 2A: z is left child -> rotate right
                    if (z == parent->left) { //RL CASE
                        z = parent;
                        rightRotate(z);
                        parent = z->parent;
                        grandparent = parent->parent;
                    }
                    // Case 2B: z is right child -> rotate left
                    // RR CASE
                    parent->color = BLACK;
                    grandparent->color = RED;
                    leftRotate(grandparent);
                }
            }
        }
        root->color = BLACK; // root is always black
    }

public:
    RedBlackTree() { root = nullptr; }

    // Insert a new value
    void insert(int val) {
        Node* z = new Node(val);
        Node* y = nullptr;
        Node* x = root;

        // Standard BST insert
        while (x != nullptr) {
            y = x; //x will be the position where we will insert the new node
            if (z->data < x->data)
                x = x->left;
            else
                x = x->right;
        }

        z->parent = y;
        if (y == nullptr)
            root = z;
        else if (z->data < y->data)
            y->left = z;
        else
            y->right = z;

        // Fix Red-Black Tree properties
        fixInsert(z);
    }

    // Inorder traversal (for testing)
    void inorder(Node* root) {
        if (root == nullptr) return;
        inorder(root->left);
        cout << root->data << (root->color == RED ? "(R) " : "(B) ");
        inorder(root->right);
    }

    void printTree() {
        inorder(root);
        cout << "\n";
    }
};

int main() {
    RedBlackTree rbt;
    rbt.insert(10);
    rbt.insert(20);
    rbt.insert(30);
    rbt.insert(15);
    rbt.insert(25);

    cout << "Inorder traversal of constructed RBT:\n";
    rbt.printTree();

    return 0;
}
