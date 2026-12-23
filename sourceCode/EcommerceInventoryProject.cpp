#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Product.h"
#include "DynamicArray.h"
#include "AVLTree.h"
#include "HashTable.h"
#include <chrono>

using namespace std;

int main()
{
    // STEP 1: Generate dataset
    ofstream file("products.csv");

    if (!file.is_open())
    {
        cout << "Error creating dataset!" << endl;
        return 1;
    }

    string categories[] = {
        "Electronics",
        "Clothing",
        "Books",
        "Home",
        "Sports"
    };

    file << "ID,Name,Category,Price,Stock\n";

    for (int i = 1; i <= 100000; i++)
    {
        Product p;

        p.productID = 1000 + i;
        p.productName = "Product_" + to_string(i);
        p.category = categories[i % 5];
        p.price = 100 + (i % 50000);
        p.stock = 1 + (i % 100);

        file << p.productID << ","
            << p.productName << ","
            << p.category << ","
            << p.price << ","
            << p.stock << "\n";
    }

    file.close();

    cout << "Dataset generated successfully!" << endl;

    // STEP 2: Load dataset into Dynamic Array

    DynamicArray products;

    ifstream inputFile("products.csv");

    if (!inputFile.is_open())
    {
        cout << "Error opening dataset!" << endl;
        return 1;
    }

    string line;

    // Skip CSV heading
    getline(inputFile, line);
    AVLTree avl;
    HashTable hashTable;

    while (getline(inputFile, line))
    {
        stringstream ss(line);
        string id, name, category, price, stock;

        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, category, ',');
        getline(ss, price, ',');
        getline(ss, stock, ',');

        Product p;

        p.productID = stoi(id);
        p.productName = name;
        p.category = category;
        p.price = stod(price);
        p.stock = stoi(stock);

        products.addProduct(p);
        avl.insertProduct(p);
        hashTable.insertProduct(p);
    }

    inputFile.close();

    // STEP 3: Display dataset information

    cout << "\nDataset loaded into Dynamic Array!" << endl;
    cout << "Total products: " << products.getSize() << endl;
    cout << "Array capacity: " << products.getCapacity() << endl;

    // STEP 4: Test searching

    int searchID = 50100;

    int result = products.searchProduct(searchID);

    if (result != -1)
    {
        cout << "\nProduct found!" << endl;
        cout << "Product ID: " << searchID << endl;
        cout << "Array index: " << result << endl;
    }
    else
    {
        cout << "\nProduct not found!" << endl;
    }

    // Test AVL Tree searching

    Product* found = avl.searchProduct(50100);

    if (found != nullptr)
    {
        cout << "\nAVL Tree Search Successful!" << endl;
        cout << "Product ID: " << found->productID << endl;
        cout << "Product Name: " << found->productName << endl;
    }
    else
    {
        cout << "\nProduct not found in AVL Tree!" << endl;
    }

    Product* hashFound = hashTable.searchProduct(50100);

    if (hashFound != nullptr)
    {
        cout << "\nHash Table Search Successful!" << endl;
        cout << "Product Name: " << hashFound->productName << endl;
    }
    else
    {
        cout << "\nProduct not found in Hash Table!" << endl;
    }


    // STEP 5: Benchmark all three data structures

    cout << "\nStarting Benchmark..." << endl;

    const int operations = 5000;

    ofstream benchmarkFile("benchmark_results.csv");

    benchmarkFile << "Data Structure,Operations,"
        << "Total Time (ms),Average Latency (us)\n";

    // Dynamic Array Benchmark

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < operations; i++)
    {
        int id = 1001 + (i * 19) % 100000;
        products.searchProduct(id);
    }

    auto end = chrono::high_resolution_clock::now();

    double arrayTime =
        chrono::duration<double, milli>(end - start).count();

    benchmarkFile << "Dynamic Array,"
        << operations << ","
        << arrayTime << ","
        << (arrayTime * 1000 / operations) << "\n";


    // AVL Tree Benchmark

    start = chrono::high_resolution_clock::now();

    for (int i = 0; i < operations; i++)
    {
        int id = 1001 + (i * 19) % 100000;
        avl.searchProduct(id);
    }

    end = chrono::high_resolution_clock::now();

    double avlTime =
        chrono::duration<double, milli>(end - start).count();

    benchmarkFile << "AVL Tree,"
        << operations << ","
        << avlTime << ","
        << (avlTime * 1000 / operations) << "\n";


    // Hash Table Benchmark

    start = chrono::high_resolution_clock::now();

    for (int i = 0; i < operations; i++)
    {
        int id = 1001 + (i * 19) % 100000;
        hashTable.searchProduct(id);
    }

    end = chrono::high_resolution_clock::now();

    double hashTime =
        chrono::duration<double, milli>(end - start).count();

    benchmarkFile << "Hash Table,"
        << operations << ","
        << hashTime << ","
        << (hashTime * 1000 / operations) << "\n";

    benchmarkFile.close();

    cout << "\nBenchmark completed!" << endl;
    cout << "Results saved in benchmark_results.csv" << endl;

    cout << "\nPerformance Comparison:" << endl;

    cout << "Dynamic Array: " << arrayTime << " ms" << endl;
    cout << "AVL Tree: " << avlTime << " ms" << endl;
    cout << "Hash Table: " << hashTime << " ms" << endl;

    cout << "\nTesting Hash Table Operations:" << endl;

    hashTable.updateStock(50100, 250);

    Product* updated = hashTable.searchProduct(50100);

    if (updated != nullptr)
        cout << "Updated stock: " << updated->stock << endl;

    hashTable.deleteProduct(50100);

    Product* deleted = hashTable.searchProduct(50100);

    if (deleted == nullptr)
        cout << "Deletion verified successfully!" << endl;

    cout << "\nTesting AVL Tree Operations:" << endl;

    avl.updateStock(50101, 300);

    Product* avlUpdated = avl.searchProduct(50101);

    if (avlUpdated != nullptr)
        cout << "Updated stock: " << avlUpdated->stock << endl;

    avl.deleteProduct(50101);

    if (avl.searchProduct(50101) == nullptr)
        cout << "AVL deletion verified!" << endl;


    // STEP 6: Multi-size performance testing

    cout << "\nStarting Multi-Size Stress Testing..." << endl;

    int datasetSizes[] = { 10000, 25000, 50000, 100000 };

    ofstream stressFile("stress_test_results.csv");

    stressFile << "Dataset Size,Data Structure,"
        << "Insertion Time (ms),Search Time (ms)\n";

    for (int size : datasetSizes)
    {
        cout << "\nTesting " << size << " products..." << endl;

        DynamicArray testArray;
        AVLTree testAVL;
        HashTable testHash;

        string line;
        Product p;

        // Dynamic Array insertion test
        ifstream file1("products.csv");
        getline(file1, line);

        auto start = chrono::steady_clock::now();

        for (int i = 0; i < size; i++)
        {
            getline(file1, line);
            stringstream ss(line);

            string id, name, category, price, stock;

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, category, ',');
            getline(ss, price, ',');
            getline(ss, stock, ',');

            p.productID = stoi(id);
            p.productName = name;
            p.category = category;
            p.price = stod(price);
            p.stock = stoi(stock);

            testArray.addProduct(p);
        }

        auto end = chrono::steady_clock::now();

        double arrayInsert =
            chrono::duration<double, milli>(end - start).count();

        file1.close();

        // AVL Tree insertion test
        ifstream file2("products.csv");
        getline(file2, line);

        start = chrono::steady_clock::now();

        for (int i = 0; i < size; i++)
        {
            getline(file2, line);
            stringstream ss(line);

            string id, name, category, price, stock;

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, category, ',');
            getline(ss, price, ',');
            getline(ss, stock, ',');

            p.productID = stoi(id);
            p.productName = name;
            p.category = category;
            p.price = stod(price);
            p.stock = stoi(stock);

            testAVL.insertProduct(p);
        }

        end = chrono::steady_clock::now();

        double avlInsert =
            chrono::duration<double, milli>(end - start).count();

        file2.close();

        // Hash Table insertion test
        ifstream file3("products.csv");
        getline(file3, line);

        start = chrono::steady_clock::now();

        for (int i = 0; i < size; i++)
        {
            getline(file3, line);
            stringstream ss(line);

            string id, name, category, price, stock;

            getline(ss, id, ',');
            getline(ss, name, ',');
            getline(ss, category, ',');
            getline(ss, price, ',');
            getline(ss, stock, ',');

            p.productID = stoi(id);
            p.productName = name;
            p.category = category;
            p.price = stod(price);
            p.stock = stoi(stock);

            testHash.insertProduct(p);
        }

        end = chrono::steady_clock::now();

        double hashInsert =
            chrono::duration<double, milli>(end - start).count();

        file3.close();

        // Search testing
        const int searchOperations = 5000;

        start = chrono::steady_clock::now();

        for (int i = 0; i < searchOperations; i++)
        {
            int id = 1001 + (i * 19) % size;
            testArray.searchProduct(id);
        }

        end = chrono::steady_clock::now();

        double arraySearch =
            chrono::duration<double, milli>(end - start).count();

        start = chrono::steady_clock::now();

        for (int i = 0; i < searchOperations; i++)
        {
            int id = 1001 + (i * 19) % size;
            testAVL.searchProduct(id);
        }

        end = chrono::steady_clock::now();

        double avlSearch =
            chrono::duration<double, milli>(end - start).count();

        start = chrono::steady_clock::now();

        for (int i = 0; i < searchOperations; i++)
        {
            int id = 1001 + (i * 19) % size;
            testHash.searchProduct(id);
        }

        end = chrono::steady_clock::now();

        double hashSearch =
            chrono::duration<double, milli>(end - start).count();

        // Save results
        stressFile << size << ",Dynamic Array,"
            << arrayInsert << "," << arraySearch << "\n";

        stressFile << size << ",AVL Tree,"
            << avlInsert << "," << avlSearch << "\n";

        stressFile << size << ",Hash Table,"
            << hashInsert << "," << hashSearch << "\n";

        cout << "Dataset completed: " << size << endl;
    }

    stressFile.close();

    cout << "\nMulti-Size Testing Completed!" << endl;
    cout << "Results saved in stress_test_results.csv" << endl;


    // STEP 7: Mixed Operation Stress Testing

    cout << "\nStarting Mixed Operation Testing..." << endl;

    const int testCount = 2500;

    // Create three fresh data structures
    DynamicArray mixedArray;
    AVLTree mixedAVL;
    HashTable mixedHash;

    // Load 10,000 products into each structure
    for (int i = 1; i <= 10000; i++)
    {
        Product p;
        p.productID = 300000 + i;
        p.productName = "TestProduct_" + to_string(i);
        p.category = "Electronics";
        p.price = 100 + i;
        p.stock = 50;

        mixedArray.addProduct(p);
        mixedAVL.insertProduct(p);
        mixedHash.insertProduct(p);
    }

    auto startMixed = chrono::steady_clock::now();
    auto endMixed = chrono::steady_clock::now();

    // INSERTION TESTING

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
    {
        Product p;
        p.productID = 400000 + i;
        p.productName = "NewProduct_" + to_string(i);
        p.category = "Books";
        p.price = 200;
        p.stock = 100;

        mixedArray.addProduct(p);
    }

    endMixed = chrono::steady_clock::now();

    double arrayInsertTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
    {
        Product p;
        p.productID = 400000 + i;
        p.productName = "NewProduct_" + to_string(i);
        p.category = "Books";
        p.price = 200;
        p.stock = 100;

        mixedAVL.insertProduct(p);
    }

    endMixed = chrono::steady_clock::now();

    double avlInsertTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
    {
        Product p;
        p.productID = 400000 + i;
        p.productName = "NewProduct_" + to_string(i);
        p.category = "Books";
        p.price = 200;
        p.stock = 100;

        mixedHash.insertProduct(p);
    }

    endMixed = chrono::steady_clock::now();

    double hashInsertTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    // SEARCH TESTING

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedArray.searchProduct(300000 + i);

    endMixed = chrono::steady_clock::now();

    double arraySearchTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedAVL.searchProduct(300000 + i);

    endMixed = chrono::steady_clock::now();

    double avlSearchTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedHash.searchProduct(300000 + i);

    endMixed = chrono::steady_clock::now();

    double hashSearchTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    // STOCK UPDATE TESTING

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedArray.updateStock(300000 + i, 100, false);

    endMixed = chrono::steady_clock::now();

    double arrayUpdateTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedAVL.updateStock(300000 + i, 100, false);

    endMixed = chrono::steady_clock::now();

    double avlUpdateTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedHash.updateStock(300000 + i, 100, false);

    endMixed = chrono::steady_clock::now();

    double hashUpdateTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    // DELETION TESTING

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedArray.deleteProduct(300000 + i, false);

    endMixed = chrono::steady_clock::now();

    double arrayDeleteTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedAVL.deleteProduct(300000 + i, false);

    endMixed = chrono::steady_clock::now();

    double avlDeleteTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    startMixed = chrono::steady_clock::now();

    for (int i = 1; i <= testCount; i++)
        mixedHash.deleteProduct(300000 + i, false);

    endMixed = chrono::steady_clock::now();

    double hashDeleteTime =
        chrono::duration<double, milli>(endMixed - startMixed).count();

    // SAVE RESULTS WITH THROUGHPUT

    ofstream mixedFile("mixed_operation_results.csv");

    if (!mixedFile.is_open())
    {
        cout << "Error creating mixed benchmark file!" << endl;
        return 1;
    }

    mixedFile << "Data Structure,Operation,Count,Time (ms),Throughput (ops/sec)\n";

    mixedFile << "Dynamic Array,Insertion,2500," << arrayInsertTime << "," << (2500 * 1000.0 / arrayInsertTime) << "\n";
    mixedFile << "AVL Tree,Insertion,2500," << avlInsertTime << "," << (2500 * 1000.0 / avlInsertTime) << "\n";
    mixedFile << "Hash Table,Insertion,2500," << hashInsertTime << "," << (2500 * 1000.0 / hashInsertTime) << "\n";

    mixedFile << "Dynamic Array,Search,2500," << arraySearchTime << "," << (2500 * 1000.0 / arraySearchTime) << "\n";
    mixedFile << "AVL Tree,Search,2500," << avlSearchTime << "," << (2500 * 1000.0 / avlSearchTime) << "\n";
    mixedFile << "Hash Table,Search,2500," << hashSearchTime << "," << (2500 * 1000.0 / hashSearchTime) << "\n";

    mixedFile << "Dynamic Array,Stock Update,2500," << arrayUpdateTime << "," << (2500 * 1000.0 / arrayUpdateTime) << "\n";
    mixedFile << "AVL Tree,Stock Update,2500," << avlUpdateTime << "," << (2500 * 1000.0 / avlUpdateTime) << "\n";
    mixedFile << "Hash Table,Stock Update,2500," << hashUpdateTime << "," << (2500 * 1000.0 / hashUpdateTime) << "\n";

    mixedFile << "Dynamic Array,Deletion,2500," << arrayDeleteTime << "," << (2500 * 1000.0 / arrayDeleteTime) << "\n";
    mixedFile << "AVL Tree,Deletion,2500," << avlDeleteTime << "," << (2500 * 1000.0 / avlDeleteTime) << "\n";
    mixedFile << "Hash Table,Deletion,2500," << hashDeleteTime << "," << (2500 * 1000.0 / hashDeleteTime) << "\n";

    mixedFile.close();

    cout << "\nMixed Operation Testing Completed!" << endl;
    cout << "Total operations per structure: 10000" << endl;
    cout << "Results saved in mixed_operation_results.csv" << endl;


    // STEP 8: Memory Usage Comparison

    cout << "\nStarting Memory Usage Testing..." << endl;

    ofstream memoryFile("memory_usage_results.csv");

    if (!memoryFile.is_open())
    {
        cout << "Error creating memory usage file!" << endl;
        return 1;
    }

    memoryFile << "Data Structure,Estimated Memory (Bytes),"
        << "Estimated Memory (KB)\n";

    long long arrayMemory = products.getMemoryUsage();
    long long avlMemory = 0;
    long long hashMemory = 0;

    // Measure memory using the three main structures
    avlMemory = avl.getMemoryUsage();
    hashMemory = hashTable.getMemoryUsage();

    memoryFile << "Dynamic Array," << arrayMemory
        << "," << arrayMemory / 1024.0 << "\n";

    memoryFile << "AVL Tree," << avlMemory
        << "," << avlMemory / 1024.0 << "\n";

    memoryFile << "Hash Table," << hashMemory
        << "," << hashMemory / 1024.0 << "\n";

    memoryFile.close();

    cout << "\nMemory Usage Testing Completed!" << endl;
    cout << "Dynamic Array: " << arrayMemory / 1024.0 << " KB" << endl;
    cout << "AVL Tree: " << avlMemory / 1024.0 << " KB" << endl;
    cout << "Hash Table: " << hashMemory / 1024.0 << " KB" << endl;

    cout << "Results saved in memory_usage_results.csv" << endl;


    return 0;
}