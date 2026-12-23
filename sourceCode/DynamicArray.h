
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include "Product.h"

class DynamicArray
{
private:
    Product* arr;
    int capacity;
    int size;

    // Increase array capacity when full
    void resize()
    {
        capacity = capacity * 2;

        Product* newArr = new Product[capacity];

        for (int i = 0; i < size; i++)
        {
            newArr[i] = arr[i];
        }

        delete[] arr;
        arr = newArr;
    }

public:

    // Constructor
    DynamicArray()
    {
        capacity = 2;
        size = 0;
        arr = new Product[capacity];
    }

    // Destructor
    ~DynamicArray()
    {
        delete[] arr;
    }

    // Insert a product
    void addProduct(Product p)
    {
        if (size == capacity)
        {
            resize();
        }

        arr[size] = p;
        size++;
    }

    // Search product using ID
    int searchProduct(int id)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i].productID == id)
            {
                return i;
            }
        }

        return -1;
    }

    // Delete product
    void deleteProduct(int id, bool showMessage = true)
    {
        int index = searchProduct(id);

        if (index == -1)
        {
            if (showMessage)
                cout << "Product not found!" << endl;
            return;
        }

        for (int i = index; i < size - 1; i++)
        {
            arr[i] = arr[i + 1];
        }

        size--;
        if (showMessage)
            cout << "Product deleted successfully!" << endl;
    }

    // Update product stock
    void updateStock(int id, int newStock, bool showMessage = true)
    {
        int index = searchProduct(id);

        if (index == -1)
        {
            if(showMessage)
            cout << "Product not found!" << endl;
            return;
        }

        arr[index].stock = newStock;

        if(showMessage)
        cout << "Stock updated successfully!" << endl;
    }

    // Display all products
    void displayProducts()
    {
        for (int i = 0; i < size; i++)
        {
            cout << arr[i].productID << " "
                << arr[i].productName << " "
                << arr[i].category << " "
                << arr[i].price << " "
                << arr[i].stock << endl;
        }
    }

    long long getMemoryUsage() const
    {
        return sizeof(*this) + capacity * sizeof(Product);
    }

    int getSize()
    {
        return size;
    }

    int getCapacity()
    {
        return capacity;
    }
};

#endif
