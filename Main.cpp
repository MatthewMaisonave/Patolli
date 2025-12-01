#include <iostream>
#include <random>
#include <iomanip>
#include <string>
#include "Referee.h"
#include "Players.h"
#include "patolliBoard.h"
//Executable: ./runPatolli 

int main() {
    PatolliBoard gameBoard;
    PlayerL playerL;
    PlayerN playerN;
    Referee judge(gameBoard, playerL, playerN);
    judge.playGame();

    return 0;
}
