#pragma once

#include "DataStructures/TQueue.hpp"

template <typename T> struct TBSTNode {
    T *data = nullptr;
    TBSTNode *left = nullptr;
    TBSTNode *right = nullptr;
};

template <typename T> struct TAVLNode {
    T *data = nullptr;
    TAVLNode *left = nullptr;
    TAVLNode *right = nullptr;
    int height = 0;
};

// Generic helper to find a link to a node in a binary tree.
// Returns a pointer to the link that points to the node with the given key, or
// a pointer to the link where a node can be inserted for that key.
// Assumes data defines operator< for comparison with unsigned int keys.
template <typename Link> static Link FindLink(Link link, unsigned int key) {
    while (*link != nullptr) {
        if (key < *(*link)->data) {
            link = &(*link)->left;
        } else if (*(*link)->data < key) {
            link = &(*link)->right;
        } else {
            break;
        }
    }
    return link;
}

template <typename Node, typename TraverseFunc>
void TraverseInorder(const Node *node, TraverseFunc &FAction) {
    if (!node)
        return;
    TraverseInorder(node->left, FAction);
    FAction(*node->data);
    TraverseInorder(node->right, FAction);
}

template <typename Node, typename TraverseFunc>
void TraversePreorder(const Node *node, TraverseFunc &FAction) {
    if (!node)
        return;
    FAction(*node->data);
    TraversePreorder(node->left, FAction);
    TraversePreorder(node->right, FAction);
}

template <typename Node, typename TraverseFunc>
void TraversePostorder(const Node *node, TraverseFunc &FAction) {
    if (!node)
        return;
    TraversePostorder(node->left, FAction);
    TraversePostorder(node->right, FAction);
    FAction(*node->data);
}

template <typename Node, typename TraverseFunc>
void TraverseLevelOrder(const Node *root, TraverseFunc &FAction) {
    if (!root)
        return;

    TQueue<const Node> nodesToVisit; // TQueue is non-owning.
    nodesToVisit.Enqueue(root);

    while (!nodesToVisit.IsEmpty()) {
        const Node *nextNode = nodesToVisit.Dequeue();

        FAction(*nextNode->data);
        if (nextNode->left)
            nodesToVisit.Enqueue(nextNode->left);
        if (nextNode->right)
            nodesToVisit.Enqueue(nextNode->right);
    }
}

template <typename Node> void DestroyTree(Node *node, bool isOwner) {
    if (!node)
        return;

    DestroyTree(node->left, isOwner);
    DestroyTree(node->right, isOwner);

    if (isOwner)
        delete node->data;
    delete node;
}

template <typename T> class BinarySearchTree {
    using Node = TBSTNode<T>;
    using Link = Node **;

  public:
    BinarySearchTree(bool isOwner = true) : m_isOwner(isOwner) {}
    BinarySearchTree(const BinarySearchTree &) = delete;
    BinarySearchTree &operator=(const BinarySearchTree &) = delete;

    ~BinarySearchTree() { DestroyTree(m_root, m_isOwner); }

    bool Insert(unsigned int key, T *data) {
        if (!data || key < *data || *data < key)
            return false;

        Link link = FindLink(&m_root, key);

        if (*link != nullptr)
            return false; // Already in the tree.

        *link = new Node{data};
        return true;
    }

    bool Delete(unsigned int key) {
        Link link = FindLink(&m_root, key);
        Node *node = *link;

        if (node == nullptr)
            return false;

        if (node->left == nullptr) {
            *link = node->right;
        } else if (node->right == nullptr) {
            *link = node->left;
        } else {
            // Find and detach the smallest node in the right subtree.
            Link successorLink = &node->right;
            while ((*successorLink)->left != nullptr)
                successorLink = &(*successorLink)->left;

            Node *successor = *successorLink;
            *successorLink = successor->right;

            successor->left = node->left;
            successor->right = node->right;
            *link = successor;
        }

        if (m_isOwner)
            delete node->data;
        delete node;
        return true;
    }

    T *Search(unsigned int key) const {
        auto link = FindLink(&m_root, key);
        return *link ? (*link)->data : nullptr;
    }

    template <typename TraverseFunc> void Inorder(TraverseFunc action) const {
        TraverseInorder(m_root, action);
    }

    template <typename TraverseFunc> void Preorder(TraverseFunc action) const {
        TraversePreorder(m_root, action);
    }

    template <typename TraverseFunc> void Postorder(TraverseFunc action) const {
        TraversePostorder(m_root, action);
    }

    template <typename TraverseFunc>
    void LevelOrder(TraverseFunc action) const {
        TraverseLevelOrder(m_root, action);
    }

    // Find height with simple recursion.
    int GetTreeHeight() const { return CalculateHeight(m_root); }

  private:
    static int CalculateHeight(const Node *node) {
        if (!node)
            return -1;

        int left = CalculateHeight(node->left);
        int right = CalculateHeight(node->right);
        return 1 + (left > right ? left : right);
    }

    Node *m_root = nullptr;
    bool m_isOwner = true;
};

template <typename T> class AVLTree {
    using Node = TAVLNode<T>;
    using Link = Node **;

  public:
    AVLTree(bool isOwner = true) : m_isOwner(isOwner) {}
    AVLTree(const AVLTree &) = delete;
    AVLTree &operator=(const AVLTree &) = delete;

    ~AVLTree() { DestroyTree(m_root, m_isOwner); }

    // Key must match the data's value for comparison (operator<).
    bool Insert(unsigned int key, T *data) {
        if (!data || key < *data || *data < key)
            return false;

        return InsertNode(&m_root, key, data);
    }

    bool Delete(unsigned int key) { return DeleteNode(&m_root, key); }

    T *Search(unsigned int key) const {
        auto link = FindLink(&m_root, key);
        return *link ? (*link)->data : nullptr;
    }

    template <typename TraverseFunc> void Inorder(TraverseFunc FAction) const {
        TraverseInorder(m_root, FAction);
    }

    template <typename TraverseFunc> void Preorder(TraverseFunc FAction) const {
        TraversePreorder(m_root, FAction);
    }

    template <typename TraverseFunc>
    void Postorder(TraverseFunc FAction) const {
        TraversePostorder(m_root, FAction);
    }

    template <typename TraverseFunc>
    void LevelOrder(TraverseFunc FAction) const {
        TraverseLevelOrder(m_root, FAction);
    }

    // Tree height is stored in m_root->height.
    int GetTreeHeight() const { return m_root ? m_root->height : -1; }

  private:
    static int GetHeight(const Node *node) { return node ? node->height : -1; }

    static int GetBalanceFactor(const Node *node) {
        return node ? GetHeight(node->left) - GetHeight(node->right) : 0;
    };

    static void UpdateHeight(Node *node) {
        int leftHeight = GetHeight(node->left);
        int rightHeight = GetHeight(node->right);
        node->height =
            1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    // Rotates the subtree rooted at the given link to the left.
    static void RotateLeft(Link link) {
        Node *oldRoot = *link;
        Node *newRoot = oldRoot->right;

        oldRoot->right = newRoot->left;
        newRoot->left = oldRoot;
        *link = newRoot;

        UpdateHeight(oldRoot);
        UpdateHeight(newRoot);
    }

    // Rotates the subtree rooted at the given link to the right.
    static void RotateRight(Link link) {
        Node *oldRoot = *link;
        Node *newRoot = oldRoot->left;

        oldRoot->left = newRoot->right;
        newRoot->right = oldRoot;
        *link = newRoot;

        UpdateHeight(oldRoot);
        UpdateHeight(newRoot);
    }

    static void RotateLeftLeft(Link link) { RotateRight(link); }

    static void RotateLeftRight(Link link) {
        RotateLeft(&(*link)->left);
        RotateRight(link);
    }

    static void RotateRightLeft(Link link) {
        RotateRight(&(*link)->right);
        RotateLeft(link);
    }

    static void RotateRightRight(Link link) { RotateLeft(link); }

    // Rebalance if the node is unbalanced.
    static void Rebalance(Link link) {
        int balance = GetBalanceFactor(*link);

        // Left heavy
        if (balance > 1) {
            // Left subtree is right heavy.
            if (GetBalanceFactor((*link)->left) < 0)
                RotateLeftRight(link);
            // Left subtree is left heavy.
            else
                RotateLeftLeft(link);
        }
        // Right heavy
        else if (balance < -1) {
            // Right subtree is left heavy.
            if (GetBalanceFactor((*link)->right) > 0)
                RotateRightLeft(link);
            // Right subtree is right heavy.
            else
                RotateRightRight(link);
        }
    }

    static bool InsertNode(Link link, unsigned int key, T *data) {
        // Suitable link found for new node.
        if (*link == nullptr) {
            *link = new Node{data};
            return true;
        }

        // Keep traversing the tree to find suitable link.
        bool isInserted = false;
        if (key < *(*link)->data) {
            isInserted = InsertNode(&(*link)->left, key, data);
        } else if (*(*link)->data < key) {
            isInserted = InsertNode(&(*link)->right, key, data);
        } else {
            return false; // Already in the tree.
        }

        if (isInserted) {
            UpdateHeight(*link);
            Rebalance(link);
        }
        return isInserted;
    }

    // Detaches the smallest node without deleting its data.
    static Node *DetachMin(Link link) {
        Node *node = *link;

        if (node->left == nullptr) {
            *link = node->right;
            return node;
        }

        Node *minimum = DetachMin(&node->left);
        UpdateHeight(*link);
        Rebalance(link);
        return minimum;
    }

    bool DeleteNode(Link link, unsigned int key) {
        Node *node = *link;
        if (node == nullptr)
            return false;

        bool deleted;

        if (key < *node->data) {
            deleted = DeleteNode(&node->left, key);
        } else if (*node->data < key) {
            deleted = DeleteNode(&node->right, key);
        } else {
            if (node->left == nullptr) {
                *link = node->right;
            } else if (node->right == nullptr) {
                *link = node->left;
            } else {
                Node *successor = DetachMin(&node->right);
                successor->left = node->left;
                successor->right = node->right;
                *link = successor;
            }

            if (m_isOwner)
                delete node->data;
            delete node;
            deleted = true;
        }

        if (deleted && *link != nullptr) {
            UpdateHeight(*link);
            Rebalance(link);
        }

        return deleted;
    }

    Node *m_root = nullptr;
    bool m_isOwner = true;
};
