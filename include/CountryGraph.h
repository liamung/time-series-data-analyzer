#ifndef COUNTRYGRAPH_H
#define COUNTRYGRAPH_H
#include "LinkedList.h"
#include "HashTable.h"
#include <iostream>
#include <unordered_map>
#include <vector>
#include <stack>
#include <unordered_set>

class CountryGraph {
    private:
        struct relationship {
            //data values for the relationship
            std::string series_code{};
            double threshold{};
            std::string relation{};

            bool operator==(const relationship& other) const { //overload == operator to compare relationships
                return series_code == other.series_code && threshold == other.threshold && relation == other.relation;
            }
            void print() const { //print the relationship
                std::cout << "(" << series_code << " " << threshold << " " << relation << ") ";
            }
        
        };
        struct rels { //holds the relationships for a country
            std::unordered_map<std::string, std::vector<relationship>> edges{};
        };
        std::unordered_map<std::string, rels> graph; //<source country code, <neighbour country code, relationships>>
    public:
        CountryGraph();
        ~CountryGraph();
        void addCountry(LinkedList * country);
        void listCountries();
        bool upEdges(std::vector<std::string> codes, std::string series_code, double threshold, std::string relation);
        void printRelationships(std::string countryCode);
        void checkRels();
        void adj(std::string countryCode, HashTable * hash);
        bool path(std::string cc1, std::string cc2);
        void relationships(std::string cc1, std::string cc2);


};

#endif