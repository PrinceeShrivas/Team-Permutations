#include "utils/string_utils.h"
#include <bits/stdc++.h>
using namespace std;

// Convert a string to lowercase
string toLower(const string &s)
{
    string r = s;
    for (char &c : r)
        c = tolower(c);
    return r;
}