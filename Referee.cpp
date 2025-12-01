#include "Referee.h"
#include <iostream>
#include <cmath>
#include <cctype>
#include <string>

Referee::~Referee() {
    //Vertical 2D Array
    for (int i = 0; i < 16; i++) {
        delete[] refToBoard.getVGrid()[i]; // Deallocate memory for each row
    }
    delete[] refToBoard.getVGrid(); // Deallocate memory for the array of pointers
    //Horizontal 2D Array
    for (int i = 0; i < 2; i++) {
        delete[] refToBoard.getHGrid()[i]; // Deallocate memory for each row
    }
    delete[] refToBoard.getHGrid(); // Deallocate memory for the array of pointers

    delete [] refPlayerL.getPiecesL();
    delete [] refPlayerN.getPiecesN();
}

bool Referee::captureCheck(char &p, int &idx, int r, int c) {
    char x = this->getBoard().getHCell(r, c); // holds the value of piece on occupied cell
    int asciiX = static_cast<int>(x);
    // If this->getPlayerL() is calling captureCheck():
    //  verify that the cell in question is occupied by a this->getPlayerN() piece
    if (this->getPlayerL().getPiecesL()!= nullptr) {
        // 1-6 = 49-54 in ASCII
        if (asciiX >= 49 && asciiX <= 54) {
            idx = asciiX - 49;
            p = x;
            return true;
        }
        return false;
    }
    // If this->getPlayerN() is calling captureCheck():
    //  verify that the cell in question is occupied by a this->getPlayerL() piece
    if (this->getPlayerN().getPiecesN()!= nullptr) {
        // A-F = 65-70 in ASCII
        if (asciiX >= 65 && asciiX <= 70) {
            idx = asciiX - 65;
            p = x;
            return true;
        }
        return false;
    }
    else {
        std::cout << "captureCheck() Error!" << std::endl;
        return false;
    }
}

void Referee::captured(Players& P, int idx, int r, int c) {
    // Reset position, set to 'not in play', take off board, etc.
    // When N is captured, called by L
    if (P.getIsL()) {
        this->getPlayerN().resetPiece(idx);
        this->getBoard().setHCell(r, c, ' ');
         std::cout << "PlayerL captured PlayerN's piece: " << this->getPlayerN().getPiecesN()[idx].getSymbol() << std::endl
              << "Piece \'" << this->getPlayerN().getPiecesN()[idx].getSymbol() << "\' has been returned to PlayerN's piece pool" 
              << std::endl << std::endl;
    }
    // Reset position, set to 'not in play', take off board, etc.
    // When L is captured, called by N
    else if (P.getIsN()) {
        this->getPlayerL().resetPiece(idx);
        this->getBoard().setHCell(r, c, ' ');
        std::cout << "PlayerN captured PlayerL's piece: " << this->getPlayerL().getPiecesL()[idx].getSymbol() << std::endl
             << "Piece \'" << this->getPlayerL().getPiecesL()[idx].getSymbol() << "\' has been returned to PlayerL's piece pool"
             << std::endl << std::endl;

    }
}
void Referee::turnL(PlayerL& P) { 
    char piece = ' ';
    int p = 0;
    int idx = 0;
    int roll = 0;
    roll = P.roll();

    getPiece:
    std::cout << "Your roll is:" << roll << std::endl;
    std::cout << "Player L select Piece(:A, B, C, D, E, F) -1(forfeit move) ";
    std::cin >> piece;
    checkPiece:
    piece = toupper(piece);
    p = static_cast<int>(piece);
    if (p >= 65 && p <= 70) {
        idx = p - 65;
    } else if (p == 45) { // -1 condition
        std::cin.ignore(1000,'\n');
        idx = -1;
    } else {
        std::cout << "Error: Invalid Input" << std::endl
             << "Reenter Piece: ";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cin >> piece;
        std::cout << std::endl;
        goto checkPiece;
    }
    if (p != 45 || idx != -1) { // checks if turn is skipped
        // spawn: (9,1) must be clear, can't be in play, can't be a scored piece
        if ((this->getBoard().getVCell(9, 1) == ' ') && (!P.getPiecesL()[idx].getIsInPlay() && !P.getPiecesL()[idx].getIsScored())) { 
            P.getPiecesL()[idx].setCell(9, 1);
            P.getPiecesL()[idx].setIsInPlay(true);
            P.getPiecesL()[idx].setIsVertical(true);
            this->getBoard().setVCell(9, 1, P.getPiecesL()[idx].getSymbol());
        }
        // if already spawned in then move pieces
        else if ((P.getPiecesL()[idx].getIsInPlay() && !P.getPiecesL()[idx].getIsScored()) && roll != 0) { 
            this->move(P, roll, P.getPiecesL()[idx].getSymbol(), idx);
        } 
        else {
            std::cout << "Error: Invalid Input" << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            goto getPiece;
        }
    }
}

void Referee::turnN(PlayerN& P) {
    int pieceI = 0;
    char piece = ' ';
    int roll = 0;
    roll = P.roll();

    getPiece:
    std::cout << "Your roll is:" << roll << std::endl;
    std::cout << "Player N select Piece(:1, 2, 3, 4, 5, 6) -1(forfeit move) ";
    std::cin >> pieceI;
    while (std::cin.fail() == true || ((pieceI < -1 || pieceI > 6) || pieceI == 0)) {
        std::cout << "Error: Invalid Input" << std::endl
             << "Reenter Piece:";
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cin >> pieceI;
        std::cout << std::endl;
    }
    if (pieceI != -1) {
        piece = static_cast<char>(pieceI);
        pieceI--;//update to idx value
        //spawn: (6,0) must be clear, can't be in play, can't be a scored piece
        if ((this->getBoard().getVCell(6, 0) == ' ') && (!P.getPiecesN()[pieceI].getIsInPlay()&&!P.getPiecesN()[pieceI].getIsScored())) { // spawn
            P.getPiecesN()[pieceI].setCell(6, 0);
            P.getPiecesN()[pieceI].setIsInPlay(true);
            P.getPiecesN()[pieceI].setIsVertical(true);
            this->getBoard().setVCell(6, 0, P.getPiecesN()[pieceI].getSymbol());
        }
        // if not spawning then move piece
        else if ((P.getPiecesN()[pieceI].getIsInPlay() && !P.getPiecesN()[pieceI].getIsScored()) && roll != 0) 
            this->move(P, roll, P.getPiecesN()[pieceI].getSymbol(), pieceI);
        else {
            std::cout << "Error: Invalid Input" << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            goto getPiece;
        }
    }
}
void Referee::move(Players& P, int roll, char piece, int idx) {
    int i = roll;
    int sum = 0;  // New Position
    int temp = 0; // If applicable, temp == newRow/newCol, occurs when moving to new row or col on the vertical or horizontal array
    char p = ' '; // Holds value of a piece in cases where capturing is applicable
    int idx2 = 0;

    // resets previous position on board, essentially emulates the user picking the piece up from the board
    if (this->getPlayer(P).getPieces()[idx].getIsVertical()) {
        this->getBoard().setVCell(this->getPlayer(P).getPieces()[idx].getRow(), this->getPlayer(P).getPieces()[idx].getCol(), ' ');
    } 
    if (this->getPlayer(P).getPieces()[idx].getIsHorizontal()) {
        this->getBoard().setHCell(this->getPlayer(P).getPieces()[idx].getRow(), this->getPlayer(P).getPieces()[idx].getCol(), ' ');
    }
    if (this->getPlayer(P).getPieces()[idx].getRow() == 7 && this->getPlayer(P).getPieces()[idx].getCol() == 0) {
        this->getBoard().setHCell(0, 7, ' ');
    }
    else if (this->getPlayer(P).getPieces()[idx].getRow() == 8 && this->getPlayer(P).getPieces()[idx].getCol() == 1) {
        this->getBoard().setHCell(1, 8, ' ');
    }


    if (this->getPlayer(P).getPieces()[idx].getIsVertical()) {
        // VR [8][1]->[15][1]
        if ((this->getPlayer(P).getPieces()[idx].getCol() == 1) && (this->getPlayer(P).getPieces()[idx].getRow() >= 8 && this->getPlayer(P).getPieces()[idx].getRow() <= 15)) { 
            sum = this->getPlayer(P).getPieces()[idx].getRow() + i;
            std::cout << sum << std::endl;
            temp = 15 - (sum - 15) + 1;
            std::cout << temp << std::endl;
            if (sum > 15) {
                if (this->getBoard().getVCell(temp, 0) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(temp, 0);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else {
                if (this->getBoard().getVCell(sum, 1) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(sum, 1);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        }
        // VR [15][0]->[8][0],H[1][7]: capture area
        else if ((this->getPlayer(P).getPieces()[idx].getCol() == 0) && (this->getPlayer(P).getPieces()[idx].getRow() >= 8)) { 
            sum = this->getPlayer(P).getPieces()[idx].getRow() - i;
            temp = sum - 1;
            if (sum <= 8) {
                this->getPlayer(P).getPieces()[idx].flipAxis();
                if (this->getBoard().getHCell(1, temp) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(1, temp);
                }
                // checks for an oppenent piece to capture at H[1][7] which is =to V[8][0]
                // if ((nextCell is occupied)and(newCol is 7) and (captureCheck is True))
                else if (((this->getBoard().getHCell(1, 7) != ' ') && (sum == 8)) && (this->captureCheck(p, idx2, 1, 7))) {
                    this->captured(P, idx2, 1, 7);
                    this->getPlayer(P).getPieces()[idx].setCell(1, 7);
                }
                else {
                    this->getPlayer(P).getPieces()[idx].flipAxis();
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else {
                if (this->getBoard().getVCell(sum, 0) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(sum, 0);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        }
        // VR [7][0]->[0][0]
        else if ((this->getPlayer(P).getPieces()[idx].getRow() <= 7) && (this->getPlayer(P).getPieces()[idx].getCol() == 0)) { 
            sum = this->getPlayer(P).getPieces()[idx].getRow() - i;
            temp = abs(sum) - 1;
            std::cout << temp << std::endl;
            if (sum < 0) {
                if (this->getBoard().getVCell(temp, 1) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(temp, 1);
                } else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else {
                if (this->getBoard().getVCell(sum, 0) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(sum, 0);
                } else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        }
        // VR [0][1]->[7][1],[0][8]: Capture area
        else if ((this->getPlayer(P).getPieces()[idx].getRow() <= 7) && (this->getPlayer(P).getPieces()[idx].getCol() == 1)) { 
            sum = this->getPlayer(P).getPieces()[idx].getRow() + i;
            temp = sum + 1;
            if (sum >= 7) {
                //move to horizontal array
                this->getPlayer(P).getPieces()[idx].flipAxis();
                if (this->getBoard().getHCell(0, temp) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(0, temp);
                }
                // checks for an opponent piece to capture at H[0][8] which is equal to V[7][1]
                // if ((nextCell is occupied) and (newCol is 8) and (captureCheck is True))
                else if (((this->getBoard().getHCell(0,8) != ' ') && (temp == 8)) && (this->captureCheck(p, idx2, 0, 8))) {
                    this->captured(P, idx2, 0, 8);
                    this->getPlayer(P).getPieces()[idx].setCell(0, 8);
                }
                else {
                    this->getPlayer(P).getPieces()[idx].flipAxis();
                }
            }
            else {
                if (this->getBoard().getVCell(sum, 1) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(sum, 1);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        } else {
            std::cout << "Illegal move!" << std::endl; 
        }
    }




    else if (this->getPlayer(P).getPieces()[idx].getIsHorizontal()) {
        // HC [1][7]->[1][0]
        if ((this->getPlayer(P).getPieces()[idx].getRow() == 1) && (this->getPlayer(P).getPieces()[idx].getCol() <= 7)) { 
            sum = this->getPlayer(P).getPieces()[idx].getCol() - i;
            temp = abs(sum) - 1;
            if (sum < 0) {
                if (this->getBoard().getHCell(0, temp) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(0, temp);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else {
                if (this->getBoard().getHCell(1, sum) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(1, sum);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        }
        // HC [0][0]->[0][6](score)->[0][7],[7][0]: capture area 
        else if ((this->getPlayer(P).getPieces()[idx].getRow() == 0) && (this->getPlayer(P).getPieces()[idx].getCol() <= 7)) { 
            sum = this->getPlayer(P).getPieces()[idx].getCol() + i;
            temp = 7 - (sum - 7);
            //score N
            if (P.getIsN()) {
                if ((sum == 6 && this->getBoard().getHCell(0,6) == ' ')) {
                    this->getPlayer(P).getPiecesN()[idx].setCell(0,6);
                    P.scorePiece(idx);
                    std::cout << "PlayerN has scored piece: " << '\'' << piece << '\'' << std::endl;
                } else if (sum < 6) {
                    if (this->getBoard().getHCell(0,sum) == ' ') {
                        this->getPlayer(P).getPieces()[idx].setCell(0,sum);
                    }
                    else {
                        std::cout << "Illegal move!" << std::endl;
                    }
                }
            }
            else if (sum >= 7) {
                this->getPlayer(P).getPieces()[idx].flipAxis();
                if (this->getBoard().getVCell(temp,0) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(temp,0);
                } 
                // checks for an oppenent piece to capture at H[0][7]
                // if ((nextCell is occupied)and(newCol is 7) and (captureCheck is True))
                else if (((this->getBoard().getHCell(0,7) != ' ') && (sum == 7)) && (this->captureCheck(p, idx2, 0, 7))) {
                    this->captured(P,idx2, 7, 0);
                    this->getPlayer(P).getPieces()[idx].setCell(7, 0);
                }
                else {
                    this->getPlayer(P).getPieces()[idx].flipAxis();
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else {
                if (this->getBoard().getHCell(0, sum) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(0, sum);
                } else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        }
        // HC [0][8]->[0][15]
        else if ((this->getPlayer(P).getPieces()[idx].getRow() == 0) && (this->getPlayer(P).getPieces()[idx].getCol() >= 8 && this->getPlayer(P).getPieces()[idx].getCol()<=15)) { 
            sum = this->getPlayer(P).getPieces()[idx].getCol() + i;
            temp = 15 - (sum - 15) + 1;
            if (sum > 15) {
                if (this->getBoard().getHCell(1, temp) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(1, temp);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else {
                if (this->getBoard().getHCell(0, sum) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(0, sum);
                } else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
        }
        // HC [1][15]->[1][9](score)->[1][8], V[8][1]
        else if ((this->getPlayer(P).getPieces()[idx].getRow() == 1) && ((this->getPlayer(P).getPieces()[idx].getCol() >= 8))) { 
            sum = this->getPlayer(P).getPieces()[idx].getCol() - i;
            temp = abs(sum-8)+8;
            //L score
            if (P.getIsL()) {
                if ((sum == 9 && this->getBoard().getHCell(1,9) == ' ')) {
                    this->getPlayer(P).getPiecesL()[idx].setCell(1,9);
                    P.scorePiece(idx);
                    std::cout << "PlayerL has scored piece: " << '\'' << piece << '\'' << std::endl;
                } 
                else if (sum > 9) {
                    if (this->getBoard().getHCell(1,sum) == ' ') {
                        this->getPlayer(P).getPieces()[idx].setCell(1,sum);
                    }
                    else {
                        std::cout << "Illegal move!" << std::endl;
                    }
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else if (sum <= 8) {
                if (this->getBoard().getVCell(temp,1) == ' ') {
                    this->getPlayer(P).getPieces()[idx].flipAxis();
                    this->getPlayer(P).getPieces()[idx].setCell(temp,1);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else if (sum > 8) {
                if (this->getBoard().getHCell(1,sum) == ' ') {
                    this->getPlayer(P).getPieces()[idx].setCell(1,sum);
                }
                else {
                    std::cout << "Illegal move!" << std::endl;
                }
            }
            else 
                    std::cout << "Illegal move!" << std::endl;
            } else {
                std::cout << "Illegal move!" << std::endl;
            }
    }
    

    // Makes move on board if piece is in-play and not scored
    if ((this->getPlayer(P).getPieces()[idx].getIsInPlay()) && (!this->getPlayer(P).getPieces()[idx].getIsScored())) {
        if (this->getPlayer(P).getPieces()[idx].getRow() == 7 && this->getPlayer(P).getPieces()[idx].getCol() == 0) {
            this->getBoard().setHCell(0, 7, piece);
        }
        else if (this->getPlayer(P).getPieces()[idx].getRow() == 8 && this->getPlayer(P).getPieces()[idx].getCol() == 1) {
            this->getBoard().setHCell(1, 8, piece);
        }
        else if (this->getPlayer(P).getPieces()[idx].getIsVertical()) {
            this->getBoard().setVCell(this->getPlayer(P).getPieces()[idx].getRow(), this->getPlayer(P).getPieces()[idx].getCol(), piece);
            // determines if they landed on an end square and if so, then they go again
            if ((this->getPlayer(P).getPieces()[idx].getRow() == 15 && this->getPlayer(P).getPieces()[idx].getCol() == 1) ||
                (this->getPlayer(P).getPieces()[idx].getRow() == 15 && this->getPlayer(P).getPieces()[idx].getCol() == 0) ||
                (this->getPlayer(P).getPieces()[idx].getRow() == 0 && this->getPlayer(P).getPieces()[idx].getCol() == 1) ||
                (this->getPlayer(P).getPieces()[idx].getRow() == 0 && this->getPlayer(P).getPieces()[idx].getCol() == 0)) {
                    if (P.getIsL())
                        std::cout << "PlayerL landed on an end square and gets to go again!!" << std::endl << std::endl;
                    else if (P.getIsN()) {
                        std::cout << "PlayerN landed on an end square and gets to go again!!" << std::endl << std::endl;
                    }   
                    this->getBoard().display();
                    goAgain(P);
            }
        }
        else if (this->getPlayer(P).getPieces()[idx].getIsHorizontal()) {
            std::cout << "Hey 11" << std::endl;
            this->getBoard().setHCell(this->getPlayer(P).getPieces()[idx].getRow(), this->getPlayer(P).getPieces()[idx].getCol(), piece);
            if ((this->getPlayer(P).getPieces()[idx].getRow() == 1  && this->getPlayer(P).getPieces()[idx].getCol() == 0)||
                (this->getPlayer(P).getPieces()[idx].getRow() == 0  && this->getPlayer(P).getPieces()[idx].getCol() == 0)||
                (this->getPlayer(P).getPieces()[idx].getRow() == 0  && this->getPlayer(P).getPieces()[idx].getCol() == 15)||
                (this->getPlayer(P).getPieces()[idx].getRow() == 1  && this->getPlayer(P).getPieces()[idx].getCol() == 15)) {
                    if (P.getIsL()) {
                        std::cout << "PlayerL landed on an end square and gets to go again!!" << std::endl << std::endl;
                    }
                    else if (P.getIsN()) {
                        std::cout << "PlayerN landed on an end square and gets to go again!!" << std::endl << std::endl;
                    }
                    this->getBoard().display();
                    goAgain(P); 
            }
        }
    }
}
void Referee::playGame() {
    while ((this->getPlayerL().getScore() != 6) || (this->getPlayerN().getScore() != 6)) {
        this->getBoard().display();
        std::cout << std::endl
             << "Player L score:" << this->getPlayerL().getScore() << std::endl
             << "Player N score:" << this->getPlayerN().getScore() << std::endl
             << std::endl;
        this->turnL(refPlayerL);
        if (this->getPlayerL().getScore() == 6)
            break; 
        // clear();
        this->getBoard().display();
        std::cout << std::endl
             << "Player L score:" << this->getPlayerL().getScore() << std::endl
             << "Player N score:" << this->getPlayerN().getScore() << std::endl
             << std::endl;
        this->turnN(refPlayerN);
    }
    if (this->getPlayerL().getScore() == 1) 
        std::cout << "PlayerL is the winner!" << std::endl;
    else
        std::cout << "PlayerN is the winner!" << std::endl;
}
