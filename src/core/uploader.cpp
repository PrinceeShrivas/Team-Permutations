#include "core/uploader.h"
#include "utils/input_helpers.h"
#include "utils/string_utils.h"
#include <bits/stdc++.h>
using namespace std;

unordered_map<string, Uploader> uploaders; // Map of all uploaders

Uploader::Uploader() : head(nullptr) {} // Default constructor
Uploader::Uploader(const string &pw) : password(pw), head(nullptr) {} // Init with password

// Create a new uploader
bool createUploader(const string &userID)
{
    string uid = toLower(userID);   // Convert user ID to lowercase for case-insensitive handling
    if (uploaders.find(uid) != uploaders.end()) // Check if user already exists
    {
        cout << "User already exists.\n";
        return false;
    }
    string pw = readNonEmptyLine("Set password for new user: ");
    uploaders[uid] = Uploader(pw);
    cout << "Uploader '" << uid << "' created.\n";
    return true;
}

// Login an uploader
bool loginUploader(const string &userID)
{
    string uid = toLower(userID); // Normalize user ID
    auto it = uploaders.find(uid); // Search for uploader in map
    if (it == uploaders.end())
    {
        cout << "No such user found.\n";
        return false;
    }
    string pw = readNonEmptyLine("Enter password: ");
    if (pw == it->second.password) // Check if password matches
    {
        cout << "Login successful.\n";
        return true;
    }
    cout << "Incorrect password.\n";
    return false;
}

// Add scholarship ID to uploader list
void addToUploaderList(const string &uploaderID, int scholarshipID)
{
    auto it = uploaders.find(uploaderID);
    if (it == uploaders.end()) return;
    IDListNode *n = new IDListNode(scholarshipID);
    n->next = it->second.head;
    it->second.head = n;
}

// Remove scholarship ID from uploader list
void removeFromUploaderList(const string &uploaderID, int scholarshipID)
{
    auto it = uploaders.find(uploaderID); // Find uploader in map
    if (it == uploaders.end()) return; // If uploader not found, exit
    IDListNode *cur = it->second.head;
    IDListNode *prev = nullptr;
    while (cur)
    {
        if (cur->scholarshipID == scholarshipID)
        {
            if (prev) prev->next = cur->next;
            else it->second.head = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

// Free memory for all uploader lists
void cleanupUploaders()
{
    for (auto &p : uploaders)
    {
        IDListNode *cur = p.second.head;
        while (cur)
        {
            IDListNode *nx = cur->next;
            delete cur;
            cur = nx;
        }
        p.second.head = nullptr;
    }
}
