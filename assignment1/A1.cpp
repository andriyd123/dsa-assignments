/*
    Andriy Demyanyuk
    CSS 343
    1/27/2025
    Assignemnt 1
    This file includes test cases to test functionality of turtleprogram. 
*/

#include "turtleprogram.h"
#include <iostream>
using namespace std;

int main()   
{
    // Provided test cases
    TurtleProgram tp1;
    cout << "tp1: " << tp1 << endl;
    TurtleProgram tp2("F", "10");
    cout << "tp2: " << tp2 << endl;
    TurtleProgram tp3("R", "90");
    tp1 = tp2 + tp3;
    cout << "tp1 now as tp2+tp3: " << tp1 << endl;
    tp1 = tp2 * 3;
    cout << "tp1 now as tp2 * 3: " << tp1 << endl;
    TurtleProgram tp4(tp1);
    cout << "tp4 is a copy of tp1: " << tp4 << endl;
    TurtleProgram tp5("F", "10");
    cout << "tp5: " << tp5 << endl;
    cout << boolalpha;
    cout << "tp2 and tp5 are == to each other: " << (tp2 == tp5) << endl;
    cout << "tp2 and tp3 are != to each other: " << (tp2 != tp3) << endl;
    cout << "index 0 of tp2 is " << tp2.getIndex(0) << endl;
    tp2.setIndex(0, "R");
    tp2.setIndex(1, "90");
    cout << "tp2 after 2 calls to setIndex: " << tp2 << endl;
    cout << "tp2 and tp3 are == to each other: " << (tp2 == tp3) << endl;
    // need to write additional tests for += *=

    //Test Addition-Assignment Operator
    tp5 += tp4;
    cout << "tp5 after += tp4: " << tp5 << endl; 

    //Test Multiplication-Assignment Operator
    TurtleProgram tp6("F", "10"); 
    tp6 *= 2;
    cout << "tp6 after *= 2: " << tp6 << endl; 


    //Edge Case Empty Program
    TurtleProgram emptyProgram;
    cout << "emptyProgram: " << emptyProgram << endl; 

    //Edge Case Large Program
    TurtleProgram large_program("F", "1");
    large_program *= 1000; 
    cout << "Length of large_program: " << large_program.getLength() << endl; 

    //Edge Case Invalid Index Access
    try 
    {
        cout << "Accessing invalid index in tp2: " << tp2.getIndex(5) << endl;
    } catch (const out_of_range& e) 
    {
        cout << "out_of_range exception: " << e.what() << endl; 
    }

    //Edge Case Self-Assignment
    tp2 = tp2;
    cout << "tp2 after self-assignment: " << tp2 << endl; 

    //Edge Case Multiplication by 0
    TurtleProgram tp7 = tp4 * 0;
    cout << "tp7 (tp4 * 0): " << tp7 << endl; 

  
    cout << "Done." << endl;

    return 0;
}
