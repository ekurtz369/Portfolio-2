#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Grid {
    char type;
    char interactable;
    int category;
    char unique;
    bool is_triggered;
};

Grid board[7][7];

int turns;
int map;

int playerRow;
int playerCol;

bool gameOver = false;
bool winGame = false;


struct Guard {
    int r;
    int c;
    char direction;
    bool area_patrol;
};

vector<Guard> guards;

bool is_guard(char c) {
    return (c == '^' || c == 'v' || c == '<' || c == '>');
}

char rotate(char guard) {
    if (guard == '^') {
        return '>';
    }
    if (guard == '>') {
        return 'v';
    }
    if (guard == 'v') {
        return '<';
    }
    return '^';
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

void tiles(int r, int c, char t) {
    board[r][c].is_triggered = false;
    board[r][c].type = t;
    board[r][c].interactable = 'N';
    board[r][c].category = 0;
    board[r][c].unique = t;
}

void add_door(int r, int c, int cat, char sym) {
    board[r][c].is_triggered = false;
    board[r][c].type = '#';
    board[r][c].interactable = 'D';
    board[r][c].category = cat;
    board[r][c].unique = sym;
}

void add_switch(int r, int c, int cat, char sym) {
    board[r][c].is_triggered = false;
    board[r][c].type = '.';
    board[r][c].interactable = 'S';
    board[r][c].category = cat;
    board[r][c].unique = sym;
}


void make_board() {
    guards.clear();
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            tiles(i, j, ' ');
        }
    }

    if (map == 1) {
        for (int i = 0; i < 7; i++) {
            tiles(0, i, '#');
            tiles(6, i, '#');

            tiles(i, 0, '#');
            tiles(i, 6, '#');
        }
        playerRow = 5;
        playerCol = 1;
        tiles(1, 5, '$');

        add_switch(5, 3, 1, 'a');
        add_door(3, 3, 1, 'A');

        add_switch(5, 5, 2, 'b');
        add_door(1, 4, 2, 'B');

        guards.push_back({ 2, 2, 'v', false });
    }
    else if (map == 2) {
        for (int i = 0; i < 7; i++) {
            tiles(0, i, '#');
            tiles(6, i, '#');

            tiles(i, 0, '#');
            tiles(i, 6, '#');
        }
        tiles(2, 2, '#');
        tiles(2, 3, '#'); 
        tiles(2, 4, '#');

        tiles(3, 2, '#');
        tiles(3, 3, '#');
        tiles(3, 4, '#');

        tiles(4, 2, '#'); 
        tiles(4, 3, '#'); 
        tiles(4, 4, '#');

        playerRow = 5;
        playerCol = 5;
        tiles(1, 5, '$');

        guards.push_back({ 1, 1, '>', true });
    }
    else if (map == 3) {
        for (int i = 0; i < 7; i++) {
            tiles(0, i, '#');
            tiles(6, i, '#');

            tiles(i, 0, '#');
            tiles(i, 6, '#');
        }
        tiles(2, 2, '#');
        tiles(4, 4, '#');

        tiles(1, 4, '#');
        tiles(5, 2, '#');

        playerRow = 1;
        playerCol = 1;
        tiles(5, 5, '$');

        guards.push_back({ 3, 3, '^', true });
    }
    else if (map == 4) {
        for (int i = 0; i < 7; i++) {
            tiles(0, i, '#');
            tiles(6, i, '#');

            tiles(i, 0, '#');
            tiles(i, 6, '#');
        }
        playerRow = 1; 
        playerCol = 1;
        tiles(5, 5, '$');

        add_switch(3, 3, 3, 'a');
        add_door(4, 5, 3, 'A');

        guards.push_back({ 1, 3, 'v', false });
    }
}

void print_board() {
    char visual[7][7];
    
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (board[i][j].interactable != 'N') {
                visual[i][j] = board[i][j].unique;
            }
            else {
                visual[i][j] = board[i][j].type;
            }
        }
    }
    
    for (const auto& g : guards) {
        visual[g.r][g.c];
        if (g.area_patrol) {
            visual[g.r][g.c] = toupper(g.direction);
        }
        else {
            visual[g.r][g.c] = g.direction;
        }
    }

    visual[playerRow][playerCol] = '@';

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            cout << visual[i][j];
        }
        cout << endl;
    }
}

void check_switch(int r, int c) {
    if (board[r][c].interactable == 'S') {
        int cat = board[r][c].category;

        board[r][c].is_triggered = !board[r][c].is_triggered;

        for (int i = 0; i < 7; i++) {
            for (int j = 0; j < 7; j++) {
                if (board[i][j].interactable == 'D' && board[i][j].category == cat) {
                    if (board[r][c].is_triggered){
                        board[i][j].type = '.';
                        board[i][j].unique = '.';
                    }
                    else {
                        board[i][j].type = '#';
                        if (cat == 1) {
                            board[i][j].unique = 'A';
                        }
                        else if (cat == 2) {
                            board[i][j].unique = 'B';
                        }
                        else {
                            board[i][j].unique = 'C';
                        }
                    }
                    if (board[i][j].type == '#' && i == playerRow && j == playerCol) {
                        cout << endl << "CRUSHED! A door closed on you!" << endl;
                        gameOver = true;
                    }
                }
            }
        }
    }
}

bool move_player() {
    bool valid_input;
    string choice;
    int newRow = playerRow;
    int newCol = playerCol;

    do {
        cout << endl << "Move (wasd) or type 'inspect': ";
        cin >> choice;
        if (cin.fail()) {
            valid_input = false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == "inspect") {
            int ir, ic;
            cout << "Enter the row to inspect (0-6): ";
            cin >> ir;
            cout << "Enter the column to inspect (0-6): ";
            cin >> ic;

            if (cin.fail() || ir < 0 || ir >= 7 || ic < 0 || ic >= 7) {
                cout << "Invalid coordinates!" << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                cout << "--- Inspection Report [" << ir << "][" << ic << "] ---" << endl;
                if (board[ir][ic].interactable == 'D') {
                    string state;
                    if (board[ir][ic].type == '.') {
                        state = "OPENED";
                    }
                    else {
                        state = "CLOSED";
                    }
                    cout << "Tile contains a Door (Category " << board[ir][ic].category << ") Status: " << state << endl;
                }
                else if (board[ir][ic].interactable == 'S') {
                    cout << "Tile contains a Switch (Category " << board[ir][ic].category << ")" << endl;
                }
                else if (board[ir][ic].type == '#') {
                    cout << "Tile contains a Wall." << endl;
                }
                else if (board[ir][ic].type == '$') {
                    cout << "Tile contains the Goal ($)." << endl;
                }
                else {
                    cout << "Tile contains an Open Pathway." << endl;
                }

                if (ir == playerRow && ic == playerCol) {
                    cout << "You are standing here (@)." << endl;
                }
                for (const auto& g : guards) {
                    if (g.r == ir && g.c == ic) {
                        cout << "A Guard facing '" << g.direction << "' (";
                        if (g.area_patrol) {
                            cout << "Area Patrolling";
                        }
                        else {
                            cout << "Line Patrolling";
                        }
                        cout <<") is standing here." << endl;
                    }
                }
                cout << "---------------------------------" << endl;
            }
            return false;
        }

        if (choice == "w") { 
            valid_input = true;
            newRow--; 
        }
        else if (choice == "s") { 
            valid_input = true; 
            newRow++; 
        }
        else if (choice == "a") 
        { valid_input = true;
        newCol--;
        }
        else if (choice == "d") 
        { valid_input = true; 
        newCol++; 
        }
        else {
            valid_input = false;
            cout << "Please use wasd to move or type 'inspect'!";
        }
    } while (!valid_input);

    char target_tile = board[newRow][newCol].type;
    if (target_tile == '#') {
        cout << "You can't move through walls or locked doors! Try again." << endl;
        return false;
    }

    playerRow = newRow;
    playerCol = newCol;
    check_switch(playerRow, playerCol);

    for (const auto& g : guards) {
        if (g.r == playerRow && g.c == playerCol) {
            gameOver = true;
        }
    }

    if (target_tile == '$') {
        winGame = true;
    }
    return true;
}

void move_guards() {
    for (auto& g : guards) {
        int dr = 0, dc = 0;
        if (g.direction == '^') {
            dr = -1;
        }
        if (g.direction == 'v') {
            dr = 1;
        }
        if (g.direction == '<') {
            dc = -1;
        }
        if (g.direction == '>') {
            dc = 1;
        }

        int nr = g.r + dr;
        int nc = g.c + dc;

        bool collision = (nr < 0 || nr >= 7 || nc < 0 || nc >= 7 || board[nr][nc].type == '#');

        if (collision) {
            if (g.area_patrol) {
                g.direction = rotate(g.direction);
            }
            else {
                g.direction = opposite(g.direction);
            }

            dr = 0;
            dc = 0;
            if (g.direction == '^') {
                dr = -1;
            }
            if (g.direction == 'v') {
                dr = 1;
            }
            if (g.direction == '<') {
                dc = -1;
            }
            if (g.direction == '>') {
                dc = 1;
            }

            nr = g.r + dr;
            nc = g.c + dc;

            if (nr < 0 || nr >= 7 || nc < 0 || nc >= 7 || board[nr][nc].type == '#') {
                nr = g.r; nc = g.c;
            }
        }

        g.r = nr;
        g.c = nc;
        check_switch(g.r, g.c);

        if (g.r == playerRow && g.c == playerCol) {
            gameOver = true;
        }
    }
}

void check_vision() {
    for (const auto& g : guards) {
        int dr = 0;
        int dc = 0;
        if (g.direction == '^') {
            dr = -1;
        }
        if (g.direction == 'v') {
            dr = 1;
        }
        if (g.direction == '<') {
            dc = -1;
        }
        if (g.direction == '>') {
            dc = 1;
        }
        int row = g.r + dr; 
        int col = g.c + dc;

        while (row >= 0 && row < 7 && col >= 0 && col < 7) {
            if (row == playerRow && col == playerCol) {
                gameOver = true; 
                return; 
            }
            if (board[row][col].type == '#') {
                break;
            }
            row += dr;
            col += dc;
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
        getline(cin, response);

        if (cin.fail()) {
            valid_input = false; 
            cout << endl << "Please enter the name or number of the map you wish to play!" << endl;
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        for (char& c : response) {
            c = tolower(c);
        }

        if (response == "1" || response == "level one") {
            map = 1; 
            turns = 20; 
            valid_input = true; 
        }
        else if (response == "2" || response == "level two") {
            map = 2;
            turns = 20; 
            valid_input = true;
        }
        else if (response == "3" || response == "level three") {
            map = 3; 
            turns = 25; 
            valid_input = true; 
        }
        else if (response == "4" || response == "level four") {
            map = 4; 
            turns = 15; 
            valid_input = true; 
        }
        else { 
            valid_input = false; 
            cout << "Please enter the name or number of the map you wish to play!" << endl;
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
        cout << "1) Level One" << endl;
        cout << "2) Level Two" << endl;
        cout << "3) Level Three" << endl;
        cout << "4) Level Four" << endl << endl;

         menu_validation(); 

         make_board(); 

         while (!gameOver && !winGame) {
            print_board();

            check_turns(); 

            check_vision(); 

            if (gameOver) { 
                break;
            }

            if (move_player() == true) {
                turns--;
                if (winGame || gameOver) {
                    break;
                }

                move_guards();

                check_vision();
            }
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
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}