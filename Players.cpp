#include "Players.h"
#include <random>
#include <iostream>


Players::Players(bool isL, bool isN) : isPlayerL(isL), isPlayerN(isN), score(0), pN(nullptr), pL(nullptr) {
    if (isPlayerL) { // playerL
        pL = new Pieces[6];
        char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F'};
        for (int i = 0; i < 6; i++)
            pL[i] = Pieces(0, 0, i, symbols[i], false, false, false, false);
    }
    else if (isPlayerN) { // playerN
        pN = new Pieces[6];
        char symbols[] = {'1', '2', '3', '4', '5', '6'};
        for (int i = 0; i < 6; i++)
            pN[i] = Pieces(0, 0, i, symbols[i], false, false, false, false);
    }
}
void Pieces::flipAxis() {
    if (this->getIsVertical() && !this->getIsHorizontal()) {
        this->setIsVertical(false);
        this->setIsHorizontal(true);
    }
    else if (!this->getIsVertical() && this->getIsHorizontal()) {
        this->setIsVertical(true);
        this->setIsHorizontal(false);
    }
}
void Players::scorePiece(int idx) {
    this->incScore();
    this->getPieces()[idx].setIsVertical(false);
    this->getPieces()[idx].setIsHorizontal(false);
    this->getPieces()[idx].setIsInPlay(false);
    this->getPieces()[idx].setIsScored(true);
}
void Players::resetPiece(int idx) {
    this->getPieces()[idx].setIsVertical(false);
    this->getPieces()[idx].setIsHorizontal(false);
    this->getPieces()[idx].setIsInPlay(false);
    this->getPieces()[idx].setCell(0, 0);
}
int Players::roll() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> die(0, 5);
    return die(gen);
}

