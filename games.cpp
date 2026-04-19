#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <limits> 

using namespace std;

// Helper function to handle bad inputs 
int getSafeInput() {
    int choice;
    while (!(cin >> choice)) {
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "Invalid input. Please enter a valid number: ";
    }
    
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
    return choice;
}


class GAMES {
public:
    string player1, player2;
    virtual int display() = 0;
    virtual int Instructions() = 0;
    virtual ~GAMES() {} 
};

// ==========================================
// MODULE 1: SNAKE AND LADDERS
// ==========================================
class SNAKEANDLADDERS : public GAMES {
    int startp1 = 0, startp2 = 0;
    int p1 = 0, p2 = 0;
    char p_1, p_2;
    int dice = 0;
    int *lt, *lb, *sh, *st;//ladders and snakes 

public:
    int display() override {
        int c = 111;
        for (int j = 0; j <= 9; j++) { cout << "--+-------+--"; }
        cout << endl;
        for (int i = 0; i <= 9; i++) {
            if (i % 2 == 0) {
                c -= 11;
                for (int j = 0; j <= 9; j++) {
                    if (p1 == c && p2 == c) { cout << "  |   " << p_1 << p_2 << "  |  "; c--; }
                    else if (p1 == c) { cout << "  |   " << p_1 << "   |  "; c--; }
                    else if (p2 == c) { cout << "  |   " << p_2 << "   |  "; c--; }
                    else if (c == 100) { cout << "  |  " << c-- << "  |  "; }
                    else if (c < 10) { cout << "  |   " << c-- << "   |  "; }
                    else { cout << "  |   " << c-- << "  |  "; }
                }
            } else {
                c -= 9;
                for (int j = 0; j <= 9; j++) {
                    if (p1 == c && p2 == c) { cout << "  |   " << p_1 << p_2 << "  |  "; c++; }
                    else if (p1 == c) { cout << "  |   " << p_1 << "   |  "; c++; }
                    else if (p2 == c) { cout << "  |   " << p_2 << "   |  "; c++; }
                    else if (c < 10) { cout << "  |   " << c++ << "   |  "; }
                    else { cout << "  |   " << c++ << "  |  "; }
                }
            }
            cout << endl;
            for (int j = 0; j <= 9; j++) { cout << "--+-------+--"; }
            cout << endl;
        }
        return 0;
    }

    int rollDice(int &startFlag) {
        dice = rand() % 6 + 1;
        cout << "Dice rolled: " << dice << endl;
        if (dice == 6) startFlag = 1; // Need a 6 to start moving
        return dice;
    }

    int forced(int p, string player) {
        for (int i = 0; i <= 7; i++) {
            if (p == lb[i]) {
                display();
                cout << player << " got a ladder at " << lb[i] << " and climbed to " << lt[i] << "!\n";
                p = lt[i];
            }
            if (p == sh[i]) {
                display();
                cout << player << " got bitten by a snake at " << sh[i] << " and slid to " << st[i] << ".\n";
                p = st[i];
            }
        }
        return p;
    }

    int Instructions() override {
        cout << "\n* Instructions \n";
        cout << "1. Move token from 1 to 100. Must roll a 6 to start.\n";
        cout << "2. Ladders take you up, Snakes take you down.\n";
        cout << "3. Roll a 6 to get an extra turn.\n";
        cout << "Enter 'E' during your turn to exit.\n\n";
        return 0;
    }

    SNAKEANDLADDERS() {
        // Board setup
        int lt1[] = {38, 14, 31, 42, 84, 67, 91, 99};
        int lb1[] = {2, 4, 9, 21, 28, 51, 72, 80};
        int sh1[] = {17, 54, 62, 64, 87, 93, 95, 98};
        int st1[] = {7, 34, 19, 60, 36, 73, 75, 79};
        lt = lt1; lb = lb1; sh = sh1; st = st1;
        
        Instructions();
        display();

        cout << "Enter Player 1 Name: ";
        getline(cin, player1);
        cout << "Enter Player 2 Name: ";
        getline(cin, player2);
        
        p_1 = player1[0];
        p_2 = player2[0];
        
        p1 = 1; p2 = 1;
        string input;
        

        while (p1 != 100 && p2 != 100) {
            
            // Player 1 Turn Loop (allows rerolls on 6)
            do {
                cout << "\n" << player1 << "'s Turn ---> Press Enter to roll (or 'E' to exit): ";
                getline(cin, input);
                if (input == "E" || input == "e") { cout << "Game Terminated.\n"; return; }
                
                rollDice(startp1);
                if (startp1) {
                    p1 += dice;
                    if (p1 > 100) p1 -= dice; // bounce back if over 100
                    p1 = forced(p1, player1);
                }
                display();
            } while (dice == 6 && p1 != 100);

            if (p1 == 100) break;

            // Player 2 Turn Loop
            do {
                cout << "\n" << player2 << "'s Turn ---> Press Enter to roll (or 'E' to exit): ";
                getline(cin, input);
                if (input == "E" || input == "e") { cout << "Game Terminated.\n"; return; }
                
                rollDice(startp2);
                if (startp2) {
                    p2 += dice;
                    if (p2 > 100) p2 -= dice;
                    p2 = forced(p2, player2);
                }
                display();
            } while (dice == 6 && p2 != 100);
        }

        if (p1 == 100) cout << "\n*** " << player1 << " WINS! ***\n";
        if (p2 == 100) cout << "\n*** " << player2 << " WINS! ***\n";
    }
};

// ==========================================
// MODULE 2: HAND CRICKET
// ==========================================
class HANDCRICKET : public GAMES {
    int player1Score = 0, player2Score = 0, target = 10000;

public:
    int display() override { return 0; } // Required by base class

    int batting(string battingplayer, string bowlingplayer, int oversToplay) {
        int runs = 0, bowlerScore, battingScore;
        string input;
        
        int totalBalls = (oversToplay == 0) ? 9999 : oversToplay * 6; // If 0, play until out
        
        for (int ball = 1; ball <= totalBalls; ball++) {
            cout << "\nBall " << ball << " - " << bowlingplayer << " press Enter to bowl: ";
            getline(cin, input);
            bowlerScore = rand() % 7; // computer bowls 0-6
            
            cout << battingplayer << ", enter runs to hit (0-6): ";
            battingScore = getSafeInput();
            
            while (battingScore > 6 || battingScore < 0) {
                cout << "Invalid. Enter 0-6: ";
                battingScore = getSafeInput();
            }

            if (battingScore == bowlerScore) {
                cout << "\n!!! OUT !!! Bowler guessed " << bowlerScore << " too!\n";
                if (runs == 0 && ball == 1) cout << "Golden Duck!\n";
                break;
            } else {
                if (battingScore == 6) cout << "SIX!\n";
                if (battingScore == 4) cout << "FOUR!\n";
                runs += battingScore;
                cout << battingplayer << " Current Score: " << runs << "\n";
                
                if (runs > target) {
                    cout << battingplayer << " CHASED THE TARGET!\n";
                    break;
                }
            }
        }
        return runs;
    }

    int Instructions() override {
        cout << "\n--- Hand Cricket ---\n";
        cout << "1. Batsman picks a number (0-6).\n";
        cout << "2. Bowler (System) picks a number (0-6).\n";
        cout << "3. If numbers match, Batsman is OUT. Else, runs are added.\n\n";
        return 0;
    }

    HANDCRICKET() {
        Instructions();
        cout << "Enter Player 1 Name: ";
        getline(cin, player1);
        cout << "Enter Player 2 Name: ";
        getline(cin, player2);
        
        int choice;
        cout << "1. Fixed Overs\n2. Play Until Out\nChoose: ";
        choice = getSafeInput();
        
        int overs = 0;
        if (choice == 1) {
            cout << "Enter number of overs: ";
            overs = getSafeInput();
        }

        cout << "\n--- " << player1 << " is Batting First ---\n";
        player1Score = batting(player1, player2, overs);
        target = player1Score;
        cout << "\nTARGET SET: " << target + 1 << "\n";

        cout << "\n--- " << player2 << " is Batting Now ---\n";
        player2Score = batting(player2, player1, overs);

        cout << "\n--- FINAL RESULTS ---\n";
        if (player1Score == player2Score) cout << "Match is a DRAW!\n";
        else if (player1Score > player2Score) cout << player1 << " WINS!\n";
        else cout << player2 << " WINS!\n";
    }
};

// ==========================================
// MODULE 3: SUDOKU SOLVER  
// ==========================================
class SUDOKU : public GAMES {
    int grid[9][9];
public:
    int Instructions() override {
        cout << "\n--- Sudoku Solver ---\n";
        cout << "Enter the block position (1-81) to fill a number.\n";
        cout << "Enter position 0 to let the Backtracking Algorithm solve it.\n\n";
        return 0;
    }

    void setGrid() {
        for (int i = 0; i < 9; i++)
            for (int j = 0; j < 9; j++)
                grid[i][j] = 0;
    }

    // Classic DSA Backtracking Algorithm
    int solveSudoku(int row, int col) {
        if (row == 8 && col == 9) return 1; // Solved
        if (col == 9) { row++; col = 0; } // Next row
        if (grid[row][col] != 0) return solveSudoku(row, col + 1); // Skip filled
        
        for (int num = 1; num <= 9; num++) {
            if (isCorrect(row, col, num)) {
                grid[row][col] = num;
                if (solveSudoku(row, col + 1)) return 1; 
            }
            grid[row][col] = 0; // Backtrack!
        }
        return 0;
    }

    int display() override {
        cout << "\n-------------------------\n";
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (grid[i][j] == 0) cout << " . ";
                else cout << " " << grid[i][j] << " ";
                if (j == 2 || j == 5) cout << "|";
            }
            cout << "\n";
            if (i == 2 || i == 5) cout << "-------------------------\n";
        }
        cout << "-------------------------\n";
        return 0;
    }

    int isCorrect(int row, int col, int num) {
        // Check row and column
        for (int x = 0; x < 9; x++) {
            if (grid[row][x] == num || grid[x][col] == num) return 0;
        }
        // Check 3x3 box
        int startRow = row - row % 3, startCol = col - col % 3;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (grid[i + startRow][j + startCol] == num) return 0;
            }
        }
        return 1;
    }

    SUDOKU() {
        setGrid();
        Instructions();
        display();

        int pos, num;
        while (true) {
            cout << "Enter grid position (1-81) or 0 to Solve: ";
            pos = getSafeInput();
            if (pos == 0) break;
            if (pos < 1 || pos > 81) { cout << "Invalid pos.\n"; continue; }

            cout << "Enter number (1-9): ";
            num = getSafeInput();
            
            int r = (pos - 1) / 9;
            int c = (pos - 1) % 9;

            if (!isCorrect(r, c, num)) {
                cout << "Invalid move according to Sudoku rules!\n";
            } else {
                grid[r][c] = num;
            }
            display();
        }

        cout << "\nRunning Backtracking Solver...\n";
        if (solveSudoku(0, 0)) {
            cout << "Solution Found!\n";
            display();
        } else {
            cout << "No Solution Exists for this setup.\n";
        }
    }
};

// ==========================================
// MAIN MENU (The Application Loop)
// ==========================================
int main() {
    srand(time(NULL)); 
    int choice;
    string exitChoice;

    cout << "=======================================\n";
    cout << "       WELCOME TO THE C++ ARCADE       \n";
    cout << "=======================================\n";

    while (true) {
        cout << "\n1. Snake and Ladders\n";
        cout << "2. Hand Cricket\n";
        cout << "3. Sudoku Solver\n";
        cout << "4. Exit Arcade\n";
        cout << "\nChoose a module to load: ";
        
        choice = getSafeInput();
        
        if (choice == 4) break;

        GAMES* obj = nullptr; 

        if (choice == 1) obj = new SNAKEANDLADDERS();
        else if (choice == 2) obj = new HANDCRICKET();
        else if (choice == 3) obj = new SUDOKU();
        else cout << "Invalid choice.\n";

        
        if (obj != nullptr) {
            delete obj; 
        }
    }

    cout << "\nSystem Shutdown. Thanks for playing!\n";
    return 0;
}