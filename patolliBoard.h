#ifndef PATOLLIBOARD_H
#define PATOLLIBOARD_H

class PatolliBoard {
    private:
        //The board is made up of two grids, one horizontal and one vertical
        char** horizontalGrid;
        char** verticalGrid;
    public:
        //constructor
        PatolliBoard();
        //getters
        char** getHGrid() {return horizontalGrid;} 
        char** getVGrid() {return verticalGrid;}
        char getHCell(int hRow, int hCol) {return this->horizontalGrid[hRow][hCol];}
        char getVCell(int vRow, int vCol) {return this->verticalGrid[vRow][vCol];}
        //setter
        void setHCell(int row, int col, char p) {this->horizontalGrid[row][col]=p;}  
        void setVCell(int row, int col, char p) {this->verticalGrid[row][col]=p;} 
        //Board Functions
        void display();
        void clear();

};
#endif