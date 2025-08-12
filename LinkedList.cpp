#include "LinkedList.h"
#include <iostream>

LinkedList::LinkedList() : head(nullptr) {} //Constructor for the LinkedList object

LinkedList::~LinkedList() { //Destructor for the LinkedList object
    //std::cout<<"deleting linked list"<<std::endl;
    while(head != nullptr) {
        Node * temp = head;
        head = head->next;
        delete temp;
    }
    //std::cout<<"Linked List Deleted"<<std::endl;
}

void LinkedList::addNode(TimeSeries* ts) { //Adds a TimeSeries object to the LinkedList object
    if(head == nullptr) {
        head = new Node(ts, nullptr, nullptr);
    } else {
        Node * temp = head;
        while(temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = new Node(ts, nullptr, temp);
    }
    return;
}

/*
  CITATION:
  
  Lines 33 to 40 was inspired through a concept generated with ChatGPT. I prompted it with "Should I be clearing a linked list with a seperate function or destructor?." It responded with how it is better for me to create a distinct "clear" function to clear the linked list instead.
*/

void LinkedList::clear() { //Clears the LinkedList object
    while(head != nullptr) {
        Node * temp = head;
        head = head->next;
        delete temp;
    }
    return;
}

void LinkedList::LLList() { //Prints the list of countries names, codes and series names
    Node * temp = head;
    std::cout<<temp->data->getCountryName()<<" ";
    std::cout<<temp->data->getCountryCode()<<" ";
    while(temp != nullptr) {
        std::cout<<temp->data->getSeriesName()<<" ";
        temp = temp->next;
    }
    std::cout<<std::endl;
    return;
}

TimeSeries * LinkedList::findNodeBySC(std::string Series_Code) { //Adds a data point to a TimeSeries object with the corresponding series code
    Node * temp = head;
    while(temp != nullptr) {
        if(temp->data->getSeriesCode() == Series_Code) { //If the TimeSeries object exists, we return the TimeSeries object
            return temp->data;
        }
        temp = temp->next;
    }
    return nullptr;
}

void LinkedList::deleteNode(std::string Series_Code) {
    Node * temp = head;
    Node * prev = nullptr;
    while(temp != nullptr) {
        if(temp->data->getSeriesCode() == Series_Code) {//If the TimeSeries object exists, we delete the TimeSeries object
            if(prev == nullptr) {
                head = temp->next;//If the node is the head, we set the head to the next node
            } else {
                prev->next = temp->next;//If the node is not the head, we set the previous node's next to the next node
            }
            delete temp;
            std::cout<<"success"<<std::endl;
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    std::cout<<"failure"<<std::endl;
    return;
}

bool LinkedList::deleteNodeByCountry(std::string country) { //deletes a node based on a specified country and returns a bool for status of completion
    Node * temp = head;
    Node * prev = nullptr;
    while(temp != nullptr) {
        if(temp->data->getCountryName() == country) {//If the TimeSeries object exists, we delete the TimeSeries object
            if(prev == nullptr) {
                head = temp->next;//If the node is the head, we set the head to the next node
            } else {
                prev->next = temp->next;//If the node is not the head, we set the previous node's next to the next node
            }
            delete temp;
            return true;
        }
        prev = temp;
        temp = temp->next;
    }
    return false;
}

void LinkedList::biggest() {
    Node * temp = head;
    if(temp == nullptr) { //Handles best case scenario if there is no valid data
        std::cout<<"failure"<<std::endl;
        return;
    }
    double currentMax{-1.0}; //Stores the mean of the TimeSeries object with the biggest mean
    std::string currentMaxSC{}; //Stores the series code of the TimeSeries object with the biggest mean
    while(temp != nullptr) {
        if(temp->data->mean() > currentMax) { //If the mean of the current TimeSeries object is greater than the current max, we update the current max
            currentMaxSC = temp->data->getSeriesCode();
            currentMax = temp->data->mean();
        }
        temp = temp->next;
    }
    if(currentMax == -1.0) { //Checks original flag to see if the series has invalid data
        std::cout<<"failure"<<std::endl;
    } else {
        std::cout<<currentMaxSC<<std::endl;
    }
    return;
}

std::string LinkedList::getCountry() { //gets the name of the first node of the linked list
    return head -> data -> getCountryName();
}


std::string LinkedList::getCountryCode() {
    return head -> data -> getCountryCode();
}

void LinkedList::listCountries() { //Lists all countries within the linked list
    Node * temp = head;
    while(temp != nullptr) {
        std::cout<<temp->data->getCountryName()<<" ";
        temp = temp->next;
    }
    return;
}

std::vector<std::string> LinkedList::getCountryCodes() { //get codes of all countries in the linked list
    std::vector<std::string> codes;
    Node * temp = head;
    while(temp != nullptr) { //Iterate through linked list
        codes.push_back(temp->data->getCountryCode()); //Add the country code to the vector
        temp = temp->next;
    }
    return codes;
}

void LinkedList::getCountryAndMean() { //Prints the list of countries names and means
    Node * temp = head;
    while(temp != nullptr) {
        std::cout<<temp->data->getCountryName()<<" "; //prints country name and mean
        std::cout<<temp->data->mean()<<" ";
        temp = temp->next; //iterates throughout LL
    }
    std::cout<<std::endl;
    return;
}

double LinkedList::getMax() {
    Node * temp = head;
    double currentMax{-1.0}; //Stores the mean of the TimeSeries object with the biggest mean
    while(temp != nullptr) {
        if(temp->data->mean() > currentMax) { //If the mean of the current TimeSeries object is greater than the current max, we update the current max
            currentMax = temp->data->mean();
        }
        temp = temp->next;
    }
    return currentMax;
}

double LinkedList::getMin() {
    Node * temp = head;
    double currentMin{-1.0}; //Stores the mean of the TimeSeries object with the biggest mean
    while(temp != nullptr) {
        if((temp->data->mean() < currentMin && temp->data->mean() > -1.0) || currentMin == -1.0) { //If the mean of the current TimeSeries object is greater than the current max, we update the current max
            currentMin = temp->data->mean();
        }
        temp = temp->next;
    }
    return currentMin;
}

LinkedList * LinkedList::filterNRet(double num, bool isGreater) { //returns a filtered version of an input linked list
    LinkedList * newLL = new LinkedList();
    Node * temp = head;
    while(temp != nullptr) {
        if((isGreater && temp->data->mean() >= num) || (!isGreater && temp->data->mean() < num)) { //If a node's mean is either less than num or greater than or equal to, depending on isGreater, we add it to the new LL
            newLL->addNode(temp->data->copy()); //Add a deep copied TimeSeries
        }
        temp = temp->next;
    }
    return newLL; //returns the a new filtered version of the input LL
}

bool LinkedList::isEmpty() const { //Checks if the linked list is empty
    return head == nullptr;
}

bool LinkedList::onlyOne() const { //Check if there is only one node in the linked list
    return head->next == nullptr;
}

bool LinkedList::hasInvalid() { //ITerate through linked list, return true if we encounter a node with invalid data (mean of -1.0)
    Node * temp = head;
    while(temp != nullptr) {
        if(temp->data->mean() == -1.0) {
            return true;
        }
        temp = temp->next;
    }
    return false;
}

double LinkedList::meanForCountry(std::string country) { //Calculates the mean of the data in the node with the corresponding country name
    Node * temp = head;
    while(temp != nullptr) {
        if(temp->data->getCountryName() == country) { //If we reach the node, we return the calculated node's mean
            return temp->data->mean();
        }
        temp = temp->next;
    }
    return -1.0;
}

bool LinkedList::hasCountry(std::string country) { //Function to check if a linkedlist has a specified country, used for debugging
    Node * temp = head;
    while(temp != nullptr) { //iterate through linked list
        if(temp->data->getCountryName() == country) { //if input and node match, we return true
            return true;
        }
        temp = temp->next;
    }
    return false;
}

bool LinkedList::hasCountryCode(std::string code) { //Function to check if a linkedlist has a specified country, used for debugging
    Node * temp = head;
    while(temp != nullptr) { //iterate through linked list
        if(temp->data->getCountryCode() == code) { //if input and node match, we return true
            return true;
        }
        temp = temp->next;
    }
    return false;
}