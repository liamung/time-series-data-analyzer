#include "DataTree.h"
#include <iostream>

DataTree::DataTree(double range, LinkedList* countries) {
    root = addNode(nullptr, countries->filterNRet(-2, true)); //Add the root node to the data tree with a copy of countries
}

DataTree::~DataTree() {
    clear(root);
}

DataTree::Node * DataTree::addNode(Node * parent, LinkedList * countries) {//Children to left if less than halfBound, right if greater
    Node * child = nullptr;
    if(countries->isEmpty()) { //If the linked list is empty, we return nullptr and delete the allocated countries ll
        delete countries;
        return nullptr;
    } else if(((countries->getMax() - countries->getMin() < 0.001 || countries->getMax() - countries->getMin() < -0.001) && countries->hasInvalid() == false) || countries->getMax() == -1.0) { //If the data difference is less than 0.001 with no invalid data or there is only invalid data, we create a leaf node with the countries linked list
        Node * n = new Node((countries->getMax()+countries->getMin())/2,countries,nullptr,nullptr);
        return n;
    } 
    double mid = (countries->getMax() + countries->getMin())/2; //Calculate the midpoint of the data
    child = new Node(mid,countries,nullptr,nullptr); //Create a new node with the midpoint and the countries linked list
    if((std::abs(countries->getMax() - countries->getMin()) <= 1E-3 )&& countries->hasInvalid() == true) { //If the data difference is less than 0.001 and there is invalid data, we create a leaf node with the countries linked list
        child->left = new Node(-1.0, countries->filterNRet(0, false), nullptr, nullptr); //Create a leaf node of the invalid data, farthest left node
        child->right = new Node(mid, countries->filterNRet(0, true), nullptr, nullptr); //Create a leaf node of the valid data, right sibling of farthest left node
    } else {
        child->left = addNode(child, countries->filterNRet(mid, false)); //Add the left child node with the filtered linked list of the left half of the data
        child->right = addNode(child, countries->filterNRet(mid, true)); //Add the right child node with the filtered linked list of the right half of the data
    }
    return child;
}

void DataTree::clear(Node * n) { //Recursively delete the nodes of the data tree
    if(n) {
        clear(n->left);
        clear(n->right);
        delete n;
    }
    return;
}

void DataTree::check(Node * n, int level, std::string path) { //Print the data tree, used for debugging
    if(n == nullptr) {
        return;
    }
    std::cout<<"level: "<<level<<" "<<path<<std::endl;
    n->countries->getCountryAndMean();
    std::cout<<std::endl;
    check(n->left, level + 1, path +"left ");
    check(n->right, level + 1, path +"right ");
    return;
}

void DataTree::less(Node * n, double mean) { //Find the countries with a mean less than the input mean
    if(n == nullptr) { //If the node is nullptr, we return
        return;
    } else if (n->countries->getMax() < mean) { //If the max of the linked list is less than the input mean, we print the countries
        n->countries->listCountries();
        return;
    }
    if(mean > n->mp) { //If the input mean is greater than the midpoint, we recursively call the function on the right child node and then the left child node
        less(n->right, mean);
        less(n->left, mean);
    } else { //If the input mean is less than the midpoint, we recursively call the function on the left child node
        less(n->left, mean);
    }
    return;
}

void DataTree::greater(Node * n, double mean) { //Find the countries with a mean greater than the input mean
    if(n == nullptr) {
        return;
    } else if (n->countries->getMin() > mean) { //If the min of the linked list is greater than the input mean, we print the countries
        n->countries->listCountries();
        return;
    }
    if(mean < n->mp) { //If the input mean is less than the midpoint, we recursively call the function on the left child node and then the right child node
        greater(n->left, mean);
        greater(n->right, mean);
    } else {
        greater(n->right, mean); //If the input mean is greater than the midpoint, we recursively call the function on the right child node
    }
    return;
}

void DataTree::equal(Node * n, double mean) { //Find the countries with a mean equal to the input mean
    if(n == nullptr) {
        return;
    } else if(n->left == nullptr && n->right == nullptr && std::abs(n->mp - mean) < 1E-3) { //If the node is a leaf node and the midpoint is equal to the input mean within an error of 1E-3, we print the countries
        n->countries->listCountries();
    } else if(mean < n->mp) {
        equal(n->left, mean);//If the input mean is less than the midpoint, we recursively call the function on the left child node
    } else {
        equal(n->right, mean);//If the input mean is greater than the midpoint, we recursively call the function on the right child node
    }
    return;
}

DataTree::Node *& DataTree::getRoot() { //Return the root node of the data tree
    return root;
}

void DataTree::track(Node *& n, std::string country, std::string path, int i) { //tracks down node, used for debugging
    if(n == nullptr) {
        return;
    }
    double countryMean = n->countries->meanForCountry(country);
    n->countries->deleteNodeByCountry(country);
    if(n->countries->isEmpty()) {
        delete n;
        n = nullptr;
    } else if(countryMean < n->mp) {
        track(n->left, country, path + "left ", i+1);
    } else {
        track(n->right, country, path + "right ", i+1);
    }
    return;
}

void DataTree::getLowest(Node * n) { //Finds farthest left node
    if(n == nullptr) {
        return;
    } else if(n->left == nullptr && n->right == nullptr) { //If we reach the farthest left leaf node, we print countries in it
        n->countries->listCountries();
    } else if(n->left == nullptr) { //If for whatever reason we don't get to a farthest left leaf node, we go right
        getLowest(n->right);
    } else {
        getLowest(n->left); //Recursively go left
    }
    return;
}

void DataTree::getHighest(Node * n) { //Finds farthest right node
    if(n == nullptr) {
        return;
    } else if(n->right == nullptr && n->left == nullptr) { //If we reach the farthest right node, we print countries in it
        n->countries->listCountries();
    } else if(n->right == nullptr) { //If for whatever reason we don't get to a farthest right leaf node, we go left
        getHighest(n->left);
    } else {
        getHighest(n->right); //Recursively go right
    }
    return;
}

std::vector<std::string> DataTree::getLess(Node * n, double mean) { //Find the countries with a mean less than the input mean
    std::vector<std::string> countryCodes{};
    if(n == nullptr) { //If the node is nullptr, we return
        return countryCodes;
    } else if (n->countries->getMax() < mean) { //If the max of the linked list is less than the input mean, we print the countries
        countryCodes = n->countries->getCountryCodes();
        return countryCodes;
    }
    if(mean > n->mp) { //If the input mean is greater than the midpoint, we recursively call the function on the right child node and then the left child node
        countryCodes = getLess(n->right, mean);
        std::vector<std::string> leftCodes = getLess(n->left, mean);
        countryCodes.insert(countryCodes.end(), leftCodes.begin(), leftCodes.end());
    } else { //If the input mean is less than the midpoint, we recursively call the function on the left child node
        countryCodes = getLess(n->left, mean);
    }
    return countryCodes;
}

std::vector<std::string> DataTree::getGreater(Node * n, double mean) { //Find the countries with a mean greater than the input mean
    std::vector<std::string> countryCodes{};
    if(n == nullptr) {
        return countryCodes;
    } else if (n->countries->getMin() > mean) { //If the min of the linked list is greater than the input mean, we print the countries
        countryCodes = n->countries->getCountryCodes();
        return countryCodes;
    }
    if(mean < n->mp) { //If the input mean is less than the midpoint, we recursively call the function on the left child node and then the right child node
        countryCodes = getGreater(n->left, mean);
        std::vector<std::string> rightCodes = getGreater(n->right, mean);
        countryCodes.insert(countryCodes.end(), rightCodes.begin(), rightCodes.end()); //If the left child node is empty, we print the countries in the current node
        
    } else {
        countryCodes = getGreater(n->right, mean); //If the input mean is greater than the midpoint, we recursively call the function on the right child node
    }
    return countryCodes;
}

std::vector<std::string> DataTree::getEqual(Node * n, double mean) { //Find the countries with a mean equal to the input mean
    std::vector<std::string> countryCodes{};
    if(n == nullptr) {
        return countryCodes;
    } else if(n->left == nullptr && n->right == nullptr && std::abs(n->mp - mean) < 1E-3) { //If the node is a leaf node and the midpoint is equal to the input mean within an error of 1E-3, we print the countries
        countryCodes = n->countries->getCountryCodes();
    } else if(mean < n->mp) {
        countryCodes = getEqual(n->left, mean);//If the input mean is less than the midpoint, we recursively call the function on the left child node
    } else {
        countryCodes = getEqual(n->right, mean);//If the input mean is greater than the midpoint, we recursively call the function on the right child node
    }
    return countryCodes;
}