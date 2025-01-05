//
// Created by Alex Bull on 29/12/2024.
//

#include <iostream>
#include <fstream>
#include <cassert>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <cmath>

#include "common.h"
#include "mask.h"
#include "gogen.h"

using namespace std;

/* You are pre-supplied with the functions below. Add your own
   function definitions to the end of this file. */

/* internal helper function which allocates a dynamic 2D array */
char **allocate_2D_array(int rows, int columns) {
  char **m = new char *[rows];
  assert(m);
  for (int r=0; r<rows; r++) {
    m[r] = new char[columns];
    assert(m[r]);
  }
  return m;
}

/* internal helper function which deallocates a dynamic 2D array */
void deallocate_2D_array(char **m, int rows) {
  for (int r=0; r<rows; r++)
    delete [] m[r];
  delete [] m;
}

/* internal helper function which removes unprintable characters like carriage returns and newlines from strings */
void filter (char *line) {
  while (*line) {
    if (!isprint(*line))
     *line = '\0';
    line++;
  }
}

/* loads a Gogen board from a file */
char **load_board(const char *filename) {
  char **board = allocate_2D_array(5, 6);
  ifstream input(filename);
  assert(input);
  char buffer[512];
  int lines = 0;
  input.getline(buffer, 512);
  while (input && lines < HEIGHT) {
    filter(buffer);
    if (strlen(buffer) != WIDTH)
      cout << "WARNING bad input = [" << buffer << "]" << endl;
    assert(strlen(buffer) == WIDTH);
    strcpy(board[lines], buffer);
    input.getline(buffer, 512);
    lines++;
  }
  input.close();
  return board;
}

/* saves a Gogen board to a file */
bool save_board(char **board, const char *filename) {
  ofstream out(filename);
  if (!out)
    return false;
  for (int r=0; r<HEIGHT; r++) {
    for (int c=0; c<WIDTH; c++) {
      out << board[r][c];
    }
    out << endl;
  }
  bool result = out.good();
  out.close();
  return result;
}

/* internal helper function for counting number of words in a file */
int count_words(const char *filename) {
  char word[512];
  int count = 0;
  ifstream in(filename);
  while (in >> word)
    count++;
  in.close();
  return count;
}

/* loads a word list from a file into a NULL-terminated array of char *'s */
char **load_words(const char *filename) {
  int count = count_words(filename);
  ifstream in(filename);
  assert(in);
  int n=0;
  char **buffer = new char *[count+1]; // +1 because we NULL terminate
  char word[512];
  for (; (in >> word) && n<count; n++) {
    buffer[n] = new char[strlen(word) + 1];
    strcpy(buffer[n], word);
  }
  buffer[n] = NULL;
  in.close();
  return buffer;
}

/* prints a Gogen board in appropriate format */
void print_board(char **board) {
  for (int r=0; r<HEIGHT; r++) {
    for (int c=0; c<WIDTH; c++) {
      cout << "[" << board[r][c] << "]";
      if (c < WIDTH-1)
	cout << "--";
    }
    cout <<endl;
    if (r < HEIGHT-1) {
      cout << " | \\/ | \\/ | \\/ | \\/ |" << endl;
      cout << " | /\\ | /\\ | /\\ | /\\ |" << endl;
    }
  }
}

/* prints a NULL-terminated list of words */
void print_words(char **words) {
  for (int n=0; words[n]; n++)
    cout << words[n] << endl;
}

/* frees up the memory allocated in load_board(...) */
void delete_board(char **board) {
  deallocate_2D_array(board, HEIGHT);
}

/* frees up the memory allocated in load_words(...) */
void delete_words(char **words) {
  int count = 0;
  for (; words[count]; count++);
  deallocate_2D_array(words, count);
}

/* add your own function definitions here */

//row and col are 0-indexed, return the position of the first occurrence of character ch
//if not found, they are set to -1 and function returns false

bool get_position(char **board, char ch, int& row, int& column) {
  for (int r=0; r<HEIGHT; r++) {
    for (int c=0; c<WIDTH; c++) {
      if (board[r][c] == ch) {
        row = r;
        column = c;
        return true;
      }
    }
  }
  row = -1;
  column = -1;
  return false;
}

//returns true if board represents a valid solution to the Gogen Puzzle
//a board is complete if: 1) it contains all letters A-Y only once
//2) for each word, the position of the next letter is within 1 space of the
// position of the previous letter  (use get_position function)

bool valid_solution(char **board, char** words) {

  //check that all letters are present
  int row =-1;
  int column =-1;
  for (char ch = 'A'; ch <= 'Y'; ch++) {
    if (!get_position(board, ch, row, column)) {
      return false; //missing a letter
    }
  }

  //check that all letters in the words are next to each other
  //i.e. we have run out of pointers

  int current_row = -1;
  int current_column = -1;


  for (int count = 0; words[count] != '\0'; count++) {
    int inside_count = 0;
    int previous_row, previous_column;
    get_position(board, words[count][inside_count], previous_row, previous_column);
    while (words[count][inside_count] != '\0') {
      get_position(board, words[count][inside_count], current_row, current_column);
      if (abs(current_row - previous_row) > 1 || abs(current_column - previous_column) > 1) {
        return false; //can't be more than 1 square away from each work
      }
      previous_row = current_row;
      previous_column = current_column;
      inside_count++;
    }
  }

  return true;
}

//mutually update board nad a mask, for letter ch
//Case 1) if ch is found in the board at position (r, c) then set every entry in mask
// to be false, except (r,c) which is true and return
//Case 2) Ch not found, then For every cell in the board that is marked with a letter (that is not ch),
//set the corresponding element in mask to false
//Case 3) If there is one and only one cell with the value true in mask, then
// set teh corresponding cell in the baord to ch

void update(char **board, char ch, Mask& mask) {

  //case 1)
  int row, column;
  if (get_position(board, ch, row, column)) {
    //then we have found ch, so need to set r & c in mask as the only true value
    mask.set_all(false); //set everything to false
    mask[row][column] = true; //set the position where ch was found to true
    return;
  }

  //case 2) ch not found <-- use isalpha
  for (int r=0; r<HEIGHT; r++) {
    for (int c=0; c<WIDTH; c++) {
      if (isalpha(board[r][c])) {
        mask[r][c] = false;
      }
    }
  }

  //case 3) check if only one true value left in mask and if so update
  // corresponding value in board with ch
  if (mask.count() == 1) {
    int true_row, true_column;
    mask.get_position(true, true_row, true_column);
    if (true_row == -1 || true_column == -1) {
      cout << "ERROR" << endl;
    }
    else {
      board[true_row][true_column] = ch;
    }
  }
}

//generate 1-neighbourhoods of masks 1 and 2
//intersect mask one with the 1-neighbourhood of mask 2
//intersect mask two with the 1-neighbourhood of mask 1

void neighbourhood_intersect(Mask& one, Mask& two) {
  Mask one_nbr = one.neighbourhood();
  Mask two_nbr = two.neighbourhood();

  //intersect one with 2's one neighbourhood
  one.intersect_with(two_nbr);

  //intersect two with 1's one neighbourhood
  two.intersect_with(one_nbr);
}

//returns true if board can be solved, with board containing the completed board
//returns false otherwise

//approach:
//Step 1) Create an array of 25 masks (one per letter 'A' to 'Y'), use update
// () to initialise them

//Step 2: Use adjacent letters in each word with the neighbourhood_intersect
// and update functions, to refine the masks of free letters

//Step 3: If not complete, recursively investigate the remaining options

bool solve_board(char **board, char **words) {
  //Step 1) Create an array of 25 masks (one per letter 'A' to 'Y'), use update
  // () to initialise them

  Mask mask_array[25];
  int count = 0;
  for (char ch = 'A'; ch <= 'Y'; ch++) {
    update(board, ch, mask_array[count]);
    count++;
  }
  //int recursion_limit = 0;

  if (iterate_words(board, words, mask_array)) {
    return true;
  }
  else {
    return recursive_investigate(board, words, mask_array);
  }
}


/* MY ITERATE WORDS VERSION
//this continues to iterate recursively until either, a valid solution is found,
//in which case we return true
//or there are no changes between iterations, in which case we return false
bool iterate_words(char **board, char **words, Mask *mask_array, int&
  recursion_limit) {
  //Step 2: Use adjacent letters in each word with the neighbourhood_intersect
  // and update functions, to refine the masks of free letters
  bool change_flag = false;
  for (int count = 0; words[count] != '\0'; count++) {
    int inside_count = 0;
    char previous_letter = words[count][inside_count];
    char current_letter;
    inside_count++;
    while (words[count][inside_count] != '\0') {
      current_letter = words[count][inside_count];
      int current_letter_index = static_cast<int>(current_letter - 'A');
      int previous_letter_index = static_cast<int>(previous_letter - 'A');
      if (current_letter_index > 24 || previous_letter_index > 24) {
        cout << "WARNING" << endl;
      }


      //create copies of the original masks
      Mask copy_previous_mask = mask_array[previous_letter_index];
      Mask copy_current_mask = mask_array[current_letter_index];
      int copy_previous_mask_true_count = copy_previous_mask.count();
      int copy_current_mask_true_count = copy_current_mask.count();

      //do the neighbourhood-intersect
      neighbourhood_intersect(mask_array[current_letter_index],
      mask_array[previous_letter_index]);

      //see if anything has changed, and flag if it has
      int new_previous_mask_true_count = mask_array[previous_letter_index].count();
      int new_current_mask_true_count = mask_array[current_letter_index].count();

      if (new_previous_mask_true_count != copy_previous_mask_true_count) {
        change_flag = true;
      }
      else if (new_current_mask_true_count != copy_current_mask_true_count) {
        change_flag = true;
      }

      //update board for both new letters if now fixed
      update(board, previous_letter, mask_array[previous_letter_index]);
      update(board, current_letter, mask_array[current_letter_index]);
      previous_letter = current_letter;
      inside_count++;
    }
  }

  if (valid_solution(board, words)) {
    return true;
  }
  else if (recursion_limit > 5000) {
    return false;
  }
  else if (change_flag) {
    recursion_limit++;
    return iterate_words(board, words, mask_array, recursion_limit);
  }
  else {
    return false;
  }
}

*/

//ChatGPT iterate words
bool iterate_words(char **board, char **words, Mask *mask_array) {
    bool change_flag = true; // Tracks whether changes occurred in an iteration
    int no_change_count = 0; // Tracks consecutive iterations without changes

    while (change_flag) {
        change_flag = false;

        for (int count = 0; words[count] != '\0'; count++) {
            int inside_count = 0;
            char previous_letter = words[count][inside_count];
            char current_letter;
            inside_count++;

            while (words[count][inside_count] != '\0') {
                current_letter = words[count][inside_count];
                int current_letter_index = static_cast<int>(current_letter - 'A');
                int previous_letter_index = static_cast<int>(previous_letter - 'A');

                if (current_letter_index > 24 || previous_letter_index > 24) {
                    cout << "WARNING: Invalid letter index." << endl;
                }

                // Save mask states before applying changes
                Mask copy_previous_mask = mask_array[previous_letter_index];
                Mask copy_current_mask = mask_array[current_letter_index];

                // Perform neighbourhood-intersect
                neighbourhood_intersect(mask_array[current_letter_index], mask_array[previous_letter_index]);

                // Check if masks changed
                if (mask_array[previous_letter_index].count() != copy_previous_mask.count() ||
                    mask_array[current_letter_index].count() != copy_current_mask.count()) {
                    change_flag = true;
                }

                // Update board if a letter is fixed
                update(board, previous_letter, mask_array[previous_letter_index]);
                update(board, current_letter, mask_array[current_letter_index]);

                // Early conflict detection: If any mask has no valid positions, stop
                if (mask_array[previous_letter_index].count() == 0 || mask_array[current_letter_index].count() == 0) {
                    return false;
                }

                previous_letter = current_letter;
                inside_count++;
            }
        }

        // Check if no changes occurred for multiple iterations
        if (!change_flag) {
            no_change_count++;
        } else {
            no_change_count = 0; // Reset if changes occurred
        }

        // Stop if no changes for several iterations
        if (no_change_count >= 5) {
            break;
        }
    }

    // Validate solution at the end
    return valid_solution(board, words);
}


/* MY VERSION OF RECURSIVE INVESTIGATE

//step 1) pick a letter that isn't fixed
//step 2) put it in a gap that is free, and update its mask
//step 3) call iterate words... see if it returns a valid solution (if yes, return true)
//step 4) if no, try it in the next free space
//step 5) if no free space for the same letter leads to anything try next
// free letter until run out
bool recursive_investigate(char **board, char** words, Mask* mask_array) {

  //we have 25 masks, so once we get past this point we know false and no solution
  for (int count = 0; count < 25; count++) {
    //only care about free letters
    if (mask_array[count].count() > 1) {
      for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
          //find a free space
          if (!isalpha(board[r][c])) {

            //save the previous state of the mask_array
            Mask* mask_array_copy = new Mask[25];

            //save previous state of the board
            char** board_copy = allocate_2D_array(HEIGHT, WIDTH);
            for (int a = 0; a < HEIGHT; a++) {
              for (int b = 0; b < WIDTH; b++) {
                board_copy[a][b] = board[a][b];
              }
            }


            for (int i = 0; i < 25; i++) {
              mask_array_copy[i] = mask_array[i];
            }

            //insert mask letter onto free space on board
            char ch = static_cast<char>('A' + count);
            board[r][c] = ch;
            //update the appropriate mask
            update(board, ch, mask_array[count]);
            //try iterating through with this update and seeing if it leads to
            //a solution
            //int recursion_limit = 0;
            if (iterate_words(board, words, mask_array)) {
              return true;
            }
            //else undo the moves entirely, by resetting board and mask array back to its previous state

            for (int a = 0; a < HEIGHT; a++) {
              for (int b = 0; b < WIDTH; b++) {
                board[a][b] = board_copy[a][b];
              }
            }

            for (int i = 0; i < 25; i++) {
              mask_array[i] = mask_array_copy[i];
            }

            delete[] mask_array_copy;
            deallocate_2D_array(board_copy, HEIGHT);

            //try again for next free space
          }
        }
      }
    }
  }
  return false;
}

*/

//CHATGPT Version
bool recursive_investigate(char **board, char **words, Mask *mask_array) {
    // Find the letter with the smallest number of possible positions
    int most_constrained_index = -1;
    int min_count = INT_MAX;

    for (int i = 0; i < 25; i++) {
        int count = mask_array[i].count();
        if (count > 1 && count < min_count) { // Skip fixed/unsolvable letters
            most_constrained_index = i;
            min_count = count;
        }
    }
    // If no constrained letters are left, the board is unsolvable
    if (most_constrained_index == -1) {
        cout << "UNSOLVABLE" << endl;
        return false;
    }

    char letter = static_cast<char>('A' + most_constrained_index);

    // Iterate over possible positions for the most constrained letter
    for (int r = 0; r < HEIGHT; r++) {
        for (int c = 0; c < WIDTH; c++) {
            if (!isalpha(board[r][c]) && mask_array[most_constrained_index].get_element(r, c)) {
                // Save the state of the board and masks
                char **board_copy = allocate_2D_array(HEIGHT, WIDTH);
                for (int i = 0; i < HEIGHT; i++) {
                    for (int j = 0; j < WIDTH; j++) {
                        board_copy[i][j] = board[i][j];
                    }
                }

                Mask mask_copy[25];
                for (int i = 0; i < 25; i++) {
                    mask_copy[i] = mask_array[i];
                }

                // Place the letter and update its mask
                board[r][c] = letter;
                update(board, letter, mask_array[most_constrained_index]);

                // Try to solve recursively and/or iteratively
                if (iterate_words(board, words, mask_array) || recursive_investigate(board, words, mask_array)) {
                    deallocate_2D_array(board_copy, HEIGHT);
                    return true;
                }

                // Restore the board and masks on failure
                for (int i = 0; i < HEIGHT; i++) {
                    for (int j = 0; j < WIDTH; j++) {
                        board[i][j] = board_copy[i][j];
                    }
                }

                for (int i = 0; i < 25; i++) {
                    mask_array[i] = mask_copy[i];
                }

                deallocate_2D_array(board_copy, HEIGHT);
            }
        }
    }

    return false; // No valid placements found
}