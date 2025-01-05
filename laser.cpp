//
// Created by Alex Bull on 31/12/2024.
//

#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>
#include "laser.h"

using namespace std;

/* pre-supplied helper function which allocates a dynamic 2D array */
char **allocate_2D_array(int rows, int columns) {
  char **array = new char *[rows];
  assert(array);
  for (int r=0; r<rows; r++) {
    array[r] = new char[columns];
    assert(array[r]);
  }
  return array;
}

/* pre-supplied helper function which deallocates a dynamic 2D array */
void deallocate_2D_array(char **array, int rows) {
  for (int r=0; r<rows; r++)
    delete [] array[r];
  delete [] array;
}

/* internal helper function which gets the dimensions of a board */
bool get_board_dimensions(const char *filename, int &height, int &width) {
  char line[512];

  ifstream input(filename);

  height = width = 0;

  input.getline(line,512);
  while (input) {
    if ( (int) strlen(line) > width)
      width = strlen(line);
    height++;
    input.getline(line,512);
  }

  if (height > 0)
    return true;
  return false;
}

/* internal helper function which removes carriage returns and newlines from end of strings */
void filter (char *line) {
  while (*line) {
    if (!isprint(*line))
     *line = '\0';
    line++;
  }
}

/* pre-supplied function to load a board from a file*/
char **load_board(const char *filename, int &height, int &width) {

  bool success = get_board_dimensions(filename, height, width);

  if (!success)
    return NULL;

  char **board = allocate_2D_array(height, width + 1);

  ifstream input(filename);

  char line[512];

  for (int r = 0; r<height; r++) {
    input.getline(line, 512);
    filter(line);
    strcpy(board[r], line);
  }

  return board;
}

/* pre-supplied function to print a board */
void print_board(char **board, int height, int width) {
  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    if (c && (c % 10) == 0)
      cout << c/10;
    else
      cout << " ";
  cout << endl;

  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    cout << (c % 10);
  cout << endl;

  for (int r=0; r<height; r++) {
    cout << setw(4) << r << " ";
    for (int c=0; c<width; c++)
      cout << board[r][c];
    cout << endl;
  }
}

/* add your own function definitions here */

//only scan leftmost column of board... if it contains '>', return true
//set row to the row index
//else set row to -1 and return false
bool find_laser(char** boad, int height, int width, int& row) {
  int col = 0;
  for (int r=0; r<height; r++) {
    if (boad[r][col] == '>') {
      row = r;
      return true;
    }
  }
  row = -1;
  return false;
}


//If there is no mirror at the coordinates return \0
//if there is no character attached, return \0
//else return the character attached
//characters can be NW NE SW SE of the mirror
char mirror_label(char** board, int height, int width, int row, int column) {
  //check for mirror

  if (board[row][column] != '\\' && board[row][column] != '/') {
    return '\0'; //no mirror found
  }


  //check all directions for a letter
  //check north east
  translate_direction(row, column, height, width, NORTH);
  translate_direction(row, column, height, width, EAST);
  if (isalpha(board[row][column])) {
    char letter = board[row][column];
    untranslate_direction(row, column, height, width, EAST);
    //go north again to see if another mirror in your 'airspace', we give priority south
    translate_direction(row, column, height, width, NORTH);
    if (board[row][column] == '/' || board[row][column] == '\\') {
      letter = '\0';
    }
    return letter;
  }
  untranslate_direction(row, column, height, width, EAST);
  untranslate_direction(row, column, height, width, NORTH);



  //check north west
  translate_direction(row, column, height, width, NORTH);
  translate_direction(row, column, height, width, WEST);
  if (isalpha(board[row][column])) {
    char letter = board[row][column];
    untranslate_direction(row, column, height, width, WEST);
    //go north again to see if another mirror in your 'airspace', we give priority south
    translate_direction(row, column, height, width, NORTH);
    if (board[row][column] != '/' || board[row][column] == '\\') {
      return letter;
    }
    else {
      letter = '\0';
      return letter;
    }
  }
  untranslate_direction(row, column, height, width, WEST);
  untranslate_direction(row, column, height, width, NORTH);

  //check southeast
  translate_direction(row, column, height, width, SOUTH);
  translate_direction(row, column, height, width, EAST);
  if (isalpha(board[row][column])) {
    return board[row][column];
  }
  untranslate_direction(row, column, height, width, EAST);
  untranslate_direction(row, column, height, width, SOUTH);

  //check southwest
  translate_direction(row, column, height, width, SOUTH);
  translate_direction(row, column, height, width, WEST);
  if (isalpha(board[row][column])) {
    return board[row][column];
  }
  untranslate_direction(row, column, height, width, WEST);
  untranslate_direction(row, column, height, width, SOUTH);

  //if no letter found:
  return '\0';
}


char check_for_letter(char** board, int height, int width, int row, int column) {



}

void translate_direction(int& row, int& column, int height, int width, Direction direction) {
  switch (direction) {
    case Direction::NORTH: {
      if (row > 0) {
        row--;
      }
      else {
        cout << "Can't go out of bounds north\n";
      }
      break;
    }
    case Direction::EAST: {
      if (column < width -1) {
        column++;
      }
      else {
        cout << "Can't go out of bounds east\n";
      }
      break;
    }
    case Direction::SOUTH: {
      if (row < height - 1) {
        row++;
      }
      else {
        cout << "Can't go out of bounds south\n";
      }
      break;
    }
    case Direction::WEST: {
      if (column > 0) {
        column--;
      }
      else {
        cout << "Can't go out of bounds west\n";
      }
      break;
    }
  }
}

void untranslate_direction(int& row, int& column, int height, int width, Direction direction) {
  switch (direction) {
    case Direction::NORTH: {
      row++;
      break;
    }
    case Direction::EAST: {
      column--;
      break;
    }
    case Direction::SOUTH: {
      row--;
      break;
    }
    case Direction::WEST: {
      column++;
      break;
    }
  }
}

//function should return true if and only of the laser beam final coordinates
// correspond to '@' (i.e. when width-1 is reached)

// BUT the function can terminate if reached an edge, or a question mark, and return false

//each letter found needs to be added to message

//We know laser beam always starts in an East direction (from left)
//helper function move east...
//helper function update board (based on direction)
//helper function change direction based on mirror
//each move you need to check if reached a mirror or a question mark or final edge
//each mirror check for letter r

bool shoot(char** board, int height, int width, char* message, int& last_row,
 int& last_col) {

  //STEP 1) find entrance point

  int row = 0;
  int col = 0;
  if (!find_laser(board, height, width, row)) {
    cout << "NO LASER FOUND\n";
    return false;
  }

  //no we have row and col set to last start point, we know we always start
  // in EAST direction
  Direction current_direction = Direction::EAST;

  //reset message to '\0'
  *message = '\0';

  // Reset laser traces on the board (i.e., '-', '|', '+')
  for (int row = 0; row < height; ++row) {
    for (int col = 0; col < width; ++col) {
      if (board[row][col] == '-' || board[row][col] == '|' || board[row][col] == '+') {
        board[row][col] = ' ';  // Reset to empty space
      }
    }
  }

  return recursive_path(board, height, width, message, last_row, last_col, current_direction,
    row, col);
}

bool recursive_path(char** board, int height, int width, char* message, int& last_row, int& last_col, Direction direction,
  int& row, int& col) {

  //as long as we don't hit a mirror/question mark/edge etc...
  while (isspace(check_for_space(board, height, width, row, col, direction))) {
    make_move(board, height, width, row, col, direction);
    update_board(board, height, width, row, col, direction);
  }

  if (check_for_space(board, height, width, row, col, direction) == '?') {
    make_move(board, height, width, row, col, direction);
    last_row = row;
    last_col = col;
    //cout << last_row;
    //cout << last_col;
    *message = '\0';
    return false;
  }

  if (check_for_space(board, height, width, row, col, direction) == '#') {
    make_move(board, height, width, row, col, direction);
    *message = '\0';
    return false;
  }

  if (check_for_space(board, height, width, row, col, direction) == '@') {
    last_row = row;
    last_col = col + 1;
    *message = '\0';
    return true;
  }

  if (check_for_space(board, height, width, row, col, direction) == '|' ||
    check_for_space(board, height, width, row, col, direction) == '-') {
    make_move(board, height, width, row, col, direction);
    update_board(board, height, width, row, col, direction);
    return recursive_path(board, height, width, message, last_row, last_col,
      direction, row, col);
  }

  if (check_for_space(board, height, width, row, col, direction) == '/' ||
    check_for_space(board, height, width, row, col, direction) == '\\') {
    make_move(board, height, width, row, col, direction);
    //cout << "Mirror at " << row << "," << col << "has label " << mirror_label(board, height, width, row, col) << endl;
    if (mirror_label(board, height, width, row, col)) {
      *message = mirror_label(board, height, width, row, col);
      message++;
    }
    direction = change_direction(direction, board[row][col]);
    return recursive_path(board, height, width, message, last_row, last_col,
      direction, row, col);
  }
}

//non reference so won't change the row and col in main function
char check_for_space(char** board, int height, int width, int row, int col, Direction direction) {

  if (row >= height || row < 0 || col >= width || col < 0) {
    cout << "ERROR in check for space; Can't go out of bounds space\n";
  }
  //update the coords based on the direction (using row and col now as ref.
  // params)
  translate_direction(row, col, height, width, direction);
  return board[row][col];
}

//just used to actually update the row and col, now reference params
void make_move(char** board, int height, int width, int& row, int& col,
  Direction direction) {

  if (row >= height || row < 0 || col >= width || col < 0) {
    cout << "ERROR in make move; Can't go out of bounds space\n";
  }

  translate_direction(row, col, height, width, direction);
}

//used to then leave a character on the board to plot the path
void update_board(char** board, int height, int width, int row, int col,
  Direction direction) {

  if (board[row][col] == '|' && (direction == Direction::EAST || direction == Direction::WEST)) {
    board[row][col] = '+';
    return;
  }

  if (board[row][col] == '-' && (direction == Direction::NORTH || direction == Direction::SOUTH)) {
    board[row][col] = '+';
    return;
  }

  if (direction == Direction::NORTH || direction == Direction::SOUTH) {
    board[row][col] = '|';
    return;
  }

  if (direction == Direction::EAST || direction == Direction::WEST) {
    board[row][col] = '-';
    return;
  }
}

//return new direction based on mirror

Direction change_direction(Direction current_direction, char mirror) {
  if (current_direction == Direction::NORTH) {
    if (mirror == '/') {
      return Direction::EAST;
    }
    if (mirror == '\\') {
      return Direction::WEST;
    }
  }
  if (current_direction == Direction::SOUTH) {
    if (mirror == '/') {
      return Direction::WEST;
    }
    if (mirror == '\\') {
      return Direction::EAST;
    }
  }
  if (current_direction == Direction::EAST) {
    if (mirror == '/') {
      return Direction::NORTH;
    }
    if (mirror == '\\') {
      return Direction::SOUTH;
    }
  }
  if (current_direction == Direction::WEST) {
    if (mirror == '/') {
      return Direction::SOUTH;
    }
    if (mirror == '\\') {
      return Direction::NORTH;
    }
  }
}

//Recursive bool function
//takes a board containing '?' characters and replaces each of these by a '/',
//or by a '\' or by a space in such a way that
//the laser beam accumulates the message given by input string target
//and terminates at the laser light absorber
//if all objectives met return true
//else return false

//when Q3 encounters a question mark, it returns last row and last col... as that
//so we can save progress

bool solve(char ** board, int height, int width, const char* target) {

  // Reset laser traces on the board (i.e., '-', '|', '+')
  for (int row = 0; row < height; ++row) {
    for (int col = 0; col < width; ++col) {
      if (board[row][col] == '-' || board[row][col] == '|' || board[row][col] == '+') {
        board[row][col] = ' ';  // Reset to empty space
      }
    }
  }

  char message[512];

  int last_row = 0;
  int last_col = 0;

  // Base case: Shoot the laser and check if the message matches the target.
  if (shoot(board, height, width, message, last_row, last_col)) {
    int n = 0;
    while (message[n] != '\0'){
      cout << message[n];
      n++;
    }
    return strcmp(message, target) == 0; // Check if the message matches the target.
  }


  // If shoot fails, use the provided coordinates of the '?' (last_row, last_col)
  if (board[last_row][last_col] == '?') {
    // Try replacing '?' with '/'
    board[last_row][last_col] = '/';
    if (solve(board, height, width, target)) {
      return true;
    }

    // Try replacing '?' with '\'
    board[last_row][last_col] = '\\';
    if (solve(board, height, width, target)) {
      return true;
    }

    // Try replacing '?' with ' '
    board[last_row][last_col] = ' ';
    if (solve(board, height, width, target)) {
      return true;
    }

    // Revert the '?' if no solution was found
    board[last_row][last_col] = '?';
  }

  return false;  // No solution found

}




