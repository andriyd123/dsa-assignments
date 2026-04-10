/*
    Andriy Demyanyuk
    CSS 343
    1/27/2025
    Assignemnt 1
    This turtleprogram.cpp is the implementation of turtleprogram.h. This file includes
    constructos,destructors, operator overloads, and getters/setters. 
*/

#include "turtleprogram.h"
#include <stdexcept>
#include <iostream>

using namespace std; 

// Default Constructor
TurtleProgram::TurtleProgram() 
{
    instructions = nullptr; 
    size = 0;  
}

// Parameterized Constructor
TurtleProgram::TurtleProgram(const string& command1, const string& command2) 
{
    size = 2;
    instructions = new string[size];
    instructions[0] = command1;
    instructions[1] = command2;
}

// Copy Constructor
TurtleProgram::TurtleProgram(const TurtleProgram& other) 
{
    copy(other);
}

// Destructor
TurtleProgram::~TurtleProgram() 
{
    delete[] instructions; 
}

// Helper to copy data from another TurtleProgram
void TurtleProgram::copy(const TurtleProgram& other) 
{
    size = other.size;
    instructions = new string[size];
    for (int i = 0; i < size; ++i) 
    {
        instructions[i] = other.instructions[i];
    }
}

// = Operator
TurtleProgram& TurtleProgram::operator=(const TurtleProgram& other) 
{
    if (this != &other) 
    {
        delete[] instructions; 
        copy(other);           
    }
    return *this;
}

// == Operator
bool TurtleProgram::operator==(const TurtleProgram& other) const 
{
    if (size != other.size) return false;
    for (int i = 0; i < size; ++i) 
    {
        if (instructions[i] != other.instructions[i]) 
        {
            return false;
        }
    }
    return true;
}

// != Operator
bool TurtleProgram::operator!=(const TurtleProgram& other) const 
{
    return !(*this == other);
}

// + Operator
TurtleProgram TurtleProgram::operator+(const TurtleProgram& other) const 
{
    TurtleProgram result;
    result.size = size + other.size;
    result.instructions = new string[result.size];
    for (int i = 0; i < size; ++i) 
    {
        result.instructions[i] = instructions[i];
    }
    for (int i = 0; i < other.size; ++i) 
    {
        result.instructions[size + i] = other.instructions[i];
    }
    return result;
}

// += Operator
TurtleProgram& TurtleProgram::operator+=(const TurtleProgram& other) 
{
    *this = *this + other;
    return *this;
}

// * Operator
TurtleProgram TurtleProgram::operator*(int times) const 
{
    if (times <= 0) 
    {
        return TurtleProgram(); 
    }

    TurtleProgram result;
    result.size = size * times;
    result.instructions = new string[result.size];
    for (int i = 0; i < times; ++i) 
    {
        for (int j = 0; j < size; ++j) 
        {
            result.instructions[i * size + j] = instructions[j];
        }
    }
    return result;
}

// *= Operator
TurtleProgram& TurtleProgram::operator*=(int times) 
{
    *this = *this * times;
    return *this;
}

// Getters
int TurtleProgram::getLength() const 
{
    return size;
}

string TurtleProgram::getIndex(int index) const 
{
    if (index < 0 || index >= size) 
    {
        throw out_of_range("Index out of bounds");
    }
    return instructions[index];
}

// Setter
void TurtleProgram::setIndex(int index, const string& str) 
{
    if (index < 0 || index >= size) 
    {
        throw out_of_range("Index out of bounds");
    }
    instructions[index] = str;
}

// Overloaded Output Operator
ostream& operator<<(ostream& out, const TurtleProgram& tp) 
{
    out << "[";
    for (int i = 0; i < tp.size; ++i) 
    {
        out << tp.instructions[i];
        if (i < tp.size - 1) out << " ";
    }
    out << "]";
    return out;
}
