#ifndef PLAYERS_H
#define PLAYERS_H


//A Pieces struct keeps track of each individual piece on the board, this is needed since each
//piece is inherently different and is able to hold multiple unique values.
//Structure to represent game pieces
struct Pieces {
    // Attributes/Variable members
    int row;                // Row position of the piece
    int col;                // Column position of the piece
    int idx;                // Index of the piece
    char symbol;            // Symbol representing the piece
    bool isScored;          // Flag indicating if the piece is scored
    bool isInPlay;          // Flag indicating if the piece is in play
    bool isVertical;        // Flag indicating if the piece is vertical
    bool isHorizontal;      // Flag indicating if the piece is horizontal

    // Constructor
    Pieces(int r = 0, int c = 0, int i = 0, char s = ' ', bool sc = false, bool p = false, bool iV = false, bool iH = false) :
        row(r), col(c), idx(i), symbol(s), isScored(sc), isInPlay(p), isVertical(iV), isHorizontal(iH) {};

    // Getters
    int getRow() { return row; }                     // Returns the row position of the piece
    int getCol() { return col; }                     // Returns the column position of the piece
    int getIdx() { return idx; }                     // Returns the index of the piece
    char getSymbol() { return symbol; }              // Returns the symbol representing the piece
    bool getIsScored() { return isScored; }          // Returns true if the piece is scored, false otherwise
    bool getIsInPlay() { return isInPlay; }          // Returns true if the piece is in play, false otherwise
    bool getIsVertical() { return isVertical; }      // Returns true if the piece is vertical, false otherwise
    bool getIsHorizontal() { return isHorizontal; }  // Returns true if the piece is horizontal, false otherwise

    // Setters
    void setRow(int r) { row = r; }                  // Sets the row position of the piece
    void setCol(int c) { col = c; }                  // Sets the column position of the piece
    void setCell(int r, int c) { row = r, col = c; } // Sets the row and column position of the piece
    void setIdx(int i) { idx = i; }                  // Sets the index of the piece
    void setSymbol(char s) { symbol = s; }           // Sets the symbol representing the piece
    void setIsScored(bool sc) { isScored = sc; }     // Sets the scored flag of the piece
    void setIsInPlay(bool p) { isInPlay = p; }       // Sets the in play flag of the piece
    void setIsVertical(bool iV) { isVertical = iV; } // Sets the vertical flag of the piece
    void setIsHorizontal(bool iH) { isHorizontal = iH; } // Sets the horizontal flag of the piece

    // Other
    void flipAxis(); // Flips the axis of the piece
};

class Players {
    protected:
        int score;
        const bool isPlayerL;
        const bool isPlayerN;
    public:
        Players(bool isL, bool isN);
        //getters
        Pieces* getPiecesN() {return pN;}
        Pieces* getPiecesL() {return pL;}
        Pieces*& getPieces() {return (this->getIsL()) ? pL : pN;};
        int getScore() {return score;}
        bool getIsL() {return isPlayerL;}
        bool getIsN() {return isPlayerN;}
        //setters and modifiers
        void incScore() {score++;}
        void resetPiece(int);
        void scorePiece(int);
        //Other funcs
        int roll();
    private:
        Pieces *pL;
        Pieces *pN;
};

class PlayerL : public Players {
public:
    PlayerL() : Players(true, false) {}
    Pieces* getPiecesL() { return getPieces(); } // Access the protected member via base class method
};

class PlayerN : public Players {
public:
    PlayerN() : Players(false, true) {}
    Pieces* getPiecesN() { return getPieces(); } // Access the protected member via base class method
};
#endif

