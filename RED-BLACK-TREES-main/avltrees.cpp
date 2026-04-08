#include <iostream>
#include <algorithm>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int val) {
        data = val;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class Solution {
public:
    int height(Node* root) {
        return root ? root->height : 0;
    }

    int getBalance(Node* root) {
        if (!root) return 0;
        return height(root->left) - height(root->right);
    }

    Node* rightRotate(Node* root) {
        Node* head = root->left;
        Node* t = head->right;

        head->right = root;
        root->left = t;

        // Update heights
        root->height = 1 + max(height(root->left), height(root->right));
        head->height = 1 + max(height(head->left), height(head->right));

        return head;
    }

    Node* leftRotate(Node* root) {
        Node* head = root->right;
        Node* t = head->left;

        head->left = root;
        root->right = t;

        // Update heights
        root->height = 1 + max(height(root->left), height(root->right));
        head->height = 1 + max(height(head->left), height(head->right));

        return head;
    }

    Node* rotate(Node* root) {
        int balance = getBalance(root);

        // Left heavy
        if (balance > 1) {
            if (getBalance(root->left) >= 0) { // Left-Left
                return rightRotate(root);
            } else { // Left-Right
                root->left = leftRotate(root->left);
                return rightRotate(root);
            }
        }

        // Right heavy
        if (balance < -1) {
            if (getBalance(root->right) <= 0) { // Right-Right
                return leftRotate(root);
            } else { // Right-Left
                root->right = rightRotate(root->right);
                return leftRotate(root);
            }
        }

        return root;
    }

    Node* insert(Node* root, int val) {
        if (root == NULL) {
            return new Node(val);
        }

        if (val < root->data) {
            root->left = insert(root->left, val);
        } else if (val > root->data) {
            root->right = insert(root->right, val);
        } else {
            return root; // duplicates not allowed
        }

        // Update height
        root->height = 1 + max(height(root->left), height(root->right));

        // Balance and rotate if needed
        return rotate(root);
    }

    void inorder(Node* root) {
        if (!root) return;
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
};

int main() {
    Solution s;
    Node* root = NULL;

    int arr[] = {10, 20, 30, 40, 50, 25};
    for (int x : arr) {
        root = s.insert(root, x);
    }

    cout << "Inorder traversal of AVL tree: ";
    s.inorder(root);
    cout << endl;

    return 0;
}
