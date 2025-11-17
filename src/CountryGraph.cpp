#include "CountryGraph.h"
#include "HashTable.h"
#include <iostream>
#include <unordered_map>
#include <vector>
#include <stack>
#include <unordered_set>

CountryGraph::CountryGraph() {
    graph = std::unordered_map<std::string, rels>();
}

CountryGraph::~CountryGraph() { //Destructor for the CountryGraph object
    graph.clear();
}

void CountryGraph::addCountry(LinkedList * country) {
    std::string countryCode{country->getCountryCode()}; //hold country code
    rels edges{}; //create empty relationships map
    graph.insert({countryCode, edges}); //insert source country and empty relationships map
    return;
}

void CountryGraph::listCountries() {//debugging function
    int i{};
    for (const auto& countryEntry : graph) { //loop through each country in the graph and print them and their position
        const std::string& countryCode = countryEntry.first;
        std::cout <<countryCode<<"at: "<<i<<std::endl;
        i++;
    }    
    std::cout<<"total countries: "<<i<<std::endl;
    return;
}

bool CountryGraph::upEdges(std::vector<std::string> codes, std::string series_code, double threshold, std::string relation) {
    bool hasAdded = false; //flag to check if we added any relationships
    for(std::size_t i{}; i < codes.size(); i++) { //loop through each country by code
        for(std::size_t j{}; j < codes.size(); j++) { //loop through the list of relationships
            if(i != j) { //avoid self relationship
                //std::cout<<"adding relationship between "<<codes[i]<<" and "<<codes[j]<<std::endl;
                std::string source{codes[i]};
                std::string neighbour{codes[j]};
                relationship rel{series_code, threshold, relation}; //create relationship object
                if(graph[source].edges.find(neighbour) == graph[source].edges.end()) { //if the neighbour key DNE, we create a new relationship entry
                    graph[source].edges[neighbour] = std::vector<relationship>{rel}; //create vector at neighbour key
                    hasAdded = true;
                } else {
                    bool hasDupe{false}; //flag to check if we already have this relationship between the source and neighbour
                    for(const auto& r : graph[source].edges[neighbour]) { //check if the relationship already exists
                        if(r == rel) { //if it does, we don't need to add it again
                            hasDupe = true;
                            break; //end loop if dupe found
                        }
                    }
                    if(!hasDupe) {
                        graph[source].edges[neighbour].push_back(rel); //add relationship to existing neighbour
                        hasAdded = true;
                    }
                }
            }
        }
    }
    return hasAdded;
}

void CountryGraph::printRelationships(std::string countryCode) { //debugging function to print
    if(graph.find(countryCode) == graph.end()) { //if the country code DNE, we fail
        std::cout<<"no relationships"<<std::endl;
        return;
    }
    std::unordered_map<std::string, std::vector<relationship>> relationships = graph[countryCode].edges; //get the relationships for the country code
    for(const auto& rels : relationships){ //loop through each relationship and print the neighbour and relationships
        std::cout<<"neighbour: "<<rels.first;
        std::cout<<", relationships: ";
        for(const auto& rel : rels.second) {
            rel.print();
        }
    }
    return;
}

void CountryGraph::checkRels() { //debugging function to print all relationships in the graph
    for(const auto& pair : graph) {
        std::cout<<"country code: "<<pair.first<<std::endl;
        std::cout<<"relationships: "<<std::endl;
        for(const auto& rels : pair.second.edges) {
            std::cout<<"neighbour: "<<rels.first<<", relationships: ";
            for(const auto& rel : rels.second) {
                rel.print();
            }
            std::cout<<std::endl;
        }
    }
    return;
}

void CountryGraph::adj(std::string countryCode, HashTable * hash) {
    if(graph.find(countryCode) == graph.end()) { //if the country code DNE, we fail
        std::cout<<"failure"<<std::endl;
        return;
    }
    bool hasRels{false}; //flag to check if we have any relationships
    for(const auto& pair : graph.at(countryCode).edges) { //loop through each relationship and print the neighbour country code
        std::cout<<hash->getCountryFromCode(pair.first)<<" ";
        hasRels = true;
    }
    if(!hasRels) { //if we don't have any relationships, we print none
        std::cout<<"none";
    }
    std::cout<<std::endl;
    return;
}

bool CountryGraph::path(std::string cc1, std::string cc2) {//DFS to find a path between two countries
    std::stack<std::string> stack; //stack to hold the countries to visit
    std::unordered_set<std::string> visited; //set to hold the countries we've visited

    stack.push(cc1); //push the first country onto the stack
    visited.insert(cc1); //mark the first country as visited

    while(!stack.empty()) { //while there are countries to visit
        std::string current = stack.top(); //get the current country
        stack.pop(); //pop the current country off the stack

        if(current == cc2) { //if we found the target country, we return true
            return true;
        }

        for(const auto& neighbour : graph[current].edges) { //loop through each neighbour of the current country
            const std::string& neighbourCode = neighbour.first; //get the neighbour country code
            if(visited.insert(neighbourCode).second) { //use functionality of unordered set by inserting the neighbour code and checking if it was already in the set
                stack.push(neighbourCode); //if it wasn't in the set, we push it onto the stack
            }
        }
    }
    return false; //if we finish the loop and didn't find the target country, we return false
}

void CountryGraph::relationships(std::string cc1, std::string cc2) {
    if(graph[cc1].edges.find(cc2) == graph[cc1].edges.end()) { //if the country code DNE, we fail
        std::cout<<"none"<<std::endl;
        return;
    } else {
        for(const auto& rel : graph[cc1].edges[cc2]) { //if the country code exists, we print the relationships
            rel.print();
        }
        std::cout<<std::endl;
    }
    return;
}