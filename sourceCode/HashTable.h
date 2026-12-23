
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Product.h"

class HashTable
{
private:

    struct Node
    {
        Product data;
        Node* next;

        Node(Product p)
        {
            data = p;
            next = nullptr;
        }
    };

    Node** table;
    int capacity;

    int hashFunction(int id)
    {
        return id % capacity;
    }

    // Count total nodes in the hash table
    int countNodes() const
    {
        int count = 0;

        for (int i = 0; i < capacity; i++)
        {
            Node* current = table[i];

            while (current != nullptr)
            {
                count++;
                current = current->next;
            }
        }

        return count;
    }

public:

    // Calculate estimated memory usage
    long long getMemoryUsage() const
    {
        return sizeof(*this)
            + (long long)capacity * sizeof(Node*)
            + (long long)countNodes() * sizeof(Node);
    }

    HashTable(int size = 100003)
    {
        capacity = size;

        table = new Node * [capacity];

        for (int i = 0; i < capacity; i++)
        {
            table[i] = nullptr;
        }
    }

    ~HashTable()
    {
        for (int i = 0; i < capacity; i++)
        {
            Node* current = table[i];

            while (current != nullptr)
            {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }

        delete[] table;
    }

    void insertProduct(Product p)
    {
        int index = hashFunction(p.productID);

        Node* newNode = new Node(p);

        newNode->next = table[index];
        table[index] = newNode;
    }

    Product* searchProduct(int id)
    {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != nullptr)
        {
            if (current->data.productID == id)
                return &current->data;

            current = current->next;
        }

        return nullptr;
    }

    // Delete a product
    void deleteProduct(int id, bool showMessage = true)
    {
        int index = hashFunction(id);

        Node* current = table[index];
        Node* previous = nullptr;

        while (current != nullptr)
        {
            if (current->data.productID == id)
            {
                if (previous == nullptr)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                if (showMessage)
                cout << "Product deleted successfully!" << endl;
                return;
            }

            previous = current;
            current = current->next;
        }
        if (showMessage)
        cout << "Product not found!" << endl;
    }

    // Update product stock
    void updateStock(int id, int newStock, bool showMessage = true)
    {
        Product* p = searchProduct(id);

        if (p == nullptr)
        {
            if (showMessage)
                cout << "Product not found!" << endl;

            return;
        }

        p->stock = newStock;

        if (showMessage)
            cout << "Stock updated successfully!" << endl;
    }
};

#endif

