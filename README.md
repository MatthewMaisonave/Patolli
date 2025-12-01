# Patolli Board Game Project

## Overview
This project is a C++ implementation of **Patolli**, an ancient Meso-American board game played on a cross-shaped board. The game is a race-style simulation where two players compete to traverse the entire board with all six of their pieces before their opponent.

This implementation features a text-based interface, a robust system of Abstract Data Types (ADTs), and specific mechanics for movement, capturing, and turn management as defined by the course requirements.

## Game Rules
* **Goal:** The first player to successfully move all 6 of their pieces from the start to the end square wins.
* **Pieces:**
    * **Player L (Letter):** Pieces A, B, C, D, E, F
    * **Player N (Number):** Pieces 1, 2, 3, 4, 5, 6
* **Movement:**
    * Movement is determined by a die roll (0-5).
    * Pieces move clockwise around the board.
    * **Roll of 0:** The player loses their turn.
    * **Capturing:** Capturing is **only** allowed on the four center squares. If a player lands on an opponent's piece in the center, the opponent's piece is removed from the board and returned to their start pool.
    * **Special Squares:** Landing on the red end squares grants the player an **immediate extra turn**.
* **Scoring:** A piece must land *exactly* on the final square to be removed from the board and increment the player's score. Overshooting results in the turn not counting.

## Technical Architecture (ADTs)
The project adheres to Object-Oriented Design principles using three cohesive Abstract Data Types:

### 1. `Player` Class
* Manages the state of the player's pieces (on-board position, finished pieces, or waiting to start).
* Tracks the player's current score.
* Handles piece selection logic (e.g., selecting Piece 'A' or Piece '1').

### 2. `Board` Class
* Maintains the internal representation of the 2D cross-shaped grid.
* Handles the logic for valid moves, collision detection, and mapping the 2D grid coordinates to the logical game path.
* Renders the current state of the board to the console (as seen in the screenshots).

### 3. `Referee` Class
* Acts as the interface between the `Player` and the `Board`.
* **Responsibility:** Enforces all game rules (valid movement, capturing, turn order, winning conditions).
* Prevents cheating (illegal moves, modifying scores directly).
* Manages the main game loop and turn switching.

## How to Build and Run
This project uses standard C++ (C++11 or higher recommended).

### Compilation
You can compile the project using the make command, then run the executable with:

./runPatolli

