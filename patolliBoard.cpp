#include "patolliBoard.h"
#include <iostream>
#include <iomanip>
#include <string>


PatolliBoard::PatolliBoard() {
    //Dynamic Allocation of 2D array
    verticalGrid = new char*[16];         // Create an array of pointers to char(row)
    for (int i = 0; i < 16; i++) {
        verticalGrid[i] = new char[2];    // Create an array of char for each row(col)
        for (int j = 0; j < 2; j++) {
            verticalGrid[i][j] = ' ';     // Initialize each index to ' '
        }
    }
    horizontalGrid = new char*[2];        // Create an array of pointers to char(row)
    for (int i = 0; i < 2; i++) {
        horizontalGrid[i] = new char[16]; // Create an array of char for each row(col)
        for (int j = 0; j < 16; j++) {
            horizontalGrid[i][j] = ' ';   // Initialize each index to ' '
        }
    }
    //These values intersect and we always want them to reference eachother in order to 
    //'glue' the grids together into one board
    horizontalGrid[0][7] = verticalGrid[7][0]; 
    horizontalGrid[1][8] = verticalGrid[8][1];
}

void PatolliBoard::display() {
    std::cout << "\t      -----" << std::endl;
    for (int i = 0; i < 16; i++) {
        if (i == 7) {
            std::cout << std::endl << std::string(33,'-') << std::endl;
            for (int r = 0; r < 2; r++) {
                std::cout << '|';
                for (int c = 0; c < 16; c++) {
                    std::cout <<  this->getHGrid()[r][c] << '|';
                }
                std::cout << std::endl << std::string(33,'-')  << std::endl;
            }
            i = 8;
            continue;
        }
        std::cout << "\t      ";
        for (int j = 0; j < 2; j++) {
            std::cout << '|' << this->getVGrid()[i][j]; 
        } 
        std::cout << '|';
        if (i != 6){
            std::cout << std::endl << "\t      " << "-----" << std::endl;
        }
    }
}
void PatolliBoard::clear() {
    #ifdef _WIN32
        system("CLS"); // For Windows
    #else
        system("clear"); // For Unix systems (Linux, macOS)
    #endif 
}
