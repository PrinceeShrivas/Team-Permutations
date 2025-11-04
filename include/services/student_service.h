#ifndef STUDENT_SERVICE_H
#define STUDENT_SERVICE_H

// Displays all student records (summary view or detailed list)
void studentViewAll();

// Provides a menu interface to search students by ID, name, or other criteria
void studentSearchMenu();

// Provides a menu to sort students by different fields (e.g., name, marks, ID)
void studentSortMenu();

// Provides a menu to filter students based on specific conditions
void studentFilterMenu();

// Main loop that controls the student service menu system
void studentMenuLoop();

#endif