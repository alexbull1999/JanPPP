//
// Created by Alex Bull on 29/12/2024.
//

#include <iostream>
#include <openssl/sha.h>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <fstream>
#include "stamp.h"
#include <cctype>
#include <string>

using namespace std;

/* You are pre-supplied with the functions below. Add your own
   function definitions to the end of this file. */

// helper function for internal use only
// transforms raw binary hash value into human-friendly hexademical form
void convert_hash(const unsigned char *str, char *output, int hash_length) {
    char append[16];
    strcpy (output, "");
    for (int n=0; n<hash_length; n++) {
        sprintf(append,"%02x",str[n]);
        strcat(output, append);
    }
}

// pre-supplied helper function
// generates the SHA1 hash of input string text into output parameter digest
// ********************** IMPORTANT **************************
// ---> remember to include -lcrypto in your linking step <---
// ---> so that the definition of the function SHA1 is    <---
// ---> included in your program                         <---
// ***********************************************************
void text_to_SHA1_digest(const char *text, char *digest) {
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1( (const unsigned char *) text, strlen(text), hash);
    convert_hash(hash, digest, SHA_DIGEST_LENGTH);
}

/* add your function definitions here */

int leading_zeros(const char* digest) {
    int leading_zeros = 0;
    int position = 0;

    //check that it is a valid hexadecimal string
    while (digest[position] != '\0') {
        if (isxdigit(digest[position])) {
            position++;
        }
        else {
            return -1;
        }
    }

    position = 0;
    //count leading zeros
    while (digest[position] == '0' && digest[position] != '\0') {
        leading_zeros++;
        position++;
    }
    return leading_zeros;
}

//if file cannot be opened, function returns false, with digest set to error
//else return true, with digest set to the digest of the file contents (using text_to_SHA1_digest)
bool file_to_SHA1_digest(const char* filename, char* digest) {
    ifstream input;
    input.open(filename);
    if (!input.is_open() || input.fail()) {
        digest = "Error";
        return false;
    }

    char* text = new char [10000];
    // <-- might need to revise this assumption
    int position = 0;
    while (input.peek() != EOF && input.good()) {
        char ch;
        input.get(ch);
        *(text + position) = ch;
        position++;
    }
    input.close();
    *(text + position) = '\0';

    //we now have the contents stored in text
    text_to_SHA1_digest(text, digest);
    delete[] text;
    return true;
}

//if file cannot be read or valid counter not found after 10,000,000 false
//else true, header in form <recipient email address>:<SHA1 digest of message
// body>:<counter>
//need to calculate SHA1 digest of header, and have 5 leading zeros



bool make_header(const char* recipient, const char* filename, char* header) {
    char email[100];
    strcpy(email, recipient);
    char body_digest[41]; //40 hexadecimal digits
    if (!file_to_SHA1_digest(filename,body_digest)) {
        return false;
    }
    char total_header[150];
    total_header[0] = '\0';
    strcat(total_header, email);
    strcat(total_header, ":");
    strcat(total_header, body_digest);
    strcat(total_header, ":");

    //now we need to initialise a counter....and see if we can find leading zeros
    int counter = 0;
    while (counter <= 10000000) {
        char header_digest[41];
        char digits[9];
        number_to_char(counter, digits);
        strcat(total_header, digits);
        text_to_SHA1_digest(total_header, header_digest);
        if (leading_zeros(header_digest) >= 5) {
            strcpy(header, total_header);
            return true;
        }
        else {
            counter++;
            char* last_colon = strrchr(total_header, ':');
            *(last_colon + 1) = '\0';
            header_digest[0] = '\0';
            digits[0] = '\0';
        }
    }
}

void number_to_char(int number, char* digits) {
    string conversion;
    conversion = to_string(number);
    int position = 0;
    while (conversion[position] != '\0') {
        digits[position] = conversion[position];
        position++;
    }
    digits[position] = '\0';
}


/*
Confirm that the header is in the correct format (i.e. three fields separated by ’:’).
Check the recipient mentioned in the first field of the header matches the expected recipient.
Check that the SHA1 digest of the message body given in the header matches the actual
SHA1 digest of the received message.
Check that the SHA1 digest of the header is an acceptable header.
 */
MessageStatus check_header(const char* email_address, const char* header,
    const char* filename) {

    //check 1 header in correct format
    int position = 0;
    int colon_count = 0;
    while (header[position] != '\0') {
        if (header[position] == ':') {
            colon_count++;
        }
        position++;
    }
    if (colon_count != 2) {
        return MessageStatus::INVALID_HEADER;
    }


    //check 2, confirm recipient matches expected
    const char* first_colon = strrchr(header, ':');
    char header_email[100];
    int counter = 0;
    while (*(header + counter) != *first_colon) {
        header_email[counter] = *(header + counter);
        counter++;
    }
    header_email[counter] = '\0';
    if (strcmp(header_email, email_address) != 0) {
        return MessageStatus::WRONG_RECIPIENT;
    }


    //check 3 - SHA1 digest of the message body given in the header matches the actual SHA1 digest of the received message
    char actual_body_digest[41];
    if (!file_to_SHA1_digest(filename, actual_body_digest)) {
        cout << "COULDN'T OPEN FILE\n";
    }

    char header_body_digest[41];
    header_body_digest[0] = '\0';
    int count = 0;
    while (header[count] != ':') {
        count++;
    }
    count++;
    int new_count = 0;
    while (isxdigit(header[count])) {
        header_body_digest[new_count] = header[count];
        count++;
        new_count++;
    }
    header_body_digest[new_count] = '\0';
    if (strcmp(header_body_digest, actual_body_digest) != 0) {
        return MessageStatus::INVALID_MESSAGE_DIGEST;
    }

    char header_digest[41];
    text_to_SHA1_digest(header, header_digest);
    //Check that the SHA1 digest of the header is an acceptable header.
    if (leading_zeros(header_digest) < 5) {
        return MessageStatus::INVALID_HEADER;
    }

    return MessageStatus::VALID_EMAIL;
}

