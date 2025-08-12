#include "HashTable.h"
#include <iostream>

HashTable::HashTable() {
    table = new LinkedList*[512](); //table is initialized with nullptrs
    emptyTable = new int[512]{}; //0 = true empty, 1 = empty, but prev. occupied, 2 = occupied
}

HashTable::~HashTable() {//when we delete our hash table, we clear it then delete the dynamic arrays
    clear();
    delete[] table;
    delete[] emptyTable;
}

LinkedList ** HashTable::getTable() const { //return the array of linked lists
    return table;
}

int HashTable::hash1(std::string code) {//initial hash on a code
    int m{512}; //set m  to our array size
    int hashValue{};
    hashValue = wvalue(code);//get the w value of our code
    hashValue = hashValue % m;//mod by m
    return hashValue;
}

int HashTable::hash2(std::string code) {//additional hash function for collisions
    int m{512};//m is set to our array size
    int w{wvalue(code)};//get w value
    w = (w/m) % m;//divide it by m and mod by m
    if(w % 2 == 0) {
        w++;//if w is even, we add one
    }
    return w;
}

int HashTable::wvalue(std::string code) {//where we calculate our w value
    int hashValue{};
    std::size_t j {code.size()};//get size of our code string
    for(char c : code) {//for each loop which converts our string into chars, then converts them to a base 26 form and sums them for our w value
        int test{c - 'A'}; //dealing with offset for A = 0 etc.
        j--; //decrement onto the correct base 26 level
        for(std::size_t i{j}; i > 0; i--) { //calculate base 26 amount
            test = test * 26;
        }
        hashValue += test; //sum value
    }
    return hashValue;
}

void HashTable::add(LinkedList * linkl) {
    std::string code{linkl->getCountryCode()};//get country code
    int m{512};
    int index{hash1(code)};//inital hash to check the index
    while(emptyTable[index] == 2) { //if the bucket is occupied, we must rehash to check a different index
        index = (index + hash2(code)) % 512;//call on next hash
    }
    emptyTable[index] = 2; //set entry to be occupied
    table[index] = linkl; //add data into the table
    return;
}

void HashTable::lookUp(std::string code) {
    int searches{1};
    int index{hash1(code)};
    while(index < 512) { //probe throughout the table using our hashing
        if(emptyTable[index] == 0) {
            break;
        } else if(emptyTable[index] == 2 && table[index]->getCountryCode() == code) { //when found, we pring the index and probes we took
            std::cout<<"index "<<index<<" searches "<<searches<<std::endl;
            return;
        } else {
            searches++; //increment the amount of probes we took and rehash
            index = (index + hash2(code))%512;
        } 
    }
    std::cout<<"failure"<<std::endl; //if we dont find it we fail
    return;
}

bool HashTable::remove(std::string code) {
    int index{hash1(code)};
    while(index < 512) {
        if(emptyTable[index] == 0) {//probe throughout the table using our hashing
            break;
        } else if(emptyTable[index] == 2 && table[index]->getCountryCode() == code) { //when found
            delete table[index];
            table[index] = nullptr; //clean up the table at the index
            emptyTable[index] = 1; //show something was here but removed now
            return true; //removal was successful
        } else {
            index = (index + hash2(code))%512; //rehash
        } 
    }
    return false; //we didn't find it and removal was a failure
}

std::string HashTable::getCountryFromCode(std::string code) {
    std::string country{};
    int index{hash1(code)};
    while(index < 512) {
        if(emptyTable[index] == 0) {//probe throughout the table using our hashing
            break;
        } else if(emptyTable[index] == 2 && table[index]->getCountryCode() == code) {//when found
            country = table[index]->getCountry(); //return the country name
            break;
        } else {
            index = (index + hash2(code))%512; //rehash
        } 
    }
    return country;
}

void HashTable::printHash() {
    int count{};
    for(int i{}; i < 512; i++) {
        if(emptyTable[i] == 2) {
            std::cout<<table[i]->getCountry()<<" at index: "<< i<<std::endl;
            count++;
        }
    }
    std::cout<<"total countries: "<<count<<std::endl; //print out the amount of countries in the table
}

bool HashTable::hasCountry(std::string code) {
    int index{hash1(code)};
    while(index < 512) {
        if(emptyTable[index] == 0) {//probe throughout the table using our hashing
            break;
        } else if(emptyTable[index] == 2 && table[index]->getCountryCode() == code) {//return true to show we found it
            return true;
        } else {
            index = (index + hash2(code))%512; //rehash
        } 
    }
    return false; //we didn't find it
}

LinkedList *HashTable::getCountry(int i) const {
    return table[i]; //return the linked list at a certain index
}

bool HashTable::isEmpty(int i) {
    if(emptyTable[i] == 2) { //check if a certain index is occupied or not
        return false;
    } else {
        return true;
    }
}

void HashTable::clear() {
    for(int i{}; i < 512; i++) { //clear the both arrays
        delete table[i];
        table[i] = nullptr;
        emptyTable[i] = 0;
    }
    return;
}

void HashTable::listCountry(std::string country) { //lists out the country
    for(int i{}; i < 512; i++) { //linear search as we use the country name not code
        if(emptyTable[i] == 2 && table[i]->getCountry() == country) {
            table[i]->LLList();
            return;
        }
    }
    return;
}