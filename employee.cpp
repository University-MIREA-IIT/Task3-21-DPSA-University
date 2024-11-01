#include "employee.h"
#include "hashtable.h"

unsigned int writeEmployeeToFile(const std::string& filename, Employee& emp) {
    std::fstream file(filename, std::ios::in | std::ios::out | std::ios::binary);

    if (!file.is_open()) {
        file.open(filename, std::ios::out | std::ios::binary);
        file.close();
        file.open(filename, std::ios::in | std::ios::out | std::ios::binary);
    }

    if (file.is_open()) {
        file.seekp(0, std::ios::end);
        std::streampos currentPos = file.tellp();
        file.write(reinterpret_cast<const char*>(&emp), sizeof(Employee));
        file.close();
        return currentPos;
    } else {
        std::cerr << "Error opening file for writing." << std::endl;
        return static_cast<unsigned int>(-1);
    }
}

void readEmployeeFromFile(const std::string& filename, unsigned int pos, Employee& emp) {
    std::ifstream file(filename, std::ios::binary);
    if (file.is_open()) {
        file.seekg(pos, std::ios::beg);

        file.read(reinterpret_cast<char*>(&emp), sizeof(Employee));

        file.close();
    } else {
        std::cerr << "Error opening file for reading." << std::endl;
    }
}

void removeEmployeeFromFile(const std::string& filename, unsigned int pos) {
    fstream file(filename, ios::binary | ios::in | ios::out);

    if (file.is_open()) {
        Employee nextEmployee;
        int sizeToMove = sizeof(Employee);

        pos += sizeToMove;

        file.seekp(pos);

        while (file.read(reinterpret_cast<char*>(&nextEmployee), sizeof(Employee))) {
            file.seekp(pos - sizeToMove);
            file.write(reinterpret_cast<char *>(&nextEmployee), sizeof(Employee));
            pos += sizeToMove;
            file.seekp(pos);
        }

        file.close();

        truncate(filename.c_str(), pos - sizeToMove);

        file.close();
    } else {
        std::cerr << "Error opening file for editing." << std::endl;
        return;
    }
}



HashFileManager::HashFileManager(std::string& fname, int table_size)
        : filename(fname), hashTable(table_size) {}

void HashFileManager::addEmployee(Employee& emp) {
    unsigned int index = writeEmployeeToFile(filename, emp);
    if (index == static_cast<unsigned int>(-1)) {
        std::cerr << "Failed to write employee to file." << std::endl;
        return;
    }

    bool insertResult = hashTable.insert(emp.id, index);
    if (!insertResult) {
        std::cerr << "Failed to insert employee in hash table." << std::endl;
    }
}

void HashFileManager::removeEmployee(unsigned int id) {
    unsigned int index = hashTable.search(id);
    if (index != -1) {
        removeEmployeeFromFile(filename, hashTable.table[index].variant);
        hashTable.remove(id);
    } else {
        std::cerr << "Employee with id " << id << " not found." << std::endl;
    }
}

Employee HashFileManager::searchEmployee(unsigned int id) {
    unsigned int index = hashTable.search(id);
    Employee emp{};

    if (index != -1) {
        readEmployeeFromFile(filename, hashTable.table[index].variant, emp);
    } else {
        std::cerr << "Employee with id " << id << " not found in hash table." << std::endl;
    }

    return emp;
}

void HashFileManager::printHashTable() {
    hashTable.print();
}

void HashFileManager::printEmployees() {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        std::cerr << "Error opening file for reading." << std::endl;
        return;
    }

    Employee emp{};

    cout << left << setw(15) << "Number"
         << setw(30) << "Position"
         << setw(15) << "Salary"
         << setw(11) << "Hire Day" << endl;

    while (file.read(reinterpret_cast<char*>(&emp), sizeof(Employee))) {

        cout << left << setw(15) << emp.id
             << setw(30) << emp.position
             << setw(15) << emp.salary
             << setw(11) << emp.hireDate << endl;
    }

    file.close();
}