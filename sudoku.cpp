//
// Created by Alex Bull on 25/12/2024.
//
#include <iostream>
#include <cassert>
#include <cctype>
#include <fstream>
#include "sudoku.h"
#include <chrono>

using namespace std;

/* You are pre-supplied with the functions below. Add your own
   function definitions to the end of this file. */

/* pre-supplied function to load a Sudoku board from a file */
void load_board(const char* filename, char board[9][9]) {

    cout << "Loading Sudoku board from file '" << filename << "'... ";

    ifstream in(filename);
    if (!in) {
        cout << "Failed!\n";
    }
    assert(in);

    char buffer[512];

    int row = 0;
    in.getline(buffer,512);
    while (in && row < 9) {
        for (int n=0; n<9; n++) {
            assert(buffer[n] == '.' || isdigit(buffer[n]));
            board[row][n] = buffer[n];
        }
        row++;
        in.getline(buffer,512);
    }

    cout << ((row == 9) ? "Success!" : "Failed!") << '\n';
    assert(row == 9);
}

/* internal helper function */
void print_frame(int row) {
    if (!(row % 3)) {
        cout << "  +===========+===========+===========+\n";
    } else {
        cout << "  +---+---+---+---+---+---+---+---+---+\n";
    }
}

/* internal helper function */
void print_row(const char* data, int row) {
    cout << (char) ('A' + row) << " ";
    for (int i=0; i<9; i++) {
        cout << ( (i % 3) ? ':' : '|' ) << " ";
        cout << ( (data[i]=='.') ? ' ' : data[i]) << " ";
    }
    cout << "|\n";
}

/* pre-supplied function to display a Sudoku board */
void display_board(const char board[9][9]) {
    cout << "    ";
    for (int r=0; r<9; r++) {
        cout << (char) ('1'+r) << "   ";
    }
    cout << '\n';
    for (int r=0; r<9; r++) {
        print_frame(r);
        print_row(board[r],r);
    }
    print_frame(9);
}

/* add your functions here */

bool is_complete(const char board[9][9]) {
    for (int row=0; row<9; row++) {
        for (int col=0; col<9; col++) {
            if (!isdigit(board[row][col])) {
                return false;
            }
        }
    }
    return true;
}


/* If position is invalid (e.g. because the coordinates are
out of range), or the placing of the digit at position is invalid (e.g. because it would
result in two copies of the same digit in the same row), then the return value of the
function should be false, and board should be unaltered. */
/* Otherwise, the return value
of the function should be true and board should be updated to reflect the placing of
digit at position.*/
//check coordinates in range
//check digit not already in same row/col
//check digit not already in same mini-sudoku

bool make_move(const char position[2], char digit, char board[9][9]) {
    //check coords

    if (position[0] < 'A' || position[0] > 'I') {
        return false;
    }
    if (position[1] < '1' || position[1] > '9') {
        return false;
    }
    //check square empty:
    int row = static_cast<int>(position[0] - 'A');
    int col = static_cast<int>(position[1] - '1');
    if (isdigit(board[row][col])) {
        return false;
    }
    //check if in same row / column
    //row first
    for (int col_loop = 0; col_loop < 9; col_loop++) {
        if (board[row][col_loop] == digit) {
            return false;
        }
    }
    //now check column
    for (int row_loop = 0; row_loop < 9; row_loop++) {
        if (board[row_loop][col] == digit) {
            return false;
        }
    }

    //finally check if in same mini sudoku...
    // % 3 gives us the amount by which it is offset
    int row_offset = row % 3;
    int col_offset = col % 3;
    int mini_sudoku_row;
    int mini_sudoku_col;
    if (row_offset == 0) {
        mini_sudoku_row = row;
    }
    else if (row_offset == 1) {
        mini_sudoku_row = row - 1;
    }
    else {
        mini_sudoku_row = row - 2;
    }
    if (col_offset == 0) {
        mini_sudoku_col = col;
    }
    else if (col_offset == 1) {
        mini_sudoku_col = col - 1;
    }
    else {
        mini_sudoku_col = col - 2;
    }


    for (int row_starter = mini_sudoku_row ; row_starter < mini_sudoku_row + 3;
    row_starter++) {
        for (int col_starter = mini_sudoku_col ; col_starter < mini_sudoku_col +
         3; col_starter++) {
            if (board[row_starter][col_starter] == digit) {
                return false;
            }
        }
    }

    //if reached this point we can return true, and update board
    board[row][col] = digit;
    return true;
}


bool save_board(char const* filename, char board[9][9]) {
    ofstream output;
    output.open(filename);
    if (output.fail()) {
        cout << "failed to open file!\n";
        return false;
    }
    if (!output.is_open()) {
        output.clear();
        output.open(filename, std::ios::out); // create file
        output.close();
        output.open(filename);
        cout << "FILE CREATED ANEW" << endl;
    }
    for (int row=0; row<9; row++) {
        for (int col=0; col<9; col++) {
            output << board[row][col];
            if (col == 8) {
                output << "\n";
            }
            if (!output.good()) {
                cout << "some error occurred\n";
                output.close();
                return false;
            }
        }
    }
    if (!output.good()) {
        cout << "SOME ERROR OCCURRED\n";
        output.close();
        return false;
    }
    output.close();
    return true;
}


bool solve_board(char board[9][9]) {
    int recursion_counter = 0;
    const auto start = chrono::steady_clock::now();
    if (solve_board(board, recursion_counter)) {
        const auto end = chrono::steady_clock::now();
        const chrono::duration<double> elapsed_seconds = end - start;
        cout << "Total recursion time is: " << elapsed_seconds.count() << " seconds\n";
        cout << "Recursion count: " << recursion_counter << endl;
        return true;
    }
    else {
        const auto end = chrono::steady_clock::now();
        const chrono::duration<double> elapsed_seconds = end - start;
        cout << "Total recursion time is: " << elapsed_seconds.count() << " seconds\n";
        return false;
    }
}

//Needs to be recursive
//Essentially we need to traverse through the board
//upon finding the first space, we call make_move with digit 1
//if true, we then recursively call solve_board
//if false, we undo the move

bool solve_board(char board[9][9], int& recursion_counter) {

    if (is_complete(board)) {
        return true;
    }

    for (int row=0; row<9; row++) {
        for (int col=0; col<9; col++) {

            //find empty square
            if (!isdigit(board[row][col])) {

                //try all possible digits
                for (char digit = '1'; digit <= '9'; digit++) {

                    //if digit is a valid move, make it and call recursion
                    char position[2];
                    position[0] = 'A' + row;
                    position[1] = '1' + col;
                    if (make_move(position, digit, board)) {
                        recursion_counter++;
                        if (solve_board(board, recursion_counter)) {
                            return true;
                        }
                        else {
                            //undo move
                            board[row][col] = '.';
                        }
                    }
                    //try another digit
                }
                //no move possible
                return false;
            }
        }
    }
}



