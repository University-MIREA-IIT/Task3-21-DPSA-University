#ifndef TASK3_21_DPSA_UNIVERSITY_EMPLOYEE_H
#define TASK3_21_DPSA_UNIVERSITY_EMPLOYEE_H

#include <string>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <unistd.h>

#include "hashtable.h"

using namespace std;

struct Employee {
    unsigned int id;
    char position[30];
    double salary;
    char hireDate[11];

    Employee() = default;

    Employee(unsigned int id, const string& position, double salary, const string& hireDate)
            : id(id), salary(salary) {
        strncpy(this->position, position.c_str(), 30);
        strncpy(this->hireDate, hireDate.c_str(), 11);
    }
};

class HashFileManager {
private:
    HashTable hashTable;
    std::string filename;

public:
    HashFileManager(std::string& fname, int table_size);

    void addEmployee(Employee& emp);
    void removeEmployee(unsigned int id);
    Employee searchEmployee(unsigned int id);
    void printHashTable();
    void printEmployees();
};

#endif //TASK3_21_DPSA_UNIVERSITY_EMPLOYEE_H
