#ifndef DATATREE_H
#define DATATREE_H
#include <iostream>
#include "TimeSeries.h"
#include "LinkedList.h"

class DataTree {
    private:
        class Node {
            public:
                double mp; //Mid point for node
                LinkedList * countries; //Countries in the node
                Node * left;
                Node * right;
                Node (double mp, LinkedList * countries, Node * l, Node * r) : mp(mp), countries(countries), left(l), right(r) {}
                ~Node() {
                    delete countries; //Destructor to clean up the countries linked list
                }
        };
    Node * root;
    public:
        DataTree(double range, LinkedList* countries);
        ~DataTree();
        Node * addNode(Node * parent, LinkedList * countries);
        void check(Node * n, int level, std::string path);
        void less(Node * n, double mean);
        void greater(Node * n, double mean);
        void equal(Node * n, double mean);
        Node *& getRoot();
        void track(Node *& n, std::string country, std::string path, int i);
        void clear(Node * n);
        void getLowest(Node * n);
        void getHighest(Node * n);
        std::vector<std::string> getLess(Node * n, double mean);
        std::vector<std::string> getGreater(Node * n, double mean);
        std::vector<std::string> getEqual(Node * n, double mean);
};
#endif // DATATREE_H