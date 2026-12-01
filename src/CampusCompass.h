#pragma once
#include <string>
#include <map>

#include "Graph.h"
#include "Student.h"
#include <sstream>

using namespace std;

class CampusCompass {
private:
    // Think about what member variables you need to initialize
    // perhaps some graph representation?
    Graph graph; 

    map< string, int> classLocations; // maps class name to num
    map<string, Student> students; // Student Storage using ID

    // Input validation functions
    bool isValidId(const string &id);
    bool isValidName(const string &name);
    bool isValidClassCode(const string &code);
    
    // Required Functions
    bool insert(stringstream &ss);
    bool remove(stringstream &ss);
    bool dropClass(stringstream &ss);
    bool replaceClass(stringstream &ss);
    bool removeClass(stringstream &ss);
    bool toggleEdgesClosure(stringstream &ss);
    bool checkEdgeStatus(stringstream &ss);
    bool isConnected(stringstream &ss);
    bool printShortestEdges(stringstream &ss);
    bool printStudentZone(stringstream &ss);
    
    // helper function 
    bool removeClassHelper(const string&id, const string &classCode);

public:
    // Think about what helper functions you will need in the algorithm
    CampusCompass(); // constructor
    bool ParseCSV(const string &edges_filepath, const string &classes_filepath);
    bool ParseCommand(const string &command);
};
