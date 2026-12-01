#include "CampusCompass.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include<vector>

using namespace std;

// helpful resources for parsing ...
// https://www.geeksforgeeks.org/cpp/stringstream-c-applications/


bool CampusCompass::insert(stringstream &ss) {

    string command;
    getline(ss, command);

    // this is to ensure that there are quotes in the command to find the name
    size_t q1 = command.find('"');
    size_t q2 = command.find('"', q1 + 1);

    // making sure they exist
    if(q1 == string::npos || q2 == string::npos){
        cout << "unsuccessful" <<endl;
        return false;
    }

    // the name rests between the quotes
    string name = command.substr(q1 + 1, q2 - q1 -1 );


    // rest is literally the rest of the the values
    stringstream rest(command.substr(q2 + 1));
    string id;
    string location;
    int n;

    if (!(rest >> id >> location >> n)) {
        cout << "unsuccessful" << endl;
        return false;
    }

    // validation for the location of the student
    bool locationIsNumber = !location.empty();
    for (char c: location){
        if (!isdigit(c)){
            locationIsNumber = false;
        }
    }

    // All checks for the input function 
    if(!isValidName(name) || !isValidId(id) || students.count(id) || !locationIsNumber || n < 1 || n > 6){
        cout << "unsuccessful" << endl;
        return false;
    }

    // validating the classes and ensures no duplicates.
    // stores all student's classes
    vector<string> classes;
    string classCode;
    while(rest >> classCode) {

        bool isDuplicate = find(classes.begin(), classes.end(), classCode) != classes.end();

        if(!isValidClassCode(classCode) || !classLocations.count(classCode) || isDuplicate){
            cout <<"unsuccessful" << endl;
            return false;
        }

        classes.push_back(classCode);
    }

    // ensures that the number of classes are what the number mentioned in the input
    if((int)classes.size() != n){
        cout << "unsuccessful" << endl;
        return false;
    }

    students.insert({id, Student(name, id, stoi(location), classes)});

    cout << "successful" << endl;
    return true;
}


bool CampusCompass::remove(stringstream &ss) {

    string id;
    // important to ensure that we dont erase on an empty students map.
    if(!(ss >> id) || !students.count(id)){
        cout << "unsuccessful" << endl;
        return false;
    }

    
    students.erase(id);
    cout << "successful" << endl;
    return true;
}


bool CampusCompass::replaceClass(stringstream &ss){
    string id;
    string classCode1;
    string classCode2;
    if(!(ss >> id >> classCode1 >> classCode2) || !students.count(id) || !classLocations.count(classCode2) || !classLocations.count(classCode1)){
        cout << "unsuccessful" << endl;
        return false;
    }

    vector<string> &student_classes = students.at(id).classes;

    // checks if classes are there are not 
    auto current = find(student_classes.begin(), student_classes.end(), classCode1);
    bool exists = find(student_classes.begin(), student_classes.end(), classCode2) != student_classes.end();

    if (current == student_classes.end() || exists) {
        cout << "unsuccessful" << endl;
        return false;
    }

    *current = classCode2;
    cout << "successful" << endl;
    return true;
}

bool CampusCompass::removeClassHelper(const string &id, const string &classCode) {

    vector<string> &student_classes = students.at(id).classes;

    auto exists = find(student_classes.begin(), student_classes.end(), classCode);

    if(exists == student_classes.end()){
        return false;
    }


    student_classes.erase(exists);
    if(student_classes.empty()){
        students.erase(id);
    }
    return true;
}

bool CampusCompass::dropClass(stringstream &ss) {
    string id;
    string classCode;

    // ensures valid student id and code
    if(!(ss >> id >> classCode) || !students.count(id) || !classLocations.count(classCode)){
        cout << "unsuccessful" << endl;
        return false;
    }

    if(!removeClassHelper(id, classCode)){
        cout << "unsuccessful" << endl;
        return false;
    }

    cout << "successful" << endl;
    return true;
}

bool CampusCompass::removeClass(stringstream &ss) {

    string classCode;
    if(!(ss >> classCode) || !isValidClassCode(classCode) || !classLocations.count(classCode)) {
        cout << "unsuccessful" << endl;
        return false;
    }

    // copy so that we dont lose values when removing
    vector<string> copy;
    for (auto &values : students) {
        copy.push_back(values.first);
    }

    // counter for removal
    int result = 0;
    for (const string &id : copy) {
        // useful helper to remove for repeatbility between dropClass and this function
        if (removeClassHelper(id, classCode)){
            result++;
        }
    }

    if (result == 0) {
        cout << "unsuccessful" << endl;
    }
    cout << result << endl;
    return true;
}

bool CampusCompass::checkEdgeStatus(stringstream &ss){

    int src;
    int dest; 

    if (!(ss >> src >> dest)) {
        cout << "unsuccessful" << endl;
        return false;
    }
    
    cout << graph.edgeStatus(src, dest) << endl;
    return true;
}

bool CampusCompass::toggleEdgesClosure(stringstream &ss) {
    
    int n;
    if (!(ss >> n)) {
        cout << "unsuccessful" << endl;
        return false;
    }

    // for multiple toggle values
    for (int i =0; i < n; i++){

        int src, dest;

        if (!(ss >> src >> dest)) {
            cout << "unsuccessful" << endl;
            return false;
        }

        graph.toggleEdge(src, dest);
    }

    cout << "successful" << endl;
    return true;
}

bool CampusCompass::isConnected(stringstream &ss){

    int src, dest;
    if (!(ss >> src >> dest)) {
        cout << "unsuccessful" << endl;
        return false;
    }

    if(!graph.isConnected(src, dest)){
        cout << "unsuccessful" << endl;
        return false;
    }

    cout << "successful" << endl;
    return true;
}

bool CampusCompass::printShortestEdges(stringstream &ss){

    string id;
    ss >> id;

    if (students.count(id) == 0) {
        cout << "unsuccessful" << endl;
        return false;
    }

    Student student = students[id];

    map<int, int> parent;
    map<int, int> dist = graph.shortestEdges(student.location, parent);

    // Just to ensure classes are in alpha order
    vector<string> classes = student.classes;
    sort(classes.begin(), classes.end());

    cout << "Time For Shortest Edges: " << student.name << endl;
    for (int i = 0; i < classes.size(); i++){
        string classcode = classes[i];
        int location = classLocations[classcode];

        int time;
        if (dist.count(location) > 0){
            time = dist[location];
        } else {
            time = -1;
        }
        cout << classcode << ": " << time << endl;
    }
    return true;
}

bool CampusCompass::printStudentZone(stringstream &ss){

    string id;
    ss >> id;

    if (students.count(id) == 0) {
        cout << "unsuccessful" << endl;
        return false;
    }

    Student student = students[id];

    map<int, int>parent;
    map<int, int> dist = graph.shortestEdges(student.location, parent);

    set<int> nodes;
    nodes.insert(student.location);

    
    for (int i = 0; i < student.classes.size(); i++){
        string classCode = student.classes[i];
        int current = classLocations[classCode];

        if (dist.count(current) > 0) {
            while (current != student.location) {
                nodes.insert(current);
                current = parent[current];
            }
        }
    }

    // we call the studentZone function to get the mst cost
    cout << "Student Zone Cost For " << student.name << ": " << graph.studentZone(nodes) << endl;
    return true;
}

