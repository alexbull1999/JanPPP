//
// Created by Alex Bull on 24/12/2024.
//

#include <iostream>
#include "playfair.h"
#include <cctype>

using namespace std;

//copy digits / characters, but convert chars to uppercase
//strip whitespace/punct
//if odd number of letters, add an X onto the end
void prepare(char const* input, char* output) {
    int inputcount = 0;
    int outputcount = 0;
    while (input[inputcount] != '\0') {
        //if a character
        if (isalpha(input[inputcount])) {
            output[outputcount] = toupper(input[inputcount]);
            inputcount++;
            outputcount++;
        }
        //if digit carry across
        else if (isdigit(input[inputcount])) {
            output[outputcount] = input[inputcount];
            outputcount++;
            inputcount++;
        }
        else {
            inputcount++;
        }
    }
    //check if odd or even number based on output count
    if (outputcount % 2 != 0) {
        output[outputcount] = 'X';
    }
}


//Takes the codeword and creates the 6x6 square
//codeword only has upper case letters or digits
//first rows of square are filled by characters in codeword(but no repeats)
//then by remaining letters/digits in lexical order
void grid(char const* codeword, char square[6][6]) {
    char start_letter = 'A';
    char start_digit = '0';
    for (int row = 0, letter_count = 0; row < 6; row++) {
        for (int col = 0; col < 6; col++) {
            if (codeword[letter_count] != '\0') {
                if (!occurs_before(codeword, codeword[letter_count],
                letter_count)) {
                    square[row][col] = codeword[letter_count];
                    letter_count++;
                }
                else {
                    letter_count++;
                    col -= 1;
                }
            }
            else {
                if (start_letter <= 'Z') {
                    if (!occurs_before(codeword, start_letter, letter_count)) {
                        square[row][col] = start_letter;
                        start_letter++;
                    }
                    else {
                        col -= 1;
                        start_letter++;
                    }
                }
                else {
                    if (start_digit <= '9') {
                        if (!occurs_before(codeword, start_digit, letter_count)) {
                            square[row][col] = start_digit;
                            start_digit++;
                        }
                        else {
                            col -= 1;
                            start_digit++;
                        }
                    }
                }
            }
        }
    }
}


bool occurs_before(const char str[], char letter, int pos) {
    for (int i = 0; i < pos; i++) {
        if (letter == str[i]) {
            return true;
        }
    }
    return false;
}


//inchar1 and inchar2 are two character input parameters
//outchar1 and outchar2 are two character output (reference) params
//outchar1 = character in square, at intersect of row of inchar1, col of inchar2
//outchar2 = character in square, at intersect of col of inchar1, row of inchar2
void bigram(char square[6][6], char inchar1, char inchar2, char& outchar1, char& outchar2) {
    //find row and col of inchar1 and inchar2
    int inchar1_row;
    int inchar1_col;
    int inchar2_row;
    int inchar2_col;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            if (square[i][j] == inchar1) {
                inchar1_row = i;
                inchar1_col = j;
            }
            if (square[i][j] == inchar2) {
                inchar2_row = i;
                inchar2_col = j;
            }
        }
    }
    //outchar1 is intersect of inchar1_row and inchar2_col
    outchar1 = square[inchar1_row][inchar2_col];
    outchar2 = square[inchar2_row][inchar1_col];
}

//needs to be recursive
//encoded should be a string of same length as prepared
//if *prepared == '\0' return
//else bigram(square, *prepared, *(prepared+1), *encoded, *(encoded+1)
//  prepared += 2; encoded += 2;
void encode(char square[6][6], char const* prepared, char* encoded) {
    if (*prepared == '\0') {
        *encoded = '\0';
        return;
    }
    else {
        bigram(square, *prepared, *(prepared+1), *encoded, *(encoded+1));
        prepared += 2;
        encoded += 2;
        return encode(square, prepared, encoded);
    }
}

void decode(char square[6][6], char const* encoded, char* decoded) {
    if (*encoded == '\0') {
        *decoded = '\0';
        return;
    }
    else {
        bigram(square, *encoded, *(encoded+1), *decoded, *(decoded+1));
        encoded += 2;
        decoded += 2;
        return decode(square, encoded, decoded);
    }
}



