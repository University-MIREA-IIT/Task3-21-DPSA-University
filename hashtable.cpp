#include "hashtable.h"

HashTable::HashTable(int size) : table_size(size) {
    table = new HashElement[table_size]();
}

HashTable::~HashTable() {
    delete[] table;
}

bool HashTable::insert(unsigned int key, unsigned int variant) {
    int index = hash1(key);
    int step = hash2(key);

    for (int i = 0; i < table_size; ++i) {
        if (table[index].isFree) {
            table[index].key = key;
            table[index].variant = variant;
            table[index].isFree = false;
            table[index].collision = (i > 0);
            return true;
        } else if (table[index].key == key) {
            table[index].variant = variant;
            return true;
        }
        index = (index + step) % table_size;
    }
    return false;
}


bool HashTable::remove(unsigned int key) {
    int index = hash1(key);
    int step = hash2(key);

    for (int i = 0; i < table_size; ++i) {
        if (table[index].isFree) {
            return false;
        }

        if (table[index].key == key && !table[index].isFree) {
            table[index].isFree = true;
            table[index].collision = false;
            return true;
        }
        index = (index + step) % table_size;
    }
    return false;
}

unsigned int HashTable::search(unsigned int key) {
    int index = hash1(key);
    int step = hash2(key);

    for (int i = 0; i < table_size; ++i) {
        if (table[index].isFree) {
            return -1;
        }

        if (table[index].key == key) {
            return index;
        }
        index = (index + step) % table_size;
    }
    return -1;
}

void HashTable::print() {
    std::cout << "Hash Table:" << std::endl;
    for (int i = 0; i < table_size; ++i) {
        if (table[i].isFree) {
            std::cout << "Index " << i << ": (Empty)" << std::endl;
        } else {
            std::cout << "Index " << i << ": key = " << table[i].key
                      << ", variant = " << table[i].variant
                      << ", collision = " << (table[i].collision ? "Yes" : "No") << std::endl;
        }
    }
}

void HashTable::rehash() {
    int old_size = table_size;
    table_size = table_size * 2;

    HashElement* old_table = table;
    table = new HashElement[table_size]();

    for (int i = 0; i < old_size; ++i) {
        if (!old_table[i].isFree) {
            insert(old_table[i].key, old_table[i].variant);
        }
    }
    delete[] old_table;
}