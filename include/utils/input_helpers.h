#ifndef INPUT_HELPERS_H
#define INPUT_HELPERS_H

#include <string>
using namespace std;

// Reads an entire line from input and trims leading/trailing whitespace
string readLineTrim();

// Prompts the user until a non-empty line is entered
string readNonEmptyLine(const string &prompt);

// Prompts the user to enter a double value; optionally allows negative values
double readDouble(const string &prompt, bool allowNegative = false);

// Prompts the user to enter an integer value; optionally allows negative values
int readInt(const string &prompt, bool allowNegative = false);

// Checks if the given date string is in a valid format (e.g., DD/MM/YYYY)
bool isValidDateFormat(const string &date);

#endif 
