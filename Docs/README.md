# ScholarMate: A Scholarship Management System

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)
![Build](https://img.shields.io/badge/Build%20System-Makefile-red)
![Data Structures](https://img.shields.io/badge/Data%20Structures-BST%20%7C%20Hash%20Map-brightgreen)

A **C++ console application** that provides a centralized platform for scholarship management, efficiently connecting students with providers and sponsors using optimized data structures.

---

## 📖 About The Project

**ScholarMate** is a C++ console-based application designed to address the fragmentation and inefficiency of the current scholarship ecosystem. It provides a centralized, **in-memory database** for scholarships, eliminating the need for students to search across multiple scattered websites.

The system features two distinct portals:
1.  **Student Portal:** Allows students to efficiently search, filter (by GPA, amount, state, etc.), and sort all available scholarships.
2.  **Uploader/Sponsor Portal:** Allows organizations to post, manage (**CRUD**), and update their scholarship offerings. It also includes a unique feature for sponsors to browse student profiles and initiate **direct sponsorships**.

The core of the project is built using fundamental data structures:
* A **Binary Search Tree (BST)** for efficient, sorted scholarship storage.
* **Hash Maps** (likely `std::map` or `std::unordered_map`) for instant user authentication and management.

---

## ✨ Features

* 👩‍🎓 **Student Portal:** Browse, search, filter, and sort scholarships.
* 🧑‍💼 **Uploader/Sponsor Portal:** Full **CRUD** operations (Create, Read, Update, Delete) for scholarships.
* ⚡ **Efficient Data Structures:** Uses a **Binary Search Tree (BST)** for efficient, sorted storage ($O(\log n)$ average ops) and **Hash Maps** for instant user lookups ($O(1)$).
* 🔍 **Advanced Search:** Keyword-based search across multiple scholarship fields (title, provider, description).
* 📊 **Multi-Criteria Filtering:** Filter by GPA, amount range, category, state, and degree.
* 🗄️ **Flexible Sorting:** Sort results by Amount (asc/desc), GPA (asc/desc), or Title (A-Z).
* 🤝 **Direct Sponsorship:** A unique system allowing sponsors to find and connect directly with students seeking aid.
* 🔒 **Role-Based Access:** Secure login and registration for both user types, plus a "guest mode" for students.
* ✅ **Robust Input Validation:** Ensures data integrity for all user inputs (dates, numbers, strings).

---

## 🛠️ Tech Stack

* **Language:** C++
* **Core Data Structures:** Binary Search Tree, Hash Maps, Linked Lists, Vectors
* **Build System:** `make` / `Makefile`

---

## 🚀 Getting Started

Follow these instructions to get a copy of the project up and running on your local machine.

### Prerequisites

Ensure you have a **C++ compiler** (like `g++` or similar) and the `make` utility installed on your system.

### Installation & Running

1.  Clone or download the repository to your local machine.
2.  Navigate to the project's root directory in your terminal:
    ```bash
    cd /path/to/project/
    ```
3.  Compile the project using the provided Makefile. This will build the executable file named `scholarmate.exe` (as seen in your file structure).
    ```bash
    make
    ```
4.  Run the application using the generated executable:
    ```bash
    ./scholarmate.exe
    ```
5.  (Optional) To clean up all compiled object files and the executable:
    ```bash
    make clean
    ```

---

## 💻 Usage

Once the application is running, you will be prompted to choose a portal:

### 👩‍🎓 Student Portal
* **Register/Login:** Create a profile (with GPA, income, personal story) to be visible to sponsors or log in to an existing account.
* **Browse as Guest:** Access all search/filter features without an account.
* **Find Scholarships:** Use the menu to:
    * `View All`: See all scholarships, sorted by amount.
    * `Search`: Find scholarships using a keyword.
    * `Sort`: Re-order the list by amount, GPA, or title.
    * `Filter`: Apply multiple criteria (e.g., Min. GPA: 8.5, State: "Tamil Nadu").
* **Manage Profile:** Update your academic and personal information.
* **View Sponsors:** See a list of sponsors who have connected with you.

### 🧑‍💼 Uploader/Sponsor Portal
* **Register/Login:** You must have an account to manage scholarships.
* **Manage Scholarships:** Use the menu to:
    * `Add Scholarship`: Create a new scholarship listing.
    * `Update Scholarship`: Modify details of a scholarship you own.
    * `Delete Scholarship`: Remove one of your scholarship listings.
* **View Portfolio:** See all scholarships you have personally posted.
* **Sponsor Students:** Browse the profiles of students who are marked as "seeking sponsorship" and initiate a connection.