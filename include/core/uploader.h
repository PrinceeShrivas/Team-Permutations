#ifndef UPLOADER_H
#define UPLOADER_H

#include "core/bst.h"
#include <string>
#include <unordered_map>
using namespace std;

// Info of each uploader (user who posts scholarships)
struct Uploader {
    string password;
    IDListNode *head; // linked list of scholarship IDs they uploaded
    Uploader();
    Uploader(const string &pw);
};

// Stores all uploaders mapped by their ID
extern unordered_map<string, Uploader> uploaders;

// Uploader operations
bool createUploader(const string &userID);
bool loginUploader(const string &userID);
void addToUploaderList(const string &uploaderID, int scholarshipID);
void removeFromUploaderList(const string &uploaderID, int scholarshipID);

// Free memory
void cleanupUploaders();

#endif
