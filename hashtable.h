#ifndef TASK3_21_DPSA_UNIVERSITY_HASHTABLE_H
#define TASK3_21_DPSA_UNIVERSITY_HASHTABLE_H

#include <iostream>
#include <vector>

using namespace std;

struct HashElement {
    unsigned int key;
    unsigned int variant;
    bool isFree = true;
    bool collision = false;

    HashElement() : key(key), variant(variant) {}
};

class HashTable {
public:
    HashElement* table;
    int table_size;

    HashTable(int size);
    ~HashTable();

    int hash1(unsigned int key) { return key % table_size; }

    int hash2(unsigned int key) { return 1 + (key % (table_size - 1)); }

    bool insert(unsigned int key, unsigned int variant);

    bool remove(unsigned int key);

    unsigned int search(unsigned int key);

    void print();

    void rehash();
};

#endif //TASK3_21_DPSA_UNIVERSITY_HASHTABLE_H
