#ifndef AVLTREE_H
#define AVLTREE_H

#include <algorithm>
using namespace std;

struct Student;

// AVL Tree - like BST but self-balancing
// after every insert/delete, it checks if tree is tilted
// if it is, it rotates nodes to fix it
// this guarantees O(log n) time always (unlike normal BST)
//
// Key concepts for viva:
//   - Balance factor = left height - right height (must be -1, 0, or 1)
//   - If balance > 1 or < -1, tree is unbalanced -> rotate
//   - 4 rotation cases: LL, RR, LR, RL
//   - Height of node = 1 + max(left height, right height)
//
// Why better than BST:
//   - BST worst case is O(n) (sorted input creates linked list)
//   - AVL always guarantees O(log n) due to balancing
class AVLTree {
private:
    // each node stores a student and its height in the tree
    struct Node {
        Student* student;
        Node* left;
        Node* right;
        int height; // height of this node (leaf = 1)

        Node(Student* s) : student(s), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;
    int rotationCount; // how many rotations were done (for stats)

    // get height of a node (0 if null)
    int getHeight(Node* node) {
        return node ? node->height : 0;
    }

    // balance factor = left height - right height
    // if > 1 or < -1, tree is unbalanced and needs rotation
    int getBalance(Node* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    // update height of a node based on its children
    void updateHeight(Node* node) {
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }

    // right rotate - fixes left-left case
    //      y              x
    //     / \            / \
    //    x   T3   =>   T1  y
    //   / \               / \
    // T1  T2            T2  T3
    Node* rotateRight(Node* y) {
        rotationCount++;
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    // left rotate - fixes right-right case
    //  x                 y
    // / \               / \
    // T1 y       =>    x  T3
    //   / \           / \
    // T2  T3        T1  T2
    Node* rotateLeft(Node* x) {
        rotationCount++;
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    // insert a student into the tree
    // after inserting, check balance and rotate if needed
    Node* insertHelper(Node* node, Student* student) {
        if (node == nullptr)
            return new Node(student);

        // standard BST insert
        if (student->id < node->student->id)
            node->left = insertHelper(node->left, student);
        else if (student->id > node->student->id)
            node->right = insertHelper(node->right, student);
        else
            return node; // duplicate IDs not allowed

        // update height and check balance
        updateHeight(node);
        int balance = getBalance(node);

        // 4 cases of imbalance:

        // left-left case
        if (balance > 1 && student->id < node->left->student->id)
            return rotateRight(node);

        // right-right case
        if (balance < -1 && student->id > node->right->student->id)
            return rotateLeft(node);

        // left-right case
        if (balance > 1 && student->id > node->left->student->id) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // right-left case
        if (balance < -1 && student->id < node->right->student->id) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // find the node with smallest ID in a subtree
    Node* findMin(Node* node) {
        while (node->left)
            node = node->left;
        return node;
    }

    // remove a student by ID from the tree
    // after removing, check balance and rotate if needed
    Node* removeHelper(Node* node, int id) {
        if (node == nullptr)
            return nullptr;

        // standard BST delete
        if (id < node->student->id)
            node->left = removeHelper(node->left, id);
        else if (id > node->student->id)
            node->right = removeHelper(node->right, id);
        else {
            // found the node to delete
            if (node->left == nullptr || node->right == nullptr) {
                Node* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            // node has 2 children - replace with smallest in right subtree
            Node* temp = findMin(node->right);
            node->student = temp->student;
            node->right = removeHelper(node->right, temp->student->id);
        }

        if (node == nullptr)
            return nullptr;

        // update height and check balance
        updateHeight(node);
        int balance = getBalance(node);

        // 4 cases again
        if (balance > 1 && getBalance(node->left) >= 0)
            return rotateRight(node);
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && getBalance(node->right) <= 0)
            return rotateLeft(node);
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    void clear(Node* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

public:
    AVLTree() : root(nullptr), rotationCount(0) {}

    ~AVLTree() {
        clear(root);
    }

    // insert student - always O(log n) because of balancing
    void insert(Student* student) {
        root = insertHelper(root, student);
    }

    // remove student by ID - always O(log n)
    void remove(int id) {
        root = removeHelper(root, id);
    }

    // search by ID - always O(log n)
    Student* search(int id) {
        Node* current = root;
        while (current) {
            if (id == current->student->id)
                return current->student;
            else if (id < current->student->id)
                current = current->left;
            else
                current = current->right;
        }
        return nullptr;
    }

    // how many rotations happened (shown on dashboard)
    int rotations() {
        return rotationCount;
    }
};

#endif
