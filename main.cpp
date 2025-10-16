#include <string>
#include <iostream>
#include <windows.h>


using namespace std;

const char EMPTY = '-';
const char BLACK = 'B';
const char WHITE = 'W';


struct GameState {
    char **board;
    int size;
    string player1;
    string player2;
    int blackCount;
    int whiteCount;
    bool isPlayer1Turn;
    int turnTimeLimit;
};


// COLOR FUNCTION;
void setColor(int textColor, int bgColor = 0) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, (bgColor << 4) | textColor);
}




// HELP FUNCTION
void help(char helpCommand) {
    while (true) {
        if(helpCommand == 'y' || helpCommand == 'Y' ) {
            setColor(2 , 8);
            cout << "ruls ;" ;
            setColor(9 , 8);
            cout << "\n---------------------------------------------------------------------------------------------" << endl;
            cout << "|   Othello is a two-player board game where players take turns placing discs on an grids.  |" << endl;
            cout << "| Each disc is either black or white.                                                       |" << endl;
            cout << "| The objective is to capture                                                               |" << endl;
            cout << "| the opponent's discs by trapping them between two of your own discs.                      |" << endl;
            cout << "| The game ends when the board is full or no more valid moves are possible.                 |" << endl;
            cout << "| The player with the most discs of their color on the board wins.                          |" << endl;
            cout << "---------------------------------------------------------------------------------------------\n";
            cout << endl;
            break;
        } else if(helpCommand == 'N' || helpCommand == 'n' ) {
            setColor(0 , 12);
            cout << "seems you are a professional! "
                    "have a nice game!";
            cout << endl;
            break;
        } else {
            setColor(15 , 12);
            cout << "|| please enter a valid command. only 'Y' or 'N' :  ||";
            cin >> helpCommand;
        }
    }
    setColor(7);
}




 //WELCOEM FUNCTION
void welcomeMessage() {
    setColor(0,6);
    cout << "\n=========================================================" << endl;
    cout << "|               Welcome to Othello Game                 |" << endl;
    cout << "|                  Created by Ali Zandian               |" << endl;
    cout << "=========================================================\n" << endl;
    setColor(7);

    setColor(1 , 15);
    cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"   << endl;
    cout << "       Hello there! Is the first time playing?     " << endl;
    cout << "   TO see the rulse Enter 'Y' otherwise Enter 'N': " << endl;
    cout << "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^"  << endl;
    setColor(7);
    char helpCommand;
    cin >> helpCommand;
    help(helpCommand);
    cout << endl << endl;
}







//DIFINE GAME FUNCTIONS:
void setBoardgame(GameState &gameState, int size);
void displayBoard(const GameState &gameState);
bool isValidMove(const GameState &gameState, int row, int col, char color);
void applyMove(GameState &gameState, int row, int col, char color);
bool hasValidMove(const GameState &gameState, char color);
void cleanUpBoard(GameState &gameState);
void updateScore(GameState &gameState);






// INITIALIZATION THE BOARD GAME:
void setBoardgame(GameState &gameState, int size) {

    gameState.size = size;
    gameState.board = new char * [size] ;
    for (int i = 0; i < size; i++) {
        gameState.board[i] = new char[size];
        for (int j = 0; j < size; j++) {
            gameState.board[i][j] = EMPTY;
        }
    }

    int mid = size / 2;
    gameState.board[mid - 1][mid - 1] = WHITE;
    gameState.board[mid][mid] = WHITE;
    gameState.board[mid - 1][mid] = BLACK;
    gameState.board[mid][mid - 1] = BLACK;

    gameState.blackCount = 2;
    gameState.whiteCount = 2;
    gameState.isPlayer1Turn = true;
}




void displayBoard(const GameState &gameState) {
    setColor(15, 2);
    cout << "\n   ";

    // NUM HEAD OF THE TABLE
    for (int i = 0; i < gameState.size; i++) {
        cout << "  " << i + 1 << " ";
    }
    cout << "\n  +";

    // JODA KONNANDE BALA
    for (int i = 0; i < gameState.size; i++) {
        cout << "---+";
    }
    cout << endl;

    // ROWS AND CELLS
    for (int i = 0; i < gameState.size; i++) {
        setColor(15, 2);
        cout << " " << i + 1 << " ";


        //TABLE COLOR
        for (int j = 0; j < gameState.size; j++) {
            if (gameState.board[i][j] == BLACK) {
                setColor(7, 0); // BG BLACK TEXT WHITE
            } else if (gameState.board[i][j] == WHITE) {
                setColor(0, 15); // BG WHITE TEXT BLACK
            } else {
                setColor(15, 2); // GREEN CELL
            }

            // SHOWING CELLS VOLUM
            cout << " " << gameState.board[i][j] << " ";
            setColor(15, 2);
            cout << "|";
        }
        cout << "\n  +";

        // PARTISION OF ROWS
        for (int j = 0; j < gameState.size; j++) {
            cout << "---+";
        }
        cout << endl;
    }

    // NUM UNDER THE TABLE
    setColor(15, 2);
    cout << "   ";
    for (int i = 0; i < gameState.size; i++) {
        cout << "  " << i + 1 << " ";
    }
    cout << "\n\n";


    // SHOW SCORES:
    setColor(0, 3);
    cout << "|  Score  |";
    setColor(15);
    cout << "  -  ";
    setColor(0, 8);
    cout << "  " << gameState.player1 << " (B): " << gameState.blackCount;
    setColor(7, 0);
    cout << " | ";
    setColor(0, 15);
    cout << gameState.player2 << " (W): " << gameState.whiteCount << endl;
    setColor(7, 0);
}






bool isValidMove(const GameState &gameState, int row, int col, char color) {
    row--;
    col--;


    if (row < 0 || row >= gameState.size || col < 0 || col >= gameState.size) {
        return false;
    }
    if (gameState.board[row][col] != EMPTY) return false; // خالی نبود قهر کن


    const int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};
    bool valid = false;

    for (int i = 0; i < 8; i++) {
        int r = row + directions[i][0], c = col + directions[i][1];
        bool foundOpponent = false;

        // MOVE IN A DIRECTION UNTIL FIND A OP COLOR
        while (r >= 0 && r < gameState.size && c >= 0 && c < gameState.size && gameState.board[r][c] != EMPTY) {
            if (gameState.board[r][c] != color) {
                foundOpponent = true;
            } else if (foundOpponent) {
                valid = true; // IS VALID IF FIND A OP COLOR
                break;
            } else {
                break;
            }
            r += directions[i][0];
            c += directions[i][1];
        }
    }

    return valid;
}




void updateScore(GameState &gameState) {
    gameState.blackCount = 0;
    gameState.whiteCount = 0;

    for (int i = 0; i < gameState.size; i++) {
        for (int j = 0; j < gameState.size; j++) {
            if (gameState.board[i][j] == BLACK) {
                gameState.blackCount++;
            } else if (gameState.board[i][j] == WHITE) {
                gameState.whiteCount++;
            }
        }
    }
}




void applyMove(GameState &gameState, int row, int col, char color) {
    row--;
    col--;

    // CHECKING THE AMBIT
    if (row < 0 || row >= gameState.size || col < 0 || col >= gameState.size) {
        cout << "Error: Move out of bounds!" << endl;
        return;
    }

    gameState.board[row][col] = color;

    const int directions[8][2] = {{-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1}};

    // FILIPING THE NUT IN THAT DIRECTION
    for (int i = 0; i < 8; i++) {
        int r = row + directions[i][0], c = col + directions[i][1];
        int flipCount = 0;

        // MOVING IN A DIRECTION UNTIL FIND A OP NUT
        while (r >= 0 && r < gameState.size && c >= 0 && c < gameState.size && gameState.board[r][c] != EMPTY) {
            if (gameState.board[r][c] != color) {
                flipCount++;
            } else if (flipCount > 0) {
                // FILIPING THE OPPO NUT
                for (int j = 1; j <= flipCount; j++) {
                    int flipR = row + directions[i][0] * j;
                    int flipC = col + directions[i][1] * j;
                    gameState.board[flipR][flipC] = color;
                }

                // ILK
                if (color == BLACK) {
                    gameState.blackCount += flipCount + 1;
                    gameState.whiteCount -= flipCount;
                } else {
                    gameState.whiteCount += flipCount + 1;
                    gameState.blackCount -= flipCount;
                }

                break;
            } else {
                break;
            }
            r += directions[i][0];
            c += directions[i][1];
        }
    }
    updateScore(gameState);
}




bool hasValidMove(const GameState &gameState, char color) {
    for (int i = 0; i < gameState.size; i++) {
        for (int j = 0; j < gameState.size; j++) {
            if (isValidMove(gameState, i, j, color)) {
                return true;
            }
        }
    }
    return false;
}






void cleanUpBoard(GameState &gameState) {
    for (int i = 0; i < gameState.size; i++) {
        delete[] gameState.board[i];
    }
    delete[] gameState.board;
}




int main() {

    welcomeMessage();


    int boardSize;
    setColor(0 ,1);
    cout << "Choose board size (6 for 6x6, 8 for 8x8, 10 for 10x10): ";
    cin >> boardSize;
    while (boardSize != 6 && boardSize != 8 && boardSize != 10) {
        setColor(0 ,4);
        cout << "Invalid size! Please enter (6 for 6x6, 8 for 8x8, 10 for 10x10): ";
        cin >> boardSize;
    }



// CREAT AND SETTING UP THE GAME
    GameState gameState;
    setBoardgame(gameState, boardSize);



    // GETTING PLAYERS NAME
    cin.ignore();
    setColor(0 ,8);
    cout << "Enter name of Player 1 (Black): ";
    getline(cin, gameState.player1);
    cin.ignore();
    setColor(0 ,15);
    cout << "Enter name of Player 2 (White): ";
    getline(cin, gameState.player2);
    cin.ignore();







     // STARTING THE GAME
    while (true) {

        displayBoard(gameState);

        // CHECKING PLAYERS TURN
        string currentPlayer = gameState.isPlayer1Turn ? gameState.player1 : gameState.player2;
        char currentColor = gameState.isPlayer1Turn ? BLACK : WHITE;
        cout << "It's " << currentPlayer << "'s turn (";
        cout << (currentColor == BLACK ? "Black" : "White") << "): ";

        int row, col;
        // CHECKING IF PLAYER HAS VALID MOVE
        if (!hasValidMove(gameState, currentColor)) {
            cout << "No valid moves available for this player! Skipping turn." << endl;
            gameState.isPlayer1Turn = !gameState.isPlayer1Turn;
            continue;
        }



        cout << "Enter row (1 to " << boardSize  << "): ";
        cin >> row;
        cout << "Enter column (1 to " << boardSize  << "): ";
        cin >> col;

        // CHECKING IF IT IS A VALID MOVE
        if (isValidMove(gameState, row, col, currentColor)) {
            applyMove(gameState, row, col, currentColor);
            gameState.isPlayer1Turn = !gameState.isPlayer1Turn;
        } else {
            setColor( 0 , 4);
            cout << "Invalid move! Try again." << endl;
        }


        if (gameState.blackCount + gameState.whiteCount == boardSize * boardSize) {
            break;
        }

        // FINISH IF THRER IS NO VALID MOVE FOR EACH
        if (!hasValidMove(gameState, BLACK) && !hasValidMove(gameState, WHITE)) {
            break;
        }
    }


    // SHOWING FINAL RESULT
        displayBoard(gameState);
        if (gameState.blackCount > gameState.whiteCount) {
            setColor(0 , 6);
            cout << gameState.player1 << " wins!" << endl;
        } else if (gameState.whiteCount > gameState.blackCount) {
            cout << gameState.player2 << " wins!" << endl;
        } else {
            setColor(15 , 2);
            cout << "It's a tie!" << endl;
        }


    
    cleanUpBoard(gameState);
    return 0;
}