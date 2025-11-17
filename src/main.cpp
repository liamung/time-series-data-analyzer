//ISSUE WITH INSERT ON EMPTY HASHTABLE!

#include "TimeSeries.h"
#include "LinkedList.h"
#include "DataTree.h"
#include "HashTable.h"
#include "CountryGraph.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>

TimeSeries* thisTs = nullptr;//Global TimeSeries object that we initialize to nullptr so we can check if it has been created or not
LinkedList * treeLL = nullptr; //Global linked list to manage the TimeSeries objects in the tree
DataTree* dataTree = nullptr; //Global DataTree object that we initialize to nullptr
HashTable* hash = new HashTable; //create an empty hash table
CountryGraph* graph = nullptr; //create an empty country graph

void loadHash(std::string filename);
void loadLL(std::string country, std::string &line, std::ifstream &dataset, bool isFirst, LinkedList* countryTss);
void Load(std::stringstream &s_stream, TimeSeries*& ts, std::string countryName);
void List(std::string country);
void range(std::string Series_Code);
void build(std::string Series_Code);
void find(double mean, std::string operation);
void remove(std::string Country_Code);
void del(std::string country, bool printStatements);
void insert(std::string Country_Code, std::string filename);
void limits(std::string condition);
void printLL(std::string Series_Code);
void Print(TimeSeries* ts);
void addLL(std::string Series_Code, int Y, double D);
void Add(TimeSeries *& ts, int Y, double D);
void updateLL(std::string Series_Code, int Y, double D);
void Update(TimeSeries * &ts, int Y, double D);
void biggestLL();
void lookUp(std::string Country_Code);
bool is_monotonic(); 
void best_fit(double &m, double &b);

void initialize();
void updateEdges(std::string series_code, double threshold, std::string relation);
void adjacent(std::string country_code);
void path(std::string country_code1, std::string country_code2);
void relationships(std::string country_code1, std::string country_code2);

void Exit(); 

int main() {
    std::string command{}; //Command string to store user input
    double m{}; //Slope for best fit
    double b{}; //Intercept for best fit
    //countryTss = new LinkedList(); //Creates a new LinkedList object
    
    while(true) {
        std::cin>>command; //Reads user input
        if(command == "LOAD") { //Checks if the command is Load and reads the filename
            std::string data{};
            std::cin>>data;
            loadHash(data);
        } else if(command == "LIST") { //Checks if the command is List
            std::string country{};
            std::cin.ignore();
            std::getline(std::cin, country);
            List(country);
        } else if(command == "RANGE") { //Checks if the command is Range
            std::string Series_Code{};
            std::cin>>Series_Code;
            range(Series_Code);
        } else if(command == "BUILD") { //Checks if the command is Build
            std::string Series_Code{};
            std::cin>>Series_Code;
            build(Series_Code);
        } else if(command == "FIND") { //Checks if the command is Find
            double mean{};
            std::cin>>mean;
            std::string operation{};
            std::cin>>operation;
            find(mean, operation);
        } else if(command == "DELETE") { //Checks if the command is Delete
            std::string country{};
            std::getline(std::cin, country);
            country = country.substr(1, country.size());
            if (!country.empty() && country.back() == '\r') {
              country.pop_back();
            }
            del(country, true);
        } else if(command == "REMOVE") { //Checks if the command is Remove
            std::string Country_Code{};
            std::cin>>Country_Code;
            remove(Country_Code);
        } else if(command == "INSERT") { //Checks if the command is Insert
            std::string Country_Code{};
            std::string filename{};
            std::cin>>Country_Code;
            std::cin>>filename;
            insert(Country_Code, filename);
        } else if(command == "LIMITS") { //Checks if the command is Limits
            std::string condition{};
            std::cin>>condition;
            limits(condition);
        } else if(command == "BIGGEST") { //Checks if the command is Biggest
            biggestLL();
        } else if(command == "LOOKUP") { //Checks if the command is Lookup
            std::string Country_Code{};
            std::cin>>Country_Code;
            lookUp(Country_Code);
        } else if(command == "HASH") { //test function for debugging
            hash->printHash();
        } else if(command == "INITIALIZE") { //checks for the command Initialize
            initialize();
        } else if(command == "UPDATE_EDGES") { //checks for the command Update Edges
            std::string series_code{};
            double threshold{};
            std::string relation{};
            std::cin>>series_code;
            std::cin>>threshold;
            std::cin>>relation;
            updateEdges(series_code, threshold, relation);
        } else if(command == "ADJACENT") { //checks for the command Adjacent
            std::string country_code{};
            std::cin>>country_code;
            adjacent(country_code);
        } else if(command == "PATH") { //checks for the command Path
            std::string country_code1{};
            std::string country_code2{};
            std::cin>>country_code1;
            std::cin>>country_code2;
            path(country_code1, country_code2);
        } else if(command == "RELATIONSHIPS") { //checks for the command Relationships
            std::string country_code1{};
            std::string country_code2{};
            std::cin>>country_code1;
            std::cin>>country_code2;
            relationships(country_code1, country_code2);
        } else if(command == "TEST") { //test function for debugging
            std::string country_code{};
            std::cin>>country_code;
            graph->printRelationships(country_code);
        } else if(command == "EXIT" || command == "") { //Checks if the command is Exit
            Exit(); //Breaks from the loop and essentially exits the program
            break;
        }
    }
    return 0;
}

void initialize() {
    if(graph != nullptr) { //if the graph already exists, we delete it
        delete graph;
        graph = nullptr;
    }
    graph = new CountryGraph();
    for(int i{}; i < 512; i++) { //iterates through the hash table
        if(hash->isEmpty(i) == false) {
            graph->addCountry(hash->getCountry(i)); //add the country from the hash table to the graph
        }
    }
    std::cout<<"success"<<std::endl;
    return;
}

void updateEdges(std::string series_code, double threshold, std::string relation) {
    build(series_code); //build tree according to series code
    std::vector<std::string> codes{};
    //find the countries that match the relation to the threshold and store them in the vector codes
    if(relation == "less") {
        codes = dataTree->getLess(dataTree->getRoot(), threshold);
    } else if(relation == "greater") {
        codes = dataTree->getGreater(dataTree->getRoot(), threshold);
    } else if(relation == "equal") {
        codes = dataTree->getEqual(dataTree->getRoot(), threshold);
    }
    if(graph->upEdges(codes, series_code, threshold, relation)) { //if we successfully added the edges, we print success
        std::cout<<"success"<<std::endl;
    } else { //if we failed to add the edges, we print failure
        std::cout<<"failure"<<std::endl;
    }
    
    return;
}

void adjacent(std::string country_code) { //runs adj function on our graph
    graph->adj(country_code, hash);
    return;
}

void path(std::string country_code1, std::string country_code2) {
    if(graph->path(country_code1, country_code2)) { //if we find a path between the two countries, we print true
        std::cout<<"true"<<std::endl;
    } else {
        std::cout<<"false"<<std::endl; //if we don't find a path, we print false
    }
    return;
}

void relationships(std::string country_code1, std::string country_code2) { //runs relationships function on our graph
    graph->relationships(country_code1, country_code2);
    return;
}

void lookUp(std::string Country_Code) {
    if(hash != nullptr) { //checks if hash table was already made
        hash->lookUp(Country_Code);
    } else {
        std::cout<<"failure"<<std::endl; //returns failure if hash table wasn't every made but shouldn't ever be the case, just a safe guard
    }
    return;
}

void insert(std::string Country_Code, std::string filename) {
    if(hash->hasCountry(Country_Code)) { //if the hash table already has that entry, we fail
        std::cout<<"failure"<<std::endl;
        return;
    }
    std::ifstream dataset(filename);
    std::string line{};
    while(std::getline(dataset, line)) {//iterates through each line of the file
        std::string country{};
        std::string code{};
        std::stringstream s_stream(line);
        std::getline(s_stream, country, ',');
        std::getline(s_stream, code, ',');
        if(code == Country_Code) { //if we reached the correct country code, we start to add this linked list of time series into the hash table
            LinkedList* countryTss = new LinkedList();
            loadLL(country, line, dataset, true, countryTss); //create the linkedlist with the appropriate data
            hash->add(countryTss); //add this entry into the hash table
            break;
        }
    }
    std::cout<<"success"<<std::endl;
    dataset.close();
    return;
}

void loadHash(std::string filename) {
    hash->clear();//clears the table

    std::ifstream dataset(filename); //Opens the file
    std::string line{};
    std::getline(dataset, line);
    int index{};

    while(dataset.peek() != EOF) { //Iterates through the file and loads the dataset array of LinkedLists while not at the end of the file
        std::string country{};
        bool isFirst{true}; //Makes sure we always read the first line of the section
        std::stringstream s_stream(line);
        std::getline(s_stream, country, ','); //Cycles to Country Name
        LinkedList* countryTss = new LinkedList();
        loadLL(country, line, dataset, isFirst, countryTss); //Loads the dataset into a LinkedList object
        hash->add(countryTss);
    } 
    dataset.close();
    std::cout<<"success"<<std::endl;
    return;
}

/*
  CITATION:
  
  Line 173 was written with inspiration from ChatGPT. I prompted it with "What are some ways I can iterate through lines in a file with getline?" It responded with how I can use a while loop with getline to iterate through lines in a file.
*/
void loadLL(std::string country, std::string &line, std::ifstream &dataset, bool isFirst, LinkedList* countryTss) { //Loads the dataset into a LinkedList object
    bool isFound{false}; //Flag to check if the country has been found so we can break from the loop once we find the last instance of the country
    while(isFirst == true || std::getline(dataset, line)) { //Line holds the current line of the file
        isFirst = false; //Sets the flag to false after the first line has been read
        std::stringstream s_stream(line); //Create a stringstream to parse the line
        std::string substr{};
        std::getline(s_stream, substr, ','); //Cycles to Country Name
        if(substr == country) { //If the country matches the input, we load the line
            isFound = true;
            TimeSeries* thisTsa = nullptr; //Create a TimeSeries object
            Load(s_stream, thisTsa, country); //Load the line into the TimeSeries object
            countryTss->addNode(thisTsa); //Add the TimeSeries object to the LinkedList
        } else if(isFound) { //If the country doesn't match the input and we already found the country, we break from the loop
            break;
        }
    }
    return;
}

void Load(std::stringstream &s_stream, TimeSeries*& ts, std::string countryName) { //Loads the line into a TimeSeries object
    if(ts != nullptr) { //Checks if the TimeSeries object has been created, if so we clear it
        delete ts;
        ts = nullptr;
    }
    std::string substr{};
    double dat{};
    int counter{};  //Counter to keep track of the index of the dataset
    std::string countryCode{};
    std::string seriesName{};
    std::string seriesCode{};
    std::getline(s_stream, countryCode, ','); //Cycles to Country Code
    std::getline(s_stream, seriesName, ','); //Cycles to Series Name
    std::getline(s_stream, seriesCode, ','); //Cycles to Series Code
    ts = new TimeSeries(countryName, countryCode, seriesName, seriesCode); //Creates a new TimeSeries object and stores the country name, country code, series name and series code

    for(int j{0}; j < 64; j++){ //Iterates throughout the rest of the dataset and adds the data points to the TimeSeries object
        std::getline(s_stream, substr, ',');
        dat = std::stod(substr);
        if(dat >= 0) {       //If the data point is valid(greater than or equal to 0), we add it to the TimeSeries object
            ts->addData(counter, 1960 + j, dat);
            counter++;     //Increment the counter
        }
    }
    return;
}

void List(std::string country) { //Lists the country anme, code and all series names
    hash->listCountry(country);
    return;
}

void range(std::string Series_Code) {
    double min{};
    double max{};
    bool isFirst{true}; //Flag to check if the first valid mean has been found
    for(int i{}; i < 512; i++) {
        if(!(hash->isEmpty(i)) && hash->getCountry(i)->findNodeBySC(Series_Code) != nullptr) { //If the TimeSeries object exists, we find the mean
            double curMean = hash->getCountry(i)->findNodeBySC(Series_Code)->mean();
            if(isFirst && curMean != -1.0) { //If the first valid mean has been found, we set the min and max to the first valid mean
                min = curMean;
                max = curMean;
                isFirst = false;
            } else if(curMean < min && curMean > -1.0) { //If the mean is less than the current min and greater than -1, we update the min
                min = curMean;
            } else if(curMean > max) { //If the mean is greater than the current max, we update the max
                max = curMean;
            }
        }
    }
    std::cout<<min<<" "<<max<<std::endl;
    return;
}

void build(std::string Series_Code) {
    LinkedList ** tableArr = hash->getTable();
    if(treeLL != nullptr) { //If the tree linked list exists, we delete it
        delete treeLL;
        treeLL = nullptr;
    }
    treeLL = new LinkedList();
    int i{};
    for(int j{}; j < 512; j++) {
        if(!hash->isEmpty(j) && tableArr[j]->findNodeBySC(Series_Code) == nullptr) { //If the TimeSeries object doesn't exist, we add a TimeSeries object with the corresponding name and series code and a data point of 0, 0
            TimeSeries * nodeTs = new TimeSeries(tableArr[j]->getCountry(), "", "" , Series_Code);
            nodeTs->addData(0, 0, 0);
            treeLL->addNode(nodeTs);
        } else if(!hash->isEmpty(j)){
            treeLL->addNode(tableArr[j]->findNodeBySC(Series_Code)->copy()); //If the TimeSeries object exists, we add a copy of the node to the tree linked list
        }
    }
    
    if(dataTree != nullptr) { //If the data tree exists, we delete it
        delete dataTree;
        dataTree = nullptr;
    }

    dataTree = new DataTree(treeLL->getMax() - treeLL->getMin(), treeLL); //Creates a new data tree with the range of the tree linked list and the tree linked list
    
    return;
}

void find(double mean, std::string operation) {
    if (dataTree == nullptr) { //If the data tree doesn't exist, we fail the operation
        std::cout<<"failure"<<std::endl;
        return;
    } else if(operation == "less") { //If the operation is less, we find the countries with a mean less than the input mean
        dataTree->less(dataTree->getRoot(), mean);
    } else if(operation == "greater") { //If the operation is greater, we find the countries with a mean greater than the input mean
        dataTree->greater(dataTree->getRoot(), mean);
    } else if(operation == "equal") { //If the operation is equal, we find the countries with a mean equal to the input mean
        dataTree->equal(dataTree->getRoot(), mean);
        if(mean == 0) {
            dataTree->getLowest(dataTree->getRoot());
        }
    }
    std::cout<<std::endl;
    return;
}

void remove(std::string Country_Code) {
    if(hash == nullptr) { //failsafe if table isn't made but shouldn't ever get here
        std::cout<<"failure"<<std::endl;
    } else {
        std::string country = hash->getCountryFromCode(Country_Code);//get country name from code
        bool isRemoved{hash->remove(Country_Code)};//return attempt status on removing the country from the table
        if(isRemoved == false) { //if we couldn't remove the country we fail
            std::cout<<"failure"<<std::endl;
            return;
        } else if(treeLL!= nullptr && treeLL->hasCountry(country)){ //if we could remove the country and the tree linked list has it, we remove it from the tree
            del(country, false);
        }
        std::cout<<"success"<<std::endl;//else we just continue on our journey
    }
    return;
}

void del(std::string country, bool printStatements) {
    if(dataTree == nullptr || (!(treeLL->deleteNodeByCountry(country)))) { //If the data tree doesn't exist or the country doesn't exist in the data tree ll, we fail the operation
        if(printStatements) {
            std::cout<<"failure"<<std::endl;
        }
        return;
    }
    delete dataTree; //Deletes the data tree
    dataTree = nullptr;
    dataTree = new DataTree(treeLL->getMax() - treeLL->getMin(), treeLL); //Creates a new data tree with the range of the tree linked list and the tree linked list
    if(printStatements) {
        std::cout<<"success"<<std::endl;
    }
    return;
}

void limits(std::string condition) {
    if(dataTree == nullptr) { //If the data tree doesn't exist, we fail the operation
        std::cout<<"failure"<<std::endl;
        return;
    }
    if(condition == "lowest") { //If the condition is lowest, we find the countries with the lowest mean
        dataTree->getLowest(dataTree->getRoot());
    } else if(condition == "highest") { //If the condition is highest, we find the countries with the highest mean
        dataTree->getHighest(dataTree->getRoot());
    }
    std::cout<<std::endl;
    return;
}

void printLL(std::string Series_Code) {
    //TimeSeries * thisTs = countryTss->findNodeBySC(Series_Code); //Finds the TimeSeries object with the corresponding series code
    if(thisTs == nullptr) { //If the TimeSeries object doesn't exist, we fail the operation
        std::cout<<"failure"<<std::endl;
        return;
    } else {
        Print(thisTs); //If the TimeSeries object exists, we print the data point
    }
    return;
}
void Print(TimeSeries* ts) {
    if(ts->getSize() == 0) { //Handles best case scenario if there is no valid data
        std::cout<<"failure"<<std::endl; //Prints failure if there is no valid data
        return;
    }
    if(ts->getSize() == 1) { //Handles best case scenario if there is only one data point
        std::cout<<"("<<ts->getYear(0)<<","<<ts->getData(0)<<")"<<std::endl;
        return;
    }
    for(int i{}; i < ts->getSize(); i++) { //Iterates through the dataset and prints the year and corresponding data point
        std::cout<<"("<<ts->getYear(i)<<","<<ts->getData(i)<<") ";
    }
    std::cout<<std::endl;
    return;
}

void addLL(std::string Series_Code, int Y, double D) { //Adds a data point to a TimeSeries object with the corresponding series code
    //TimeSeries * thisTs = countryTss->findNodeBySC(Series_Code); //Finds the TimeSeries object with the corresponding series code
    if(thisTs == nullptr) { //If the TimeSeries object doesn't exist, we fail the operation
        std::cout<<"failure"<<std::endl;
        return;
    } else {
        Add(thisTs, Y, D); //If the TimeSeries object exists, we add the data point
    }
    return;
}

void Add(TimeSeries * &ts, int Y, double D) { //Adds a data point to a TimeSeries object
    if(D == -1.0) {
        std::cout<<"failure"<<std::endl; //If the data point is -1, we fail the operation
        return;
    } else if(Y < ts->getYear(0)) { //If the year is less than the first year in the dataset, we shift the dataset to the right and add the new data point
        ts->shift(0, Y, D);
        std::cout<<"success"<<std::endl;
        return;
    } else if(Y > ts->getYear(ts->getSize() - 1)) { //If the year is greater than the last year in the dataset, we shift the dataset to the right and add the new data point
        ts->addData(ts->getSize(), Y, D);
        std::cout<<"success"<<std::endl;
        return;
    } else {
        for(int i{}; i < ts->getSize(); i++) {//Iterates through the dataset
            if(ts->getYear(i) == Y) {
                std::cout<<"failure"<<std::endl; //If the year already exists in the dataset, we fail the operation
                return;
            } else if(ts->getYear(i) < Y && Y < ts->getYear(i + 1)) { //If the year is between two years in the dataset, we shift the dataset to the right and add the new data point
                ts->shift(i + 1, Y, D);
                std::cout<<"success"<<std::endl;
                return;
            }
        }
    }
    return;
}

void updateLL(std::string Series_Code, int Y, double D) {
    //TimeSeries * thisTs = countryTss->findNodeBySC(Series_Code); //Finds the TimeSeries object with the corresponding series code
    if(thisTs == nullptr) { //If the TimeSeries object doesn't exist, we fail the operation
        std::cout<<"failure"<<std::endl;
        return;
    } else {
        Update(thisTs, Y, D); //If the TimeSeries object exists, we update the data point
    }
    return;
}

void Update(TimeSeries * &ts, int Y, double D) {
    if(ts->getSize() == 0) { //Handles best case scenario if there is no valid data
        std::cout<<"failure"<<std::endl;
        return;
    }
    for(int i{}; i < ts->getSize(); i++) { //Iterates through the dataset
        if(ts->getYear(i) == Y) { //Checks if the year exists in the dataset
            if(D == -1.0) {
                ts->shiftLeft(i, Y, D); //If the data point is -1, we shift the dataset to the left and remove the data point
            } else {
                ts->setData(i, D); //Updates the data point
            }
            std::cout<<"success"<<std::endl;
            return;
        } else if(Y < ts->getYear(i)) { //If we already passed the year, we know it doesn't exist and update fails
            break;
        }
    }
    std::cout<<"failure"<<std::endl;
    return;
}

void biggestLL() { //Finds the TimeSeries object with the biggest mean
    //countryTss->biggest();
    return;
}

bool is_monotonic() {
    if(thisTs->getSize() == 0) { //Handles best case scenario if there is no valid data
        std::cout<<"failure"<<std::endl;
        return false;
    } else {
        bool isUp{false}; //Flags to check if the series is increasing or decreasing
        bool isDown{false};
        for(int i{}; i < thisTs->getSize() - 1; i++) { //Iterates through the dataset
            if(thisTs->getData(i+1) > thisTs->getData(i) && isDown == false) { //Checks if the series is increasing
                isUp = true;
            } else if(thisTs->getData(i+1) < thisTs->getData(i) && isUp == false) { //Checks if the series is decreasing
                isDown = true;
            } else if(thisTs->getData(i+1) != thisTs->getData(i)) { //Handles cases for when items of series are repeating
                std::cout<<"series is not monotonic"<<std::endl;
                return false;
            }
        }
    }
    std::cout<<"series is monotonic"<<std::endl;
    return true;
}

void best_fit(double &m, double &b) {
    m = 0;
    b = 0;
    if(thisTs->getSize() == 0) { //Handles best case scenario if there is no valid data
        std::cout<<"failure"<<std::endl;
        return;
    } else if(thisTs->getSize() == 1) { //Handles best case scenario if there is only one data point
        b = thisTs->getData(0);
    } else {
        double xysum{};
        double xsum{};
        double ysum{};
        double xsqsum{};
        for(int i{}; i < thisTs->getSize(); i++) { //For loop calculates summation of x, y, x^2, and xy
            xysum += thisTs->getYear(i) * thisTs->getData(i);
            xsum += thisTs->getYear(i);
            ysum += thisTs->getData(i);
            xsqsum += thisTs->getYear(i) * thisTs->getYear(i);
        }
        m = (thisTs->getSize() * xysum - xsum * ysum) / (thisTs->getSize() * xsqsum - xsum * xsum); //Formula for slope
        b = (ysum - m * xsum) / thisTs->getSize();                                                  //Formula for intercept

    }
    std::cout<<"slope is "<<m<<" intercept is "<<b<<std::endl;
    return;
}

void Exit() {
    delete thisTs;
    delete dataTree;
    delete treeLL;
    delete hash;
    delete graph;
    return;
}
