#ifndef UPLOADER_SERVICE_H
#define UPLOADER_SERVICE_H
#include <string>
using namespace std;

// Adds a new scholarship entry under the given uploader's account
void uploaderAddScholarship(const string &uploaderID);

// Updates an existing scholarship uploaded by the given uploader
void uploaderUpdateScholarship(const string &uploaderID);

// Deletes a scholarship entry uploaded by the given uploader
void uploaderDeleteScholarship(const string &uploaderID);

// Displays all scholarships uploaded by the given uploader
void uploaderShowAll(const string &uploaderID);

// Handles the main menu loop for uploader operations (add, update, delete, view)
void uploaderMenuLoop(const string &uploaderID);

#endif 
