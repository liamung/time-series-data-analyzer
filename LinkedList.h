#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include <iostream>
#include "TimeSeries.h"
#include <vector>

class LinkedList {
    private:
        class Node {
            public:
                TimeSeries* data;
                Node * next;
                Node * prev;
                Node (TimeSeries* d, Node * n, Node * p) : data(d), next(n), prev(p) {}
                ~Node() {
                    delete data;
                }
        };
    Node * head;
    public:
        LinkedList();
        ~LinkedList();
        void addNode(TimeSeries* ts);
        void clear();
        void LLList();
        TimeSeries * findNodeBySC(std::string Series_Code);
        void deleteNode(std::string Series_Code);
        bool deleteNodeByCountry(std::string country);
        void biggest();
        std::string getCountry();
        std::string getCountryCode();
        void listCountries();
        void getCountryAndMean();
        double getMax();
        double getMin();
        LinkedList * filterNRet(double num, bool isGreater);
        bool isEmpty() const;
        bool onlyOne() const;
        bool hasInvalid();
        double meanForCountry(std::string country);
        bool hasCountry(std::string country);
        bool hasCountryCode(std::string code);
        std::vector<std::string> getCountryCodes();
};

#endif // LINKEDLIST_H