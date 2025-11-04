#include "core/bst.h"
#include "core/uploader.h"
#include "core/scholarship.h"
#include "core/student.h"
#include "services/student_service.h"
#include "services/uploader_service.h"
#include "utils/input_helpers.h"
#include "utils/string_utils.h"
#include <iostream>
using namespace std;

/*Seeds initial demo data — creates a default uploader and sample scholarships/students.*/
void seedData() 
{
    // Default uploader (sponsor) account
    uploaders["admin"] = Uploader("adminpw");

    // Create sample scholarships
    Scholarship a(nextScholarshipID++, "Mahindra Udaan Scholarship", "Mahindra Foundation",
                  50000.0, 8.0, 120000, "Engineering", "OPEN", "Maharashtra", "admin",
                  "contact@mahindra.org", 
                  "Financial aid for engineering students from low-income backgrounds who demonstrate strong academic potential.",
                  "2025-12-31");

    Scholarship b(nextScholarshipID++, "KalaVikas Arts Grant", "National Arts Council",
                  25000.0, 7.5, 100000, "Arts", "SC", "Delhi", "admin",
                  "grants@artscouncil.org",
                  "Support for students pursuing visual or performing arts degrees from underrepresented communities.",
                  "2025-11-30");

    Scholarship c(nextScholarshipID++, "BrightFuture Merit Award", "Merit Foundation",
                  100000.0, 9.0, 150000, "Any", "General", "Karnataka", "admin",
                  "info@meritfoundation.org",
                  "A purely merit-based scholarship rewarding consistent academic excellence and leadership potential.",
                  "2025-10-15");

    // Insert scholarships into BST
    root = insertBST(root, a);
    root = insertBST(root, b);
    root = insertBST(root, c);

    // Link scholarships to uploader
    addToUploaderList("admin", a.id);
    addToUploaderList("admin", b.id);
    addToUploaderList("admin", c.id);

    // Add sample student data
    extern unordered_map<string, string> studentPasswords;

    students["john"] = Student("john", "John Matthew", "john.matthew@email.com", 
                               8.6, "Tamil Nadu", "Computer Science",
                               "Curious and self-driven CS student passionate about open-source and sustainable tech innovation. Seeking financial aid to pursue higher studies.",
                               60000, true);
    studentPasswords["john"] = "john@123";

    students["priya"] = Student("priya", "Priya Sharma", "priya.sharma@email.com",
                                9.2, "Uttar Pradesh", "Medicine",
                                "Dedicated medical student from a small town with a vision to provide affordable healthcare in rural India.",
                                45000, true);
    studentPasswords["priya"] = "priya@123";

    students["arjun"] = Student("arjun", "Arjun Patel", "arjun.patel@email.com",
                                8.9, "Gujarat", "Mechanical Engineering",
                                "Aspiring mechanical engineer focused on green energy solutions. Financial support will help fund research and project work.",
                                70000, true);
    studentPasswords["arjun"] = "arjun@123";
}


// Welcome Banner
void displayWelcome()
{
    cout << "=========================================\n";
    cout << "            ScholarMate      \n";
    cout << "   Connecting Students & Opportunities  \n";
    cout << "=========================================\n\n";
}


/*
Main program loop — manages user navigation between portals and system lifecycle.
*/
int main()
{
    ios::sync_with_stdio(false), cin.tie(nullptr);
    displayWelcome();
    cout << "Checking for existing data...\n"; 
    if (uploaders.empty())          // If no data was loaded, seed with default data
    {
        cout << "No existing data found. Loading default data...\n";
        seedData();
    }
    while (true) // The Main Menu loop
    {
        cout << "\n========== Main Menu ==========\n";
        cout << "1. Uploader/Sponsor Portal\n";
        cout << "2. Student Portal\n";
        cout << "0. Exit\n";
        cout << "===============================\n";
        int ch = readInt("Choice: ", true);
        if (ch == 0)
            break;
        if (ch == 1)
        {
            cout << "\n--- Uploader/Sponsor Portal ---\n";
            string userID = readNonEmptyLine("Enter userID: ");
            string uidLower = toLower(userID);

            // Create new uploader if not found
            if (uploaders.find(uidLower) == uploaders.end())
            {
                cout << "User does not exist. Creating new uploader.\n";
                if (!createUploader(uidLower))
                    continue;
            }

            // Validate login
            if (!loginUploader(uidLower))
                continue;

            uploaderMenuLoop(uidLower);
        }
        else if (ch == 2)
        {
            studentMenuLoop();
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    // Clean up before exit
    cleanupBST(root); 
    cleanupUploaders();
    cleanupStudents();
    
    cout << "\nThank you for using ScholarMate!\n";
    cout << "Empowering education, one scholarship at a time.\n";
    cout << "Goodbye!\n";
    return 0;
}