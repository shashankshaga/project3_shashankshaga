#include "CampusCompass.h"

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

CampusCompass::CampusCompass() {
    // initialize your object
}

bool CampusCompass::ParseCSV(const string &edges_filepath, const string &classes_filepath) {
    // return boolean based on whether parsing was successful or not


    // opens files
    ifstream edgesFile(edges_filepath);
    ifstream classesFile(classes_filepath);

    // above commands actually worked / opened
    if(!edgesFile.is_open() || !classesFile.is_open()){
        return false;
    }
    

    string line;
    getline(edgesFile, line);

    while(getline(edgesFile, line)) {

        // goes through each line and adds to graph
        stringstream ss(line);
        string id1, id2, name1, name2, time;;
        getline(ss, id1, ',');
        getline(ss, id2, ',');
        getline(ss, name1, ',');
        getline(ss, name2, ',');
        getline(ss, time, ',');
        // Actually creates the graph
        graph.addEdge(stoi(id1), stoi(id2), stoi(time));
        
    }

    getline(classesFile, line);
    while(getline(classesFile, line)){
        stringstream ss(line);
        string code, location;
        getline(ss, code, ',');
        getline(ss, location, ',');
        // Stores in the map
        classLocations[code] = stoi(location);
    }

    return true;
}

bool CampusCompass::ParseCommand(const string &command) {
    // do whatever regex you need to parse validity
    // hint: return a boolean for validation when testing. For example:
    bool is_valid = true; // replace with your actual validity checking

    // converts the line to a stream
    stringstream cin(command);
    string first;

    // assigns the first word to cmd 
    cin >> first;
    // after assigning ss only stores the remaining part after the function call

    if(first == "insert") {
        return insert(cin);
    } else if (first == "remove"){
        return remove(cin);
    } else if (first == "dropClass"){
        return dropClass(cin);
    } else if (first == "replaceClass"){
        return replaceClass(cin);
    } else if (first == "removeClass"){
        return removeClass(cin);
    } else if (first == "toggleEdgesClosure"){
        return toggleEdgesClosure(cin);
    } else if (first == "checkEdgeStatus"){
        return checkEdgeStatus(cin);
    } else if (first  == "isConnected"){
        return isConnected(cin);
    } else if (first == "printShortestEdges"){
        return printShortestEdges(cin);
    }else if (first == "printStudentZone"){
        return printStudentZone(cin);

    }else{
        cout << "unsuccessful"<< endl;
        return false;
    }
}

// helper validation functions 
bool CampusCompass::isValidId(const string &id) {

    if( id.size() != 8 ){
        return false;
    }

    for (char c: id) {
        if(!isdigit(c)) return false;
    }
    return true;
}

bool CampusCompass::isValidName(const string &name) {

    if (name.empty()) {
        return false;
    }
    for (char c: name) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }

    return true;
}

bool CampusCompass::isValidClassCode(const string &code){

    if(code.size() != 7){
        return false;
    }

    // alpha and digits check
    for (int i = 0; i < 3; i++){
        if (!isupper(code[i])){
            return false;
        }
    }

    for (int i = 3; i < 7; i++) {
        if (!isdigit(code[i])){
            return false;
        }
    }
    return true;
}