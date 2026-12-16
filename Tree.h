#pragma once
//  Tree.h  -  Binary Search Tree of score entries, ordered by time
//  insert / rank : average O(log n), worst O(n) (if scores arrive already sorted)
//  in-order traversal : O(n) and gives the scores in ascending order.
//  Every node also stores the size of its subtree so a rank query does not have
//  to visit every node.  All the work is done recursively.
#include "Sorting.h"

struct TreeNode {
    ScoreEntry data;
    TreeNode* left;
    TreeNode* right;
    int size;               // number of nodes in the subtree rooted here

    TreeNode(const ScoreEntry& e) : data(e), left(nullptr), right(nullptr), size(1) {}
};

class ScoreTree {
private:
    TreeNode* root;
    ScoreTree(const ScoreTree&);
    ScoreTree& operator=(const ScoreTree&);

    static int sizeOf(TreeNode* n) { return n ? n->size : 0; }

    TreeNode* insertRec(TreeNode* node, const ScoreEntry& e) {
        if (node == nullptr) return new TreeNode(e);             // base case
        if (e.time < node->data.time) node->left = insertRec(node->left, e);
        else                          node->right = insertRec(node->right, e);
        node->size = 1 + sizeOf(node->left) + sizeOf(node->right);
        return node;
    }

    void inorderRec(TreeNode* node, ScoreEntry* out, int& idx) const {
        if (node == nullptr) return;
        inorderRec(node->left, out, idx);       // 1) everything faster
        out[idx++] = node->data;                // 2) this node
        inorderRec(node->right, out, idx);      // 3) everything slower
    }

    int heightRec(TreeNode* node) const {
        if (node == nullptr) return 0;
        int l = heightRec(node->left), r = heightRec(node->right);
        return 1 + (l > r ? l : r);
    }

    int countLessRec(TreeNode* node, double t) const {
        if (node == nullptr) return 0;
        if (t <= node->data.time) return countLessRec(node->left, t);
        return 1 + sizeOf(node->left) + countLessRec(node->right, t);
    }

    void destroyRec(TreeNode* node) {
        if (node == nullptr) return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    ScoreTree() : root(nullptr) {}
    ~ScoreTree() { destroyRec(root); }

    void insert(const ScoreEntry& e) { root = insertRec(root, e); }
    int size() const { return sizeOf(root); }
    int height() const { return heightRec(root); }

    // fills out[] (must hold size() items) in ascending time order
    void toSortedArray(ScoreEntry* out) const { int idx = 0; inorderRec(root, out, idx); }

    // 1-based rank of a time: 1 + number of strictly faster times
    int rankOf(double t) const { return countLessRec(root, t) + 1; }
};
