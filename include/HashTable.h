#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <iostream>
#include "LinkedList.h"

class HashTable {
    private: //private attributes are the actual table and the empty status array
        LinkedList **table;
        int *emptyTable;
    public:
    HashTable();
    ~HashTable();
    LinkedList **getTable() const;
    int hash1(std::string code);
    int hash2(std::string code);
    int wvalue(std::string code);
    void add(LinkedList * linkl);
    void lookUp(std::string code);
    bool remove(std::string code);
    std::string getCountryFromCode(std::string code);
    void printHash();
    bool hasCountry(std::string code);
    LinkedList *getCountry(int i) const;
    bool isEmpty(int i);
    void clear();
    void listCountry(std::string country);
};

#endif