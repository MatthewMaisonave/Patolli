#ifndef REFEREE_H
#define REFEREE_H
#include "patolliBoard.h"
#include "Players.h"

class Referee {
    //Serves as interface or middle man for the board and player. The Referee will act as an error checker
    //and determine the legality of moves and such.
    private:
        //holds a reference to the game's board and players
        PatolliBoard& refToBoard; 
        PlayerL& refPlayerL;
        PlayerN& refPlayerN;
    public:
        //Constructor
        Referee(PatolliBoard &pB,PlayerL &pL,PlayerN &pN) : 
                refToBoard(pB),refPlayerL(pL),refPlayerN(pN){}
        ~Referee();
        //getter
        PatolliBoard getBoard() {return refToBoard;}
        PlayerL getPlayerL() {return refPlayerL;}
        PlayerN getPlayerN() {return refPlayerN;}
        Players getPlayer(Players &P) {
            if (P.getIsL()) {
                return refPlayerL;
            } else {
                return refPlayerN;
            }
        }
        //Other Functions
        bool captureCheck(char&, int&, int, int); 
        void captured(Players&, int idx, int, int);
        void turnL(PlayerL&);
        void turnN(PlayerN&);
        void move(Players&, int, char, int);
        void goAgain(Players &P) {(P.getIsL()) ? this->turnL(static_cast<PlayerL &>(P)) : this->turnN(static_cast<PlayerN &>(P));}
        void playGame();
};
#endif
