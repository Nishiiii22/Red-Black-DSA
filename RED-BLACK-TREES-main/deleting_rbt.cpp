#include <bits/stdc++.h>
using namespace std;

// Enum for colors
enum Color { RED, BLACK };

// Node structure
struct Node {
    int data;
    Color color;
    Node *left, *right, *parent;

    Node(int val) {
        data = val;
        color = RED; // new nodes are inserted as RED
        left = right = parent = nullptr;
    }
};

class RedBlackTree {
private:
    Node* root;

    // Helper: Left Rotate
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

    // Helper: Right Rotate
    void rightRotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != nullptr)
            y->right->parent = x;

        y->parent = x->parent;

        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->right)
            x->parent->right = y;
        else
            x->parent->left = y;

        y->right = x;
        x->parent = y;
    }

    // Fix Red-Black Tree after insertion
    void fixInsert(Node* z) {
        while (z->parent != nullptr && z->parent->color == RED) {
            Node* parent = z->parent;
            Node* grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                if (uncle != nullptr && uncle->color == RED) {
                    // Case 1: Uncle is RED
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Case 2A: Triangle shape (Left-Right)
                    if (z == parent->right) {
                        z = parent;
                        leftRotate(z);
                    }
                    // Case 2B: Line shape (Left-Left)
                    parent->color = BLACK;
                    grandparent->color = RED;
                    rightRotate(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;

                if (uncle != nullptr && uncle->color == RED) {
                    // Case 1: Uncle is RED
                    parent->color = BLACK;
                    uncle->color = BLACK;
                    grandparent->color = RED;
                    z = grandparent;
                } else {
                    // Case 2A: Triangle shape (Right-Left)
                    if (z == parent->left) {
                        z = parent;
                        rightRotate(z);
                    }
                    // Case 2B: Line shape (Right-Right)
                    parent->color = BLACK;
                    grandparent->color = RED;
                    leftRotate(grandparent);
                }
            }
        }
        root->color = BLACK;
    }

    // Helper: Find minimum node
    Node* minimum(Node* x) {
        while (x->left != nullptr)
            x = x->left;
        return x;
    }

    // Helper: Replace subtree
    void transplant(Node* u, Node* v) {
        if (u->parent == nullptr)
            root = v;
        else if (u == u->parent->left)
            u->parent->left = v;
        else
            u->parent->right = v;

        if (v != nullptr)
            v->parent = u->parent;
    }

    // Fix tree after deletion
    void deleteFixup(Node* x) {
        while (x != root && (x == nullptr || x->color == BLACK)) {
            if (x == nullptr || x->parent == nullptr) break;

            if (x == x->parent->left) {
                Node* w = x->parent->right;

                // Case 1: sibling is red
                if (w != nullptr && w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }

                // Case 2: sibling black, both children black
                if (w == nullptr ||
                    ((w->left == nullptr || w->left->color == BLACK) &&
                     (w->right == nullptr || w->right->color == BLACK))) {
                    if (w != nullptr) w->color = RED;
                    x = x->parent;
                } else {
                    // Case 3: sibling black, left red, right black
                    if (w->right == nullptr || w->right->color == BLACK) {
                        if (w->left != nullptr) w->left->color = BLACK;
                        if (w != nullptr) w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }

                    // Case 4: sibling black, right red
                    if (w != nullptr) w->color = x->parent->color;
                    x->parent->color = BLACK;
                    if (w->right != nullptr) w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                Node* w = x->parent->left;

                // Case 1: sibling is red
                if (w != nullptr && w->color == RED) {
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }

                // Case 2: sibling black, both children black
                if (w == nullptr ||
                    ((w->right == nullptr || w->right->color == BLACK) &&
                     (w->left == nullptr || w->left->color == BLACK))) {
                    if (w != nullptr) w->color = RED;
                    x = x->parent;
                } else {
                    // Case 3: sibling black, right red, left black
                    if (w->left == nullptr || w->left->color == BLACK) {
                        if (w->right != nullptr) w->right->color = BLACK;
                        if (w != nullptr) w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }

                    // Case 4: sibling black, left red
                    if (w != nullptr) w->color = x->parent->color;
                    x->parent->color = BLACK;
                    if (w->left != nullptr) w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        if (x != nullptr)
            x->color = BLACK;
    }

public:
    RedBlackTree() { root = nullptr; }

    // Insert node
    void insert(int val) {
        Node* z = new Node(val);
        Node* y = nullptr;
        Node* x = root;

        while (x != nullptr) {
            y = x;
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

        fixInsert(z);
    }

    // Search for a node
    bool search(int key) {
        Node* temp = root;
        while (temp != nullptr) {
            if (key == temp->data)
                return true;
            else if (key < temp->data)
                temp = temp->left;
            else
                temp = temp->right;
        }
        return false;
    }

    // Delete node
    void remove(int val) {
        Node* z = root;
        while (z != nullptr && z->data != val) {
            if (val < z->data) z = z->left;
            else z = z->right;
        }

        if (z == nullptr) return;

        Node* y = z;
        Color yOriginalColor = y->color;
        Node* x;

        if (z->left == nullptr) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nullptr) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = minimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                if (x != nullptr) x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                if (y->right != nullptr)
                    y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            if (y->left != nullptr)
                y->left->parent = y;
            y->color = z->color;
        }

        if (yOriginalColor == BLACK)
            deleteFixup(x);

        delete z;
    }

    // Inorder traversal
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

    Node* getRoot() { return root; }
};

int main() {
    RedBlackTree rbt;

    // Insert values
    rbt.insert(10);
    rbt.insert(20);
    rbt.insert(30);
    rbt.insert(15);
    rbt.insert(25);
    rbt.insert(5);

    cout << "Inorder traversal after insertions:\n";
    rbt.printTree();

    // Search test
    cout << "\nSearching 15: " << (rbt.search(15) ? "Found ✅" : "Not Found ❌") << endl;
    cout << "Searching 40: " << (rbt.search(40) ? "Found ✅" : "Not Found ❌") << endl;

    // Deletion test
    cout << "\nDeleting 20...\n";
    rbt.remove(20);
    cout << "Inorder traversal after deletion:\n";
    rbt.printTree();

    return 0;
}
