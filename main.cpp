#include <iostream>
#include <string>

using namespace std;

char board[7][7];

int turns;
int map;

int playerRow;
int playerCol;

bool gameOver = false;
bool winGame = false;

void make_board() {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            board[i][j] = ' ';
        }
    }

    if (map == 1) {

        for (int i = 0; i < 7; i++) {
            board[0][i] = '#';
            board[6][i] = '#';
            board[i][6] = '#';
        }

        for (int i = 0; i < 5; i++) {
            board[i][0] = '#';
        }

        board[2][2] = '#';
        board[2][4] = '#';
        board[4][3] = '#';
        board[4][5] = '#';

        board[5][0] = '@';
        playerRow = 5;
        playerCol = 0;

        board[2][5] = '$';

        board[1][3] = 'v';
        board[5][2] = '^';
    }

    if (map == 2) {

        for (int i = 0; i < 7; i++) {
            board[0][i] = '#';
            board[6][i] = '#';
            board[i][0] = '#';
            board[i][6] = '#';
        }

        board[2][2] = '#';
        board[3][2] = '#';
        board[4][4] = '#';

        board[1][1] = '@';
        playerRow = 1;
        playerCol = 1;

        board[5][5] = '$';

        board[2][5] = 'v';
        board[4][2] = '>';
    }

    if (map == 3) {

        for (int i = 0; i < 7; i++) {
            board[0][i] = '#';
            board[6][i] = '#';
            board[i][0] = '#';
            board[i][6] = '#';
        }

        board[2][2] = '#';
        board[2][3] = '#';

        board[4][2] = '#';
        board[4][4] = '#';

        board[1][1] = '@';
        playerRow = 1;
        playerCol = 1;

        board[5][5] = '$';

        board[2][4] = 'v';
        board[5][1] = '>';
    }
}

void print_board() {

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            cout << board[i][j];
        }
        cout << endl;
    }
}

bool isGuard(char c) {
    return (c == '^' || c == 'v' || c == '<' || c == '>');
}



bool move_player() {

    bool valid_input;
    char move;

    int newRow = playerRow;
    int newCol = playerCol;

    do {
        cin >> move;

        if (cin.fail()) {
            valid_input = false;
            cout << endl << "Please use wasd to move! ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (move == 'w') {
            valid_input = true;
            newRow--;
        }
        else if (move == 's') {
            valid_input = true;
            newRow++;
        }
        else if (move == 'a') {
            valid_input = true;
            newCol--;
        }
        else if (move == 'd') {
            valid_input = true;
            newCol++;
        }
        else
        {
            valid_input = false;
            cout << endl << "Please use wasd to move! ";
        }

    } while (!valid_input);

    char target = board[newRow][newCol];

    if (target == '#') {
        cout << "You cant move through a wall! Try again." << endl;
        return false;
    }

    if (isGuard(target)) {
        gameOver = true;
    }

    if (target == '$') {
        winGame = true;
    }

    board[playerRow][playerCol] = ' ';
    board[newRow][newCol] = '@';

    playerRow = newRow;
    playerCol = newCol;

    return true;
}

char opposite(char guard) {

    if (guard == '^') {
        return 'v';
    }
    if (guard == 'v') {
        return '^';
    }
    if (guard == '<') {
        return '>';
    }
    return '<';
}

void move_guards() {

    char temp[7][7];

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            temp[i][j] = board[i][j];
        }
    }

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {

            if (!isGuard(board[r][c])) { 
                continue;
            }

            char guard = board[r][c];
            int dr = 0, dc = 0;

            if (guard == '^') { 
                dr = -1; 
            }
            if (guard == 'v') { 
                dr = 1; 
            }
            if (guard == '<') {
                dc = -1; 
            }
            if (guard == '>') {
                dc = 1; 
            }

            int nr = r + dr;
            int nc = c + dc;

            bool Out_of_Bounds = (nr < 0 || nr >= 7 || nc < 0 || nc >= 7);
            if (Out_of_Bounds || board[nr][nc] != ' ') {
                guard = opposite(guard);
                dr = 0; dc = 0;

                if (guard == '^') { dr = -1; }
                if (guard == 'v') { dr = 1; }
                if (guard == '<') { dc = -1; }
                if (guard == '>') { dc = 1; }

                nr = r + dr;
                nc = c + dc;

                bool Other_Out_Of_Bounds = (nr < 0 || nr >= 7 || nc < 0 || nc >= 7);
                if (Other_Out_Of_Bounds || board[nr][nc] != ' ') {
                    nr = r;
                    nc = c;
                }
            }

            if (temp[r][c] == board[r][c]) {
                temp[r][c] = ' ';
            }

            if (nr == playerRow && nc == playerCol) {
                gameOver = true;
            }

            temp[nr][nc] = guard;
        }
    }

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            board[i][j] = temp[i][j];
        }
    }
}


void check_vision() {

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {

            if (!isGuard(board[r][c])) {
                continue;
            }

            char guard = board[r][c];

            int dr = 0;
            int dc = 0;

            if (guard == '^') {
                dr = -1;
            }
            if (guard == 'v') {
                dr = 1;
            }
            if (guard == '<') {
                dc = -1;
            }
            if (guard == '>') {
                dc = 1;
            }

            int row = r + dr;
            int col = c + dc;

            while (row >= 0 && row < 7 &&
                col >= 0 && col < 7) {

                if (row == playerRow &&
                    col == playerCol) {

                    gameOver = true;
                    return;
                }

                if (board[row][col] != ' ') {
                    break;
                }

                row += dr;
                col += dc;
            }
        }
    }
}

void check_turns() {

    cout << "Moves Remaining: " << turns << endl;

    if (turns <= 0) {
        cout << endl << "Out of moves!" << endl;
        gameOver = true;
    }
}

void menu_validation() {
    bool valid_input;
    string response;
    do {
        cin >> response;

        if (cin.fail()) {
            valid_input = false;
            cout << endl << "Please enter the name or number of the map you wish to play! ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        for (char& c : response) {
            c = tolower(c);
        }

        if (response == "1" || response == "beginner") {
            map = 1;
            turns = 15;
            valid_input = true;
        }
        else if (response == "2" || response == "intermediate") {
            map = 2;
            turns = 12;
            valid_input = true;
        }
        else if (response == "3" || response == "advanced") {
            map = 3;
            turns = 18;
            valid_input = true;
        }
        else
        {
            valid_input = false;
            cout << endl << "Please enter the name or number of the map you wish to play! ";
        }

    } while (!valid_input);

}


int main() {

    bool playAgain = true;

    while (playAgain) {

        gameOver = false;
        winGame = false;

        cout << "Welcome to Generic Spy Game!" << endl;
        cout << "Choose a map:" << endl;
        cout << "1) Beginner" << endl;
        cout << "2) Intermediate" << endl;
        cout << "3) Advanced" << endl << endl;

        menu_validation();

        make_board();

        while (!gameOver && !winGame) {

            print_board();

            check_turns();

            check_vision();

            if (gameOver) {
                break;
            }

            cout << endl << "Move (wasd): ";

            if (move_player() == true) {
                turns--;
            }

            if (winGame || gameOver) {
                break;
            }

            move_guards();

            check_vision();
        }

        print_board();

        if (winGame) {
            cout << endl << "MISSION SUCCESS!" << endl;
        }
        else {
            cout << endl << "MISSION FAILED!" << endl;
        }

        string again;

        cout << endl << "Play another level? (y/n): ";
        cin >> again;

        for (char& c : again) {
            c = tolower(c);
        }

        if (again != "y" && again != "yes") {
            playAgain = false;
        }
    }
}