/*
    Andriy Demyanyuk
    CSS 343
    1/27/2025
    Assignemnt 1
    Description: This class represents instructionsstored in a dynamically allocatedarray. 
    Provides ability to add,modify, and combine instructions. 
*/

#ifndef TURTLEPROGRAM_H
#define TURTLEPROGRAM_H

#include <iostream>
#include <string>

using namespace std; 

class TurtleProgram {

public:
    //Constructors and Destructor
    TurtleProgram(); 
    TurtleProgram(const string& command1, const string& command2); 
    TurtleProgram(const TurtleProgram& other); 
    ~TurtleProgram(); 


    //Setters and Getters
    int getLength() const; 
    string getIndex(int index) const; 
    void setIndex(int index, const string& str); 

    //Overloaded Operators
    TurtleProgram& operator=(const TurtleProgram& other); 
    bool operator==(const TurtleProgram& other) const; 
    bool operator!=(const TurtleProgram& other) const; 
    TurtleProgram operator+(const TurtleProgram& other) const;
    TurtleProgram& operator+=(const TurtleProgram& other); 
    TurtleProgram operator*(int times) const; 
    TurtleProgram& operator*=(int times); 

    friend ostream& operator<<(ostream& out, const TurtleProgram& tp); 

private:
    string* instructions; 
    //number of strings
    int size; 

    //Helper 
    void copy(const TurtleProgram& other); 
};

#endif