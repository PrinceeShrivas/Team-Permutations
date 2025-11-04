#include "services/student_service.h"
#include "core/bst.h"
#include "core/scholarship.h"
#include "core/student.h"
#include "utils/input_helpers.h"
#include "utils/string_utils.h"
#include <bits/stdc++.h>
using namespace std;

// Displays all scholarships in ascending order of amount
void studentViewAll()
{
    cout << "\n--- All Scholarships (sorted by amount ascending) ---\n";
    bool any = false;
    inorderTraverse(root, [&](const Scholarship &s)
                    {
                        printScholarshipDetail(s);
                        any = true; });
    if (!any)
        cout << "No scholarships available.\n";
}

// Search scholarships by keyword across multiple fields
void studentSearchMenu()
{
    cout << "\n--- Search Scholarships ---\n";
    cout << "Enter keyword to search (title, provider, description, category, state, degree/school) or leave blank: "<<flush;
    string keyword;
    getline(cin, keyword);
    ResultList res;
    if (!keyword.empty())
    {
        collectIf(root, res, [keyword](const Scholarship &s)
                  {
                      string k = toLower(keyword);
                      // check if keyword is present in any scholarship field
                      return toLower(s.title).find(k)!=string::npos ||toLower(s.provider).find(k)!=string::npos ||toLower(s.description).find(k)!=string::npos ||toLower(s.category).find(k)!=string::npos ||toLower(s.state).find(k)!=string::npos ||toLower(s.degreeOrSchool).find(k) !=string::npos; });
    }
    else
    {
        // if keyword empty, return all scholarships
        collectIf(root, res, [](const Scholarship &)
                  { return true; });
    }
    printResultList(res);
}

// Sort scholarships based on user's selected criteria
void studentSortMenu()
{
    cout << "\n--- Sort Scholarships ---\n";
    cout << "1. Amount (asc)\n2. Amount (desc)\n3. MinGPA (asc)\n4. MinGPA (desc)\n5. Title (A-Z)\n0. Back\n";
    int ch = readInt("Choice: ", true);
    if (ch == 0)
        return;
    vector<Scholarship> v;
    inorderTraverse(root, [&v](const Scholarship &s)
                    { v.push_back(s); });
    if (v.empty())
    {
        cout << "No scholarships available.\n";
        return;
    }
    // sorting based on user input
    switch (ch)
    {
    case 1:
        sort(v.begin(), v.end(), [](auto &a, auto &b)
             { return a.amount < b.amount; });
        break;
    case 2:
        sort(v.begin(), v.end(), [](auto &a, auto &b)
             { return a.amount > b.amount; });
        break;
    case 3:
        sort(v.begin(), v.end(), [](auto &a, auto &b)
             { return a.minGPA < b.minGPA; });
        break;
    case 4:
        sort(v.begin(), v.end(), [](auto &a, auto &b)
             { return a.minGPA > b.minGPA; });
        break;
    case 5:
        sort(v.begin(), v.end(), [](auto &a, auto &b)
             { return toLower(a.title) < toLower(b.title); });
        break;
    default:
        cout << "Invalid option.\n";
        return;
    }
    cout << "Sorted result:\n";
    for (auto &s : v)
        printScholarshipDetail(s);
}

// Filter scholarships using GPA, amount, category, etc.
void studentFilterMenu()
{
    cout << "\n--- Filter Scholarships ---\n";
    cout << "For any criterion, press Enter to ignore it.\n";
    cout << "Min GPA (or blank): " << flush;
    string sg;
    getline(cin, sg);
    cout << "Min Amount (or blank): " << flush;
    string sa1;
    getline(cin, sa1);
    cout << "Max Amount (or blank): " << flush;
    string sa2;
    getline(cin, sa2);
    cout << "Category (or blank): " << flush;
    string cat;
    getline(cin, cat);
    cout << "State (or blank): " << flush;
    string st;
    getline(cin, st);
    cout << "Degree/School (or blank): " << flush;
    string deg;
    getline(cin, deg);

    double g = -1, a1 = -1, a2 = -1;
    // safely convert text inputs to numeric values
    if (!sg.empty())
        try
        {
            g = stod(sg);
        }
        catch (...)
        {
            g = -1;
        }
    if (!sa1.empty())
        try
        {
            a1 = stod(sa1);
        }
        catch (...)
        {
            a1 = -1;
        }
    if (!sa2.empty())
        try
        {
            a2 = stod(sa2);
        }
        catch (...)
        {
            a2 = -1;
        }
    ResultList res;
    collectIf(root, res, [g, a1, a2, cat, st, deg](const Scholarship &s)
              {
                  // apply filters only if user entered them
                  if (g >= 0 && !(g >= s.minGPA)) return false;
                  if (a1 >= 0 && !(s.amount >= a1)) return false;
                  if (a2 >= 0 && !(s.amount <= a2)) return false;
                  if (!cat.empty() && toLower(s.category) != toLower(cat)) return false;
                  if (!st.empty() && toLower(s.state) != toLower(st)) return false;
                  if (!deg.empty() && toLower(s.degreeOrSchool) != toLower(deg)) return false;
                  return true; });
    printResultList(res);
}

// Manage student's personal profile and sponsors
void studentProfileMenu(const string &studentid)
{
    while (true)
    {
        cout << "\n=== My Profile ===\n";
        cout << "1. View my profile\n";
        cout << "2. Update my profile\n";
        cout << "3. View my sponsors\n";
        cout << "0. Back\n";
        int ch = readInt("Choice: ", true);

        if (ch == 0)
            break;
        else if (ch == 1)
            viewStudentProfile(studentid);
        else if (ch == 2)
            updateStudentProfile(studentid);
        else if (ch == 3)
            viewMySponsors(studentid);
        else
            cout << "Invalid choice.\n";
    }
}

// Handles login/register/guest mode for students
void studentMenuLoop()
{
    cout << "\n=== Student Portal ===\n";
    cout << "1. Login/Register\n";
    cout << "2. Browse as Guest\n";
    cout << "0. Back\n";
    int choice = readInt("Choice: ", true);
    if (choice == 0)
        return;
    string studentid = "";
    bool iflogin = false;

    if (choice == 1)
    {
        studentid = readNonEmptyLine("Enter Student ID: ");
        string sid = toLower(studentid);

        // check if student exists
        if (students.find(sid) == students.end())
        {
            cout << "Student not found. Would you like to create a profile? (1=Yes, 0=No): ";
            int create = readInt("", true);
            if (create == 1)
            {
                if (createStudent(sid))
                {
                    iflogin = true;
                    studentid = sid;
                }
            }
        }
        else
        {
            // login existing student
            string pwd;
            if (loginStudent(sid, pwd))
            {
                iflogin = true;
                studentid = sid;
            }
        }
    }

    // menu after login or guest access
    while (true)
    {
        cout << "\n=== Student Menu ===\n";
        cout << "1. View all scholarships\n";
        cout << "2. Search scholarships\n";
        cout << "3. Sort scholarships\n";
        cout << "4. Filter scholarships\n";

        if (iflogin)
        {
            cout << "5. My Profile\n";
        }

        cout << "0. Back\n";
        int ch = readInt("Choice: ", true);

        if (ch == 0)
            break;
        else if (ch == 1)
            studentViewAll();
        else if (ch == 2)
            studentSearchMenu();
        else if (ch == 3)
            studentSortMenu();
        else if (ch == 4)
            studentFilterMenu();
        else if (ch == 5 && iflogin)
            studentProfileMenu(studentid);
        else
            cout << "Invalid choice.\n";
    }
}
