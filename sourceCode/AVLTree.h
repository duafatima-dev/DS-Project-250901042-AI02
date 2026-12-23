
#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include "Product.h"

using namespace std;

class AVLTree
{
private:

    struct Node
    {
        Product data;
        Node* left;
        Node* right;
        int height;

        Node(Product p)
        {
            data = p;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    Node* root = nullptr;

    // Get height of a node
    int getHeight(Node* node)
    {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    // Find maximum value
    int maxValue(int a, int b)
    {
        return (a > b) ? a : b;
    }

    // Calculate balance factor
    int getBalance(Node* node)
    {
        if (node == nullptr)
            return 0;

        return getHeight(node->left) -
            getHeight(node->right);
    }

    // Right rotation
    Node* rightRotate(Node* y)
    {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + maxValue(
            getHeight(y->left),
            getHeight(y->right));

        x->height = 1 + maxValue(
            getHeight(x->left),
            getHeight(x->right));

        return x;
    }

    // Left rotation
    Node* leftRotate(Node* x)
    {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + maxValue(
            getHeight(x->left),
            getHeight(x->right));

        y->height = 1 + maxValue(
            getHeight(y->left),
            getHeight(y->right));

        return y;
    }

    // Insert a node
    Node* insert(Node* node, Product p)
    {
        if (node == nullptr)
            return new Node(p);

        if (p.productID < node->data.productID)
            node->left = insert(node->left, p);

        else if (p.productID > node->data.productID)
            node->right = insert(node->right, p);

        else
            return node;

        node->height = 1 + maxValue(
            getHeight(node->left),
            getHeight(node->right));

        int balance = getBalance(node);

        // Left Left
        if (balance > 1 &&
            p.productID < node->left->data.productID)
            return rightRotate(node);

        // Right Right
        if (balance < -1 &&
            p.productID > node->right->data.productID)
            return leftRotate(node);

        // Left Right
        if (balance > 1 &&
            p.productID > node->left->data.productID)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Left
        if (balance < -1 &&
            p.productID < node->right->data.productID)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Search for a node
    Node* search(Node* node, int id)
    {
        if (node == nullptr ||
            node->data.productID == id)
            return node;

        if (id < node->data.productID)
            return search(node->left, id);

        return search(node->right, id);
    }

    // Find smallest node
    Node* minimumNode(Node* node)
    {
        Node* current = node;

        while (current->left != nullptr)
            current = current->left;

        return current;
    }

    // Delete a node and rebalance tree
    Node* deleteNode(Node* node, int id)
    {
        if (node == nullptr)
            return nullptr;

        if (id < node->data.productID)
            node->left = deleteNode(node->left, id);

        else if (id > node->data.productID)
            node->right = deleteNode(node->right, id);

        else
        {
            if (node->left == nullptr ||
                node->right == nullptr)
            {
                Node* temp = (node->left != nullptr)
                    ? node->left : node->right;

                if (temp == nullptr)
                {
                    delete node;
                    return nullptr;
                }
                else
                {
                    Node* oldNode = node;
                    node = temp;
                    delete oldNode;
                }
            }
            else
            {
                Node* temp = minimumNode(node->right);

                node->data = temp->data;

                node->right = deleteNode(
                    node->right,
                    temp->data.productID);
            }
        }

        if (node == nullptr)
            return nullptr;

        node->height = 1 + maxValue(
            getHeight(node->left),
            getHeight(node->right));

        int balance = getBalance(node);

        // Left Left
        if (balance > 1 &&
            getBalance(node->left) >= 0)
            return rightRotate(node);

        // Left Right
        if (balance > 1 &&
            getBalance(node->left) < 0)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Right Right
        if (balance < -1 &&
            getBalance(node->right) <= 0)
            return leftRotate(node);

        // Right Left
        if (balance < -1 &&
            getBalance(node->right) > 0)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Free memory
    void destroyTree(Node* node)
    {
        if (node == nullptr)
            return;

        destroyTree(node->left);
        destroyTree(node->right);

        delete node;
    }

    // Count total nodes in the tree
    int countNodes(Node* node) const
    {
        if (node == nullptr)
            return 0;

        return 1 + countNodes(node->left)
            + countNodes(node->right);
    }

public:
    // Calculate estimated memory usage
    long long getMemoryUsage() const
    {
        return sizeof(*this)
            + (long long)countNodes(root) * sizeof(Node);
    }

    // Constructor
    AVLTree()
    {
        root = nullptr;
    }

    // Prevent accidental copying of the tree
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Destructor
    ~AVLTree()
    {
        destroyTree(root);
    }

    // Insert product
    void insertProduct(Product p)
    {
        root = insert(root, p);
    }

    // Search product
    Product* searchProduct(int id)
    {
        Node* result = search(root, id);

        if (result == nullptr)
            return nullptr;

        return &result->data;
    }

    // Delete product
    void deleteProduct(int id, bool showMessage = true)
    {
        if (search(root, id) == nullptr)
        {
            if(showMessage)
            cout << "Product not found!" << endl;
            return;
        }

        root = deleteNode(root, id);

        if(showMessage)
        cout << "Product deleted successfully!" << endl;
    }

    // Update stock
    void updateStock(int id, int newStock, bool showMessage = true)
    {
        Product* p = searchProduct(id);

        if (p == nullptr)
        {
            if(showMessage)
            cout << "Product not found!" << endl;
            return;
        }

        p->stock = newStock;

        if(showMessage)
        cout << "Stock updated successfully!" << endl;
    }
};

#endif
