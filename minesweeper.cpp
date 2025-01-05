//
// Created by Alex Bull on 27/12/2024.
//
#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cassert>
#include "minesweeper.h"

using namespace std;

/* You are pre-supplied with the functions below. Add your own
   function definitions to the end of this file. */

/* pre-supplied function to load mine positions from a file */
void load_board(const char *filename, char board[9][9]) {

    cout << "Loading board from file '" << filename << "'... ";

    ifstream in(filename);
    if (!in)
        cout << "Failed!" << endl;
    //assert(in);

    char buffer[512];

    int row = 0;
    in.getline(buffer,512);
    while (in && row < 9) {
        for (int n=0; n<9; n++) {
            assert(buffer[n] == '.' || buffer[n] == '*' || buffer[n] == ' ' || buffer[n] == '?' || isdigit(buffer[n]));
            board[row][n] = buffer[n];
        }
        row++;
        in.getline(buffer,512);
    }

    cout << ((row == 9) ? "Success!" : "Failed!") << endl;
    //assert(row == 9);
}

/* internal helper function */
void print_row(const char *data, int row) {
    cout << (char) ('A' + row) << "|";
    for (int i=0; i<9; i++)
        cout << ( (data[i]=='.') ? ' ' : data[i]);
    cout << "|" << endl;
}

/* pre-supplied function to display a minesweeper board */
void display_board(const char board[9][9]) {
    cout << "  ";
    for (int r=0; r<9; r++)
        cout << (char) ('1'+r);
    cout <<  endl;
    cout << " +---------+" << endl;
    for (int r=0; r<9; r++)
        print_row(board[r],r);
    cout << " +---------+" << endl;
}

/* pre-supplied function to initialise playing board */
void initialise_board(char board[9][9]) {
    for (int r=0; r<9; r++)
        for (int c=0; c<9; c++)
            board[r][c] = '?';
}

/* add your functions here */

bool is_complete(char const mines[9][9], char const revealed[9][9]) {
    //iterate through all rows and columns
    for (int r=0; r<9; r++) {
        for (int c=0; c<9; c++) {
            //if it is not a mine, on the mines board
            if (mines[r][c] != '*') {
                //if still question mark then not complete
                if (revealed[r][c] == '?') {
                    return false;
                }
            }
        }
    }
    return true;
}

//translate position into row/column form
//check row -1, col -1 to row +1, col +1
int count_mines(const char* position, char const mines[9][9]) {
    int row = *(position) -'A';
    int col = *(position + 1) -'1';
    int num_mines = 0;
    //check vertical below
    if (row < 8) {
        if (check_mine(mines, row+1, col)) {
            num_mines++;
        }
    }

    //check vertical above
    if (row > 0) {
        if (check_mine(mines, row-1, col)) {
            num_mines++;
        }
    }

    //check horizontal right
    if (col < 8) {
        if (check_mine(mines, row, col+1)) {
            num_mines++;
        }
    }

    //check horizontal left
    if (col > 0) {
        if (check_mine(mines, row, col-1)) {
            num_mines++;
        }
    }

    //check bottom right
    if (row < 8 && col < 8) {
        if (check_mine(mines, row+1, col+1)) {
            num_mines++;
        }
    }

    //check bottom left
    if (row < 8 && col > 0 ) {
        if (check_mine(mines, row+1, col-1)) {
            num_mines++;
        }
    }

    //check top right
    if (row > 0 && col < 8) {
        if (check_mine(mines, row-1, col+1)) {
            num_mines++;
        }
    }

    //check top left
    if (row > 0 && col > 0 ) {
        if (check_mine(mines, row-1, col-1)) {
            num_mines++;
        }
    }

    return num_mines;
}

bool check_mine(char const mines[9][9], int row, int col) {
    if (mines[row][col] == '*') {
        return true;
    }
    return false;
}

//if *(position + 2) == '\0' , uncover move
//if *(position + 2) == *, flag move
//if anything else --> invalid_move
//if coordinates wrong --> invalid move
//if already uncovered or flagged --> redundant
//if mined move --> blownup
//if completes board --> solved
//else --> validmove
MoveResult make_move(const char* position, char const mines[9][9], char
    revealed[9][9]) {

    //first translate position to row/column and check if flag or uncover
    bool flagging;
    int row = *(position) -'A';
    int col = *(position + 1) -'1';
    if (*(position + 2) == '\0') {
        flagging = false;
    }
    else if (*(position + 2) == '*') {
        flagging = true;
    }
    else {
        return MoveResult::INVALID_MOVE;
    }

    //next check if coordinates are valid
    if (row > 8 || col > 8 || row < 0 || col < 0) {
        return MoveResult::INVALID_MOVE;
    }

    //next check if move is redundant
    if (revealed[row][col] != '?') {
        return MoveResult::REDUNDANT_MOVE;
    }

    //if we are uncovering, check we are not blown up
    if (!flagging) {
        if (check_mine(mines, row, col)) {
            return MoveResult::BLOWN_UP;
        }
    }

    //now we have covered all invalid moves, need to make the move and
    //check if board is complete
    if (flagging) {
        revealed[row][col] = '*';
    }
    else {
        int num_mines = count_mines(position, mines);
        if (num_mines == 0) {
            revealed[row][col] = ' ';
            char* vertical_above = convert_coordinates(position, -1, 0);
            make_move(vertical_above, mines, revealed);
            delete[] vertical_above;
            char* vertical_below = convert_coordinates(position, 1, 0);
            make_move(vertical_below, mines, revealed);
            delete[] vertical_below;
            char* horizontal_right = convert_coordinates(position, 0, 1);
            make_move(horizontal_right, mines, revealed);
            delete[] horizontal_right;
            char* horizontal_left = convert_coordinates(position, 0, -1);
            make_move(horizontal_left, mines, revealed);
            delete[] horizontal_left;
            char* top_right = convert_coordinates(position, -1, 1);
            make_move(top_right, mines, revealed);
            delete[] top_right;
            char* bottom_right = convert_coordinates(position, 1, 1);
            make_move(bottom_right, mines, revealed);
            delete[] bottom_right;
            char* bottom_left = convert_coordinates(position, 1, -1);
            make_move(bottom_left, mines, revealed);
            delete[] bottom_left;
            char* top_left = convert_coordinates(position, -1, -1);
            make_move(top_left, mines, revealed);
            delete[] top_left;
        }
        else {
            revealed[row][col] = static_cast<char>(num_mines + 48);
        }
    }

    //check if board is complete
    if (is_complete(mines, revealed)) {
        return MoveResult::SOLVED_BOARD;
    }
    else {
        return MoveResult::VALID_MOVE;
    }
}

char* convert_coordinates(const char* position, int row, int col) {
    char* new_coordinates = new char[3];
    if (row == 0) {
        new_coordinates[0] = position[0];
    }
    else if (row == 1) {
        new_coordinates[0] = position[0] + 1;
    }
    else if (row == -1) {
        new_coordinates[0] = position[0] - 1;
    }
    if (col == 0) {
        new_coordinates[1] = position[1];
    }
    else if (col == 1) {
        new_coordinates[1] = position[1] + 1;
    }
    else if (col == -1) {
        new_coordinates[1] = position[1] - 1;
    }
    return new_coordinates;
}


//first thing we can do is if there is 1 next to only other
//digits or blank spaces, except for 1 question - we know we can flag it

//if none, look for if there is any other number surrounded by just one question mark
//and calculate if the question mark is a mine or not (so flagging or not)

//then look if there is a standalone question mark, meaning we can uncover it? CHECK

/*
bool find_safe_move(char revealed[9][9], char* move) {

    *move = '\0'; //clearing move string

    //find a 1 that doesn't have a right number of mines next to it and only has
    //one question mark left

    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (isdigit(revealed[r][c])) {
                int total_adjacent_mines = static_cast<int>(revealed[r][c] - '0');
                int revealed_adjacent_mines = count_revealed(revealed, r, c);
                if (total_adjacent_mines - revealed_adjacent_mines == 1) {
                    if (one_adjacent_question_mark(revealed, r, c)) {
                        char* mine_location = find_adjacent_question_mark
                        (revealed, r, c);
                        strcat(move, mine_location);
                        delete[] mine_location;
                        return true;
                    }
                }
            }
            //look for 1s with a mine next to them and a question mark next to them
            if (revealed[r][c] == '1') {
                if (one_adjacent_mine(revealed, r, c)) {
                    if (adjacent_question_marks(revealed, r, c)) {
                        char* question_location = find_adjacent_question_mark
                        (revealed, r, c);
                        *(question_location + 2) = '\0';
                        strcat(move, question_location);
                        delete[] question_location;
                        return true;
                    }
                }
            }
        }
    }


    return false;
}
*/
bool find_safe_move(char revealed[9][9], char* move) {

    *move = '\0'; //clearing move string

    //find a number that has one less mine adjacent to it than its number and only has
    //one question mark left

    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (isdigit(revealed[r][c])) {
                int total_adjacent_mines = static_cast<int>(revealed[r][c] - '0');
                int revealed_adjacent_mines = count_revealed(revealed, r, c);
                if (total_adjacent_mines - revealed_adjacent_mines == 1) {
                    if (one_adjacent_question_mark(revealed, r, c)) {
                        char* mine_location = find_adjacent_question_mark(revealed, r, c);
                        strcat(move, mine_location);
                        delete[] mine_location;
                        return true;
                    }
                }
                else if (total_adjacent_mines - revealed_adjacent_mines == 0) {
                    int num_qmarks = adjacent_question_marks(revealed, r, c);
                    if (num_qmarks) {
                        char* question_location = find_adjacent_question_mark(revealed, r, c);
                        *(question_location + 2) = '\0';
                        strcat(move, question_location);
                        delete[] question_location;
                        return true;
                    }
                }
            }
        }
    }


    return false;
}





int count_revealed(char revealed[9][9], int row, int col) {
    //check vertical below
    int total_revealed_mines = 0;
    if (row < 8) {
        if (revealed[row+1][col] == '*') {
            total_revealed_mines++;
        }
    }

    //check vertical above
    if (row > 0) {
        if (revealed[row-1][col] == '*') {
            total_revealed_mines++;
        }
    }

    //check horizontal right
    if (col < 8) {
        if (revealed[row][col+1] == '*') {
            total_revealed_mines++;
        }
    }

    //check horizontal left
    if (col > 0) {
        if (revealed[row][col-1] == '*') {
            total_revealed_mines++;
        }
    }

    //check bottom right
    if (row < 8 && col < 8) {
        if (revealed[row+1][col+1] == '*') {
            total_revealed_mines++;
        }
    }

    //check bottom left
    if (row < 8 && col > 0 ) {
        if (revealed[row+1][col-1] == '*') {
            total_revealed_mines++;
        }
    }

    //check top right
    if (row > 0 && col < 8) {
        if (revealed[row-1][col+1] == '*') {
            total_revealed_mines++;
        }
    }

    //check top left
    if (row > 0 && col > 0 ) {
        if (revealed[row-1][col-1] == '*') {
            total_revealed_mines++;
        }
    }
    return total_revealed_mines;
}

bool one_adjacent_question_mark(char revealed[9][9], int row, int col) {
    //check vertical below
    int total_question_marks = 0;
    if (row < 8) {
        if (revealed[row+1][col] == '?') {
            total_question_marks++;
        }
    }

    //check vertical above
    if (row > 0) {
        if (revealed[row-1][col] == '?') {
            total_question_marks++;
        }
    }

    //check horizontal right
    if (col < 8) {
        if (revealed[row][col+1] == '?') {
            total_question_marks++;
        }
    }

    //check horizontal left
    if (col > 0) {
        if (revealed[row][col-1] == '?') {
            total_question_marks++;
        }
    }

    //check bottom right
    if (row < 8 && col < 8) {
        if (revealed[row+1][col+1] == '?') {
            total_question_marks++;
        }
    }

    //check bottom left
    if (row < 8 && col > 0 ) {
        if (revealed[row+1][col-1] == '?') {
            total_question_marks++;
        }
    }

    //check top right
    if (row > 0 && col < 8) {
        if (revealed[row-1][col+1] == '?') {
            total_question_marks++;
        }
    }

    //check top left
    if (row > 0 && col > 0 ) {
        if (revealed[row-1][col-1] == '?') {
            total_question_marks++;
        }
    }
    if (total_question_marks == 1) {
        return true;
    }
    else {
        return false;
    }
}

char* find_adjacent_question_mark(char revealed[9][9], int row, int col) {
    char* question_mark_location = new char[3];
    if (row < 8) {
        if (revealed[row+1][col] == '?') {
            *question_mark_location = 'A' + (row + 1);
            *(question_mark_location + 1) = '1' + col;
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check vertical above
    if (row > 0) {
        if (revealed[row-1][col] == '?') {
            *question_mark_location = 'A' + (row - 1);
            *(question_mark_location + 1) = '1' + col;
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check horizontal right
    if (col < 8) {
        if (revealed[row][col+1] == '?') {
            *question_mark_location = 'A' + (row);
            *(question_mark_location + 1) = '1' + (col+1);
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check horizontal left
    if (col > 0) {
        if (revealed[row][col-1] == '?') {
            *question_mark_location = 'A' + (row);
            *(question_mark_location + 1) = '1' + (col-1);
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check bottom right
    if (row < 8 && col < 8) {
        if (revealed[row+1][col+1] == '?') {
            *question_mark_location = 'A' + (row+1);
            *(question_mark_location + 1) = '1' + (col+1);
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check bottom left
    if (row < 8 && col > 0 ) {
        if (revealed[row+1][col-1] == '?') {
            *question_mark_location = 'A' + (row+1);
            *(question_mark_location + 1) = '1' + (col-1);
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check top right
    if (row > 0 && col < 8) {
        if (revealed[row-1][col+1] == '?') {
            *question_mark_location = 'A' + (row-1);
            *(question_mark_location + 1) = '1' + (col+1);
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }

    //check top left
    if (row > 0 && col > 0 ) {
        if (revealed[row-1][col-1] == '?') {
            *question_mark_location = 'A' + (row-1);
            *(question_mark_location + 1) = '1' + (col-1);
            *(question_mark_location + 2) = '*';
            return question_mark_location;
        }
    }
}

bool one_adjacent_mine(char revealed[9][9], int row, int col) {
    //check vertical below
    int total_mines = 0;
    if (row < 8) {
        if (revealed[row+1][col] == '*') {
            total_mines++;
        }
    }

    //check vertical above
    if (row > 0) {
        if (revealed[row-1][col] == '*') {
            total_mines++;
        }
    }

    //check horizontal right
    if (col < 8) {
        if (revealed[row][col+1] == '*') {
            total_mines++;
        }
    }

    //check horizontal left
    if (col > 0) {
        if (revealed[row][col-1] == '*') {
            total_mines++;
        }
    }

    //check bottom right
    if (row < 8 && col < 8) {
        if (revealed[row+1][col+1] == '*') {
            total_mines++;
        }
    }

    //check bottom left
    if (row < 8 && col > 0 ) {
        if (revealed[row+1][col-1] == '*') {
            total_mines++;
        }
    }

    //check top right
    if (row > 0 && col < 8) {
        if (revealed[row-1][col+1] == '*') {
            total_mines++;
        }
    }

    //check top left
    if (row > 0 && col > 0 ) {
        if (revealed[row-1][col-1] == '*') {
            total_mines++;
        }
    }
    if (total_mines == 1) {
        return true;
    }
    else {
        return false;
    }
}

int adjacent_question_marks(char revealed[9][9], int row, int col) {
    //check vertical below
    int total_question_marks = 0;
    if (row < 8) {
        if (revealed[row+1][col] == '?') {
            total_question_marks++;
        }
    }

    //check vertical above
    if (row > 0) {
        if (revealed[row-1][col] == '?') {
            total_question_marks++;
        }
    }

    //check horizontal right
    if (col < 8) {
        if (revealed[row][col+1] == '?') {
            total_question_marks++;
        }
    }

    //check horizontal left
    if (col > 0) {
        if (revealed[row][col-1] == '?') {
            total_question_marks++;
        }
    }

    //check bottom right
    if (row < 8 && col < 8) {
        if (revealed[row+1][col+1] == '?') {
            total_question_marks++;
        }
    }

    //check bottom left
    if (row < 8 && col > 0 ) {
        if (revealed[row+1][col-1] == '?') {
            total_question_marks++;
        }
    }

    //check top right
    if (row > 0 && col < 8) {
        if (revealed[row-1][col+1] == '?') {
            total_question_marks++;
        }
    }

    //check top left
    if (row > 0 && col > 0 ) {
        if (revealed[row-1][col-1] == '?') {
            total_question_marks++;
        }
    }
    return total_question_marks;
}


void solve_board(const char mines[9][9], char revealed[9][9], char* moves) {
    char move[512];
    move[0] = '\0';

    if (is_complete(mines, revealed)) {
        cout << "Board is solvable." << endl;
        return;
    }

    //make safe move if available
    if (find_safe_move(revealed, move)) {
        make_move(move, mines, revealed);
        return solve_board(mines, revealed, moves);
    }



    //if no safe move available determine the square that will uncover the most squares
    int previous_uncovered_squares = 0;
    char back_up_board[9][9];
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            back_up_board[i][j] = revealed[i][j];
            if (revealed[i][j] == '?') {
                previous_uncovered_squares++;
            }
        }
    }
    int current_max_uncovered = 0;
    char best_position[4];
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (revealed[r][c] == '?') {
                char position[4];
                position[0] = 'A' + r;
                position[1] = '1' + c;
                if (mines[r][c] == '*') {
                    position[2] = '*';
                    position[3] = '\0';
                }
                else {
                    position[2] = '\0';
                }
                make_move(position, mines, revealed);
                while (find_safe_move(revealed, move)) {
                    make_move(move, mines, revealed);
                }
                int new_uncovered_squares = 0;
                for (int i = 0; i < 9; i++) {
                    for (int j = 0; j < 9; j++) {
                        if (revealed[i][j] == '?') {
                            new_uncovered_squares++;
                        }
                    }
                }
                int total_uncovered_squares = previous_uncovered_squares - new_uncovered_squares;
                if (total_uncovered_squares > current_max_uncovered) {
                    current_max_uncovered = total_uncovered_squares;
                    best_position[0] = 'A' + r;
                    best_position[1] = '1' + c;
                    if (mines[r][c] == '*') {
                        best_position[2] = '*';
                        best_position[3] = '\0';
                    }
                    else {
                        best_position[2] = '\0';
                    }
                }
            }
            //reset revealed board
            for (int r = 0; r < 9; r++) {
                for (int c = 0; c < 9; c++) {
                    revealed[r][c] = back_up_board[r][c];
                }
            }
        }
    }
    strcat(moves, best_position);
    strcat(moves, ", ");
    make_move(best_position, mines, revealed);
    return (solve_board(mines, revealed, moves));
}

