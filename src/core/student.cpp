#include "core/student.h"
#include "utils/input_helpers.h"
#include "utils/string_utils.h"
#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

// Global data stores
unordered_map<string, Student> students;        // studentID → Student
unordered_map<string, string> studentPasswords; // studentID → password
vector<SponsorshipLink> sponsorships;           // list of sponsorships

// Student constructor
Student::Student(const string &id, const string &n, const string &em,
                 double g, const string &st, const string &deg,
                 const string &about, double income, bool seeking)
    : studentID(id), name(n), email(em), gpa(g), state(st),
      degree(deg), aboutMe(about), annualIncome(income),
      seekingSponsorship(seeking) {}

// SponsorshipLink constructor
SponsorshipLink::SponsorshipLink(const string &uid, const string &sid,
                                 const string &msg, const string &dt)
    : uploaderID(uid), studentID(sid), message(msg), date(dt) {}

// Create a new student profile
bool createStudent(const string &studentID)
{
    string sid = toLower(studentID);
    if (students.find(sid) != students.end()) // prevent duplicates
    {
        cout << "Student already exists.\n";
        return false;
    }

    // Collect basic details
    string password = readNonEmptyLine("Set password: ");
    string name = readNonEmptyLine("Full Name: ");
    string email = readNonEmptyLine("Email: ");
    double gpa = readDouble("GPA: ");
    string state = readNonEmptyLine("State: ");
    string degree = readNonEmptyLine("Degree/School: ");
    cout << "Write about yourself (your story, goals, challenges): "<<flush;
    string about = readLineTrim();
    double income = readDouble("Annual Family Income: ");

    cout << "Are you seeking sponsorship? (1=Yes, 0=No): ";
    int seekInt = readInt("", true);
    bool seeking = (seekInt == 1);

    // Save student info
    students[sid] = Student(sid, name, email, gpa, state, degree, about, income, seeking);
    studentPasswords[sid] = password;

    cout << "Student profile created successfully!\n";
    return true;
}

// Login validation for a student
bool loginStudent(const string &studentID, string &password)
{
    string sid = toLower(studentID);
    if (students.find(sid) == students.end())
    {
        cout << "Student not found.\n";
        return false;
    }

    password = readNonEmptyLine("Enter password: ");
    if (studentPasswords[sid] != password)
    {
        cout << "Incorrect password.\n";
        return false;
    }

    cout << "Login successful! Welcome " << students[sid].name << "!\n";
    return true;
}

// Update an existing student profile
void updateStudentProfile(const string &studentID)
{
    string sid = toLower(studentID);
    if (students.find(sid) == students.end())
    {
        cout << "Student not found.\n";
        return;
    }

    Student &s = students[sid];
    cout << "\n--- Update Profile ---\nLeave blank to keep current value.\n\n";

    // Field-by-field update
    cout << "Name [" << s.name << "]: " << flush;
    string name = readLineTrim();
    if (!name.empty()) s.name = name;

    cout << "Email [" << s.email << "]: " << flush;
    string email = readLineTrim();
    if (!email.empty()) s.email = email;

    cout << "GPA [" << s.gpa << "]: " << flush;
    string gpaStr = readLineTrim();
    if (!gpaStr.empty())
    {
        try {
            double newGpa = stod(gpaStr);
            if (newGpa >= 0) s.gpa = newGpa;
            else cout << "Invalid GPA, keeping old value.\n";
        } catch (...) {
            cout << "Invalid GPA, keeping old value.\n";
        }
    }

    cout << "State [" << s.state << "]: " << flush;
    string state = readLineTrim();
    if (!state.empty()) s.state = state;

    cout << "Degree/School [" << s.degree << "]: " << flush;
    string degree = readLineTrim();
    if (!degree.empty()) s.degree = degree;

    cout << "About Me [current: " << s.aboutMe.substr(0, min(size_t(50), s.aboutMe.length())) << "...]: " << flush;
    string about = readLineTrim();
    if (!about.empty()) s.aboutMe = about;

    cout << "Annual Income [" << s.annualIncome << "]: " << flush;
    string incomeStr = readLineTrim();
    if (!incomeStr.empty())
    {
        try {
            double newIncome = stod(incomeStr);
            if (newIncome >= 0) s.annualIncome = newIncome;
            else cout << "Invalid income, keeping old value.\n";
        } catch (...) {
            cout << "Invalid income, keeping old value.\n";
        }
    }

    cout << "Seeking Sponsorship? (1=Yes, 0=No) [" << (s.seekingSponsorship ? "Yes" : "No") << "]: " << flush;
    string seekStr = readLineTrim();
    if (!seekStr.empty()) s.seekingSponsorship = (seekStr == "1");

    cout << "\nProfile updated successfully!\n";
}

// Display a student profile
void viewStudentProfile(const string &studentID)
{
    string sid = toLower(studentID);
    if (students.find(sid) == students.end())
    {
        cout << "Student not found.\n";
        return;
    }

    const Student &s = students[sid];
    cout << "\n========================================\n";
    cout << "        STUDENT PROFILE\n";
    cout << "========================================\n";
    cout << "Student ID: " << s.studentID << "\n";
    cout << "Name: " << s.name << "\n";
    cout << "Email: " << s.email << "\n";
    cout << "GPA: " << s.gpa << "\n";
    cout << "State: " << s.state << "\n";
    cout << "Degree/School: " << s.degree << "\n";
    cout << "Annual Family Income: " << s.annualIncome << "\n";
    cout << "Seeking Sponsorship: " << (s.seekingSponsorship ? "Yes" : "No") << "\n";
    cout << "\n--- About Me ---\n" << s.aboutMe << "\n";
    cout << "========================================\n";
}

// Create a sponsorship between uploader and student
bool createSponsorship(const string &uploaderID, const string &studentID, const string &message)
{
    string sid = toLower(studentID);
    if (students.find(sid) == students.end())
    {
        cout << "Student not found.\n";
        return false;
    }

    // Avoid duplicate sponsorships
    for (const auto &sp : sponsorships)
        if (sp.uploaderID == uploaderID && sp.studentID == sid)
        {
            cout << "You are already sponsoring this student.\n";
            return false;
        }

    string date = "2025-10-23"; // temporary date placeholder
    sponsorships.push_back(SponsorshipLink(uploaderID, sid, message, date));
    cout << "Sponsorship created successfully!\n";
    return true;
}

// View all students sponsored by a specific uploader
void viewSponsoredStudents(const string &uploaderID)
{
    cout << "\n--- My Sponsored Students ---\n";
    bool found = false;

    for (const auto &sp : sponsorships)
        if (sp.uploaderID == uploaderID)
        {
            found = true;
            const Student &s = students[sp.studentID];
            cout << "\n========================================\n";
            cout << "Student: " << s.name << " (" << s.studentID << ")\n";
            cout << "Email: " << s.email << "\n";
            cout << "GPA: " << s.gpa << " | State: " << s.state << "\n";
            cout << "Degree: " << s.degree << "\n";
            cout << "Family Income: " << s.annualIncome << "\n";
            cout << "\n--- Student's Story ---\n" << s.aboutMe << "\n";
            cout << "\n--- Your Message to Student ---\n" << sp.message << "\n";
            cout << "Sponsored on: " << sp.date << "\n";
            cout << "========================================\n";
        }

    if (!found) cout << "You are not sponsoring any students yet.\n";
}

// View all sponsors of a particular student
void viewMySponsors(const string &studentID)
{
    string sid = toLower(studentID);
    cout << "\n--- My Sponsors ---\n";
    bool found = false;

    for (const auto &sp : sponsorships)
        if (sp.studentID == sid)
        {
            found = true;
            cout << "\n========================================\n";
            cout << "Sponsor: " << sp.uploaderID << "\n";
            cout << "Message: " << sp.message << "\n";
            cout << "Sponsored since: " << sp.date << "\n";
            cout << "========================================\n";
        }

    if (!found)
    {
        cout << "You don't have any sponsors yet.\n";
        cout << "Keep your profile updated to attract sponsors!\n";
    }
}

// Clear all student-related data
void cleanupStudents()
{
    students.clear();
    studentPasswords.clear();
    sponsorships.clear();
}
