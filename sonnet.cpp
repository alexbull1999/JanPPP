//
// Created by Alex Bull on 31/12/2024.
//

#include <iostream>
#include <cstring>
#include <cctype>
#include <cassert>
#include <map>
#include <string>
#include <fstream>
#include <string>

using namespace std;

#include "sonnet.h"

/* PRE-SUPPLIED HELPER FUNCTIONS START HERE */

/* NOTE: It is much more important to understand the interface to and
   the "black-box" operation of these functions (in terms of inputs and
   outputs) than it is to understand the details of their inner working. */

/* get_word(...) retrieves a word from the input string input_line
   based on its word number. If the word number is valid, the function
   places an uppercase version of the word in the output parameter
   output_word, and the function returns true. Otherwise the function
   returns false. */

bool get_word(const char *input_line, int word_number, char *output_word) {
  char *output_start = output_word;
  int words = 0;

  if (word_number < 1) {
    *output_word = '\0';
    return false;
  }

  do {
    while (*input_line && !isalnum(*input_line))
      input_line++;

    if (*input_line == '\0')
      break;

    output_word = output_start;
    while (*input_line && (isalnum(*input_line) || *input_line=='\'')) {
      *output_word = toupper(*input_line);
      output_word++;
      input_line++;
    }
    *output_word = '\0';

    if (++words == word_number)
      return true;

  } while (*input_line);

  *output_start = '\0';
  return false;
}

/* char rhyming_letter(const char *ending) generates the rhyme scheme
   letter (starting with 'a') that corresponds to a given line ending
   (specified as the parameter). The function remembers its state
   between calls using an internal lookup table, such that subsequents
   calls with different endings will generate new letters.  The state
   can be reset (e.g. to start issuing rhyme scheme letters for a new
   poem) by calling rhyming_letter(RESET). */

char rhyming_letter(const char *ending) {

  // the next rhyming letter to be issued (persists between calls)
  static char next = 'a';
  // the table which maps endings to letters (persists between calls)
  static map<string, char> lookup;

  // providing a way to reset the table between poems
  if (ending == RESET) {
    lookup.clear();
    next = 'a';
    return '\0';
  }

  string end(ending);

  // if the ending doesn't exist, add it, and issue a new letter
  if (lookup.count(end) == 0) {
    lookup[end]=next;
    assert(next <= 'z');
    return next++;
  }

  // otherwise return the letter corresponding to the existing ending
  return lookup[end];
}

/* START WRITING YOUR FUNCTION BODIES HERE */

int count_words(const char *line) {
  int num_words = 0;
  bool space = true;
  int count = 0;

  while (line[count] != '\0') {
    //if a alphabetical character is found & space true, increment word by 1
    if (isalpha(line[count]) && space == true) {
      space = false;
      num_words++;
    }
    //only change space back to false if a space is found
    else if (isspace(line[count]) && space == false) {
      space = true;
    }
    count++;
  }
  return num_words;
}


//bool function, if word found in dictionary, returns the phonetic ending in
// output param
//phonetic ending is the last syllable containing a vowel adn any remaining syllables
//if not found return false

//STEP 1) ifstream connection to dictionary.txt
//STEP 2) locate word -- false if cannot be found (i.e. eof)
//STEP 3) find phonetic ending
bool find_phonetic_ending(const char* word, char* phonetic_ending) {

  //STEP 1) ifstream connection to dictionary.txt

  ifstream dictionary;
  dictionary.open("dictionary.txt");
  if (!dictionary.is_open() || dictionary.fail()) {
    cout << "Unable to open file" << endl;
  }


  //STEP 2) locate word -- false if cannot be found (i.e. eof)
  if (dictionary.is_open()) {

    //iterate through each line until space reached...
    //then we keep going until \n reached...

    char dict_word[512];
    while (dictionary.peek() != EOF) {
      char ch;
      dictionary.get(ch);


      int count = 0;
      while (!isspace(ch)) {
        dict_word[count] = ch;
        dictionary.get(ch);
        count++;
      }
      dict_word[count] = '\0';



      //CHECK IF WORD IS SAME AS TARGET WORD
      if (!strcmp(word, dict_word)) {

        //FIND THE PHONETIC ENDING
        string phonemes = "";
        while (ch != '\n' && ch != EOF) {
          phonemes += ch;
          ch = dictionary.get();
        }
        phonemes += '\0';

        int last_a = phonemes.find_last_of('A');
        int last_e = phonemes.find_last_of('E');
        int last_i = phonemes.find_last_of('I');
        int last_o = phonemes.find_last_of('O');
        int last_u = phonemes.find_last_of('U');

        int max_vowel_index = largest_of(last_a, last_e, last_i, last_o, last_u);

        int loop_count = max_vowel_index;
        int insert_count = 0;

        while (phonemes[loop_count] != '\0') {
          if (isspace(phonemes[loop_count])) {
            loop_count++;
          }
          else {
            phonetic_ending[insert_count] = phonemes[loop_count];
            insert_count++;
            loop_count++;
          }
        }
        phonetic_ending[insert_count] = '\0';

        dictionary.close();
        return true;
      }

      //reset
      dict_word[0] = '\0';

      while (ch != '\n' && dictionary.peek() != EOF) {
        dictionary.get(ch);
      }
      //on next iteration we should be getting first letter of new line
    }
  }

  dictionary.close();
  return false;
}

int largest_of(int last_a, int last_e, int last_i, int last_o, int last_u) {
  int largest = 0;
  if (last_a > largest) {
    largest = last_a;
  }
  if (last_e > largest) {
    largest = last_e;
  }
  if (last_i > largest) {
    largest = last_i;
  }
  if (last_o > largest) {
    largest = last_o;
  }
  if (last_u > largest) {
    largest = last_u;
  }
  return largest;
}


//if file cannot be found return false
//else return true; with rhyming scheme inputted into output param scheme

//STEP0) Reset rhyming letter function

//STEP1) Try to open file, if cannot return false

//STEP2) USE get_word function to find the last word of each line in the file

//STEP3) Generate the phonetic ending using phonetic ending function

//STEP4) Generate the rhyme scheme using rhyming letter function

//STEP5) Add rhyme scheme letter to scheme output param.. continue until EOF

bool find_rhyme_scheme(const char* filename, char* scheme) {

  //STEP0) Reset rhyming letter function
  rhyming_letter(RESET);

  //STEP1) Try to open file, if cannot return false
  ifstream input;
  input.open(filename);
  if (!input.is_open() || input.fail()) {
    cout << "Unable to open file" << endl;
    return false;
  }

  //STEP2) USE get_word function to find the last word of each line in the file
  char input_line[512];
  char ch = ' ';
  int rhyme_scheme_count = 0;


  while (input.get() && input.peek() != EOF) {
    int count = 0;
    input.get(ch);
    while (ch != '\n' && ch != EOF) {
      input_line[count] = ch;
      input.get(ch);
      count++;
    }
    input_line[count] = '\0';

    //USE get_word function to find the last word of each line in the file
    int num_words;
    num_words = count_words(input_line);
    char output_word[512];

    get_word(input_line, num_words, output_word);

    //STEP3) Generate the phonetic ending using phonetic ending function
    char phonetic_ending[512];
    find_phonetic_ending(output_word, phonetic_ending);


    //STEP4) Generate the rhyme scheme using rhyming letter function
    char rhyme_letter;
    rhyme_letter = rhyming_letter(phonetic_ending);
    scheme[rhyme_scheme_count] = rhyme_letter;
    rhyme_scheme_count++;
  }
  scheme[rhyme_scheme_count] = '\0';

  input.close();

  return true;
}

//identify a sonnet
//if rhymescheme is ababcdcdefefgg shakespearean
//if rhymescheme is abbaabbacdcdcd petrarchan
//if rhymeschem is ababbcbccdcdee spenserian
//otherwise unknown

char* identify_sonnet(const char* filename) {

  char Shakespeare[15];
  find_rhyme_scheme("shakespeare.txt", Shakespeare);
  char Petrarch[15];
  find_rhyme_scheme("petrarch.txt", Petrarch);
  char Spenser[15];
  find_rhyme_scheme("spenser.txt", Spenser);

  char scheme[512];
  if (!find_rhyme_scheme(filename, scheme)) {
    cout << "Error - Unable to identify scheme" << endl;
  }

  if (!strcmp(scheme, Shakespeare)) {
    return "Shakespearean";
  }
  if (!strcmp(scheme, Spenser)) {
    return "Spenserian";
  }
  if (!strcmp(scheme, Petrarch)) {
    return "Petrarchan";
  }
  return "Unknown";
}

