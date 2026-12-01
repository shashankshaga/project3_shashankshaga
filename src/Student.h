#pragma once

#include <string>
#include <vector>

using namespace std;

// All these students stored in the students map
class Student {

    public: 

        string name;
        string id;
        int location; // easier to compare as an int
        vector<string> classes;

        
        Student(string name, string id, int location, vector<string> classes){

            this->name = name;
            this->id = id;
            this->location = location;
            this->classes = classes;
        }
            
        
};