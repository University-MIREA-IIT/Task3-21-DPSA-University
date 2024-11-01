#include <cstdio>
#include <vector>
#include <iostream>

#include "hashtable.h"
#include "employee.h"

using namespace std;

void task1() {
    int initial_table_size = 11;
    HashTable ht(initial_table_size);

    vector<unsigned int> keys = {23, 5, 12, 9, 28, 34, 15, 7, 3, 19, 45, 13, 27, 6, 40};
    vector<unsigned int> variants = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

    for (size_t i = 0; i < keys.size(); ++i) {
        if (!ht.insert(keys[i], variants[i])) {
            cout<<"Before rehash."<<endl;
            ht.print();
            ht.rehash();
            ht.insert(keys[i], variants[i]);
        }
    }

    ht.print();

    cout << "\nTesting search:" << endl;
    unsigned int search_key = 12;
    unsigned int index = ht.search(search_key);
    if (index != -1) {
        cout << "Key " << search_key << " found at index " << index << " with variant " << ht.table[index].variant << endl;
    } else {
        cout << "Key " << search_key << " not found." << endl;
    }

    cout << "\nTesting removal:" << endl;
    unsigned int remove_key = 5;
    if (ht.remove(remove_key)) {
        cout << "Key " << remove_key << " removed successfully." << endl;
    } else {
        cout << "Key " << remove_key << " not found for removal." << endl;
    }

    cout << endl << "Hash table after removal:" << endl;
    ht.print();
}

void task2() {
    string filename = "employees.dat";

    HashFileManager hashFileManager(filename, 10);

    vector<Employee> employees = {
            {10, "Manager", 50000, "2020-01-15"},
            {11, "Developer", 40000, "2021-03-10"},
            {9, "Designer", 35000, "2022-06-20"},
            {15, "QA", 30000, "2022-09-01"},
            {61, "Intern", 20000, "2023-01-05"}
    };

    for (auto& emp : employees) {
        hashFileManager.addEmployee(emp);
    }

    cout << "Employees after addition:" << endl;
    hashFileManager.printEmployees();

    Employee emp = hashFileManager.searchEmployee(9);
    cout << endl << "Employee with position 3:" << endl;
    cout << "ID: " << emp.position;
    cout << "| Position: " << emp.position;
    cout << "| Salary: " << emp.salary;
    cout << "| Hire date: " << emp.hireDate << endl;

    hashFileManager.printHashTable();

    hashFileManager.removeEmployee(9);
    cout << endl << "Employees after removing ID 3:" << endl;

    hashFileManager.printEmployees();

    hashFileManager.printHashTable();

    remove(filename.c_str());
}

int main() {
    // task1();
    task2();

    return 0;
}