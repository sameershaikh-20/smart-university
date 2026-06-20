#ifndef BST_H
#define BST_H

// Forward declaration - Course struct is defined in structures.h
struct Course;

// Binary Search Tree - stores courses sorted by their ID
// every node has at most 2 children (left = smaller, right = larger)
// search takes O(log n) time if tree is balanced
// but can become O(n) if we insert in sorted order
//
// Key concepts for viva:
//   - Left child < parent < right child (for all nodes)
//   - In-order traversal gives sorted order
//   - Search: compare with current, go left or right
//   - Insert: find correct position, add new node
//   - Delete: 3 cases (leaf, 1 child, 2 children)
//
// Why use BST over array:
//   - Insert/delete O(log n) vs O(n) for array
//   - Search O(log n) vs O(n) for unsorted array
class BST {
private:
    // each node in the tree holds a course pointer
    // left child has smaller ID, right child has larger ID
    struct Node {
        Course* course;
        Node* left;
        Node* right;

        Node(Course* c) : course(c), left(nullptr), right(nullptr) {}
    };

    Node* root;

    // helper to insert a course at the right position
    // smaller ID goes to left, larger goes to right
    Node* insertHelper(Node* node, Course* course) {
        if (node == nullptr)
            return new Node(course);

        if (course->id < node->course->id)
            node->left = insertHelper(node->left, course);
        else if (course->id > node->course->id)
            node->right = insertHelper(node->right, course);

        return node;
    }

    // helper to delete all nodes (called by destructor)
    void clear(Node* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

public:
    BST() : root(nullptr) {}

    ~BST() {
        clear(root);
    }

    // insert a course - O(log n) average, O(n) worst
    void insert(Course* course) {
        root = insertHelper(root, course);
    }

    // search for a course by ID - O(log n) average
    // uses while loop instead of recursion (faster, no stack overflow)
    Course* search(int id) {
        Node* current = root;
        while (current != nullptr) {
            if (id == current->course->id)
                return current->course;
            else if (id < current->course->id)
                current = current->left;
            else
                current = current->right;
        }
        return nullptr;
    }
};

#endif
