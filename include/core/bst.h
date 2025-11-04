#ifndef BST_H
#define BST_H

#include "core/scholarship.h"
#include <functional>
using namespace std;

// Node of BST storing a Scholarship
struct BSTNode {
    Scholarship data;
    BSTNode *left, *right;
    BSTNode(const Scholarship &s);
};

// Node for linked list storing scholarship IDs
struct IDListNode {
    int scholarshipID;
    IDListNode *next;
    IDListNode(int id);
};

// List used to store search/filter results
struct ResultList {
    IDListNode *head;
    ResultList();
    void pushFront(int id);
    void clear();
    ~ResultList(); // Destructor: calls the clear fxn
};

// Global root and ID counter
extern BSTNode *root;
extern int nextScholarshipID;

// BST operations
BSTNode *insertBST(BSTNode *node, const Scholarship &s);
void inorderTraverse(BSTNode *node, function<void(const Scholarship &)> f);
BSTNode *findByID(BSTNode *node, int id);
BSTNode *deleteByKey(BSTNode *node, double amount, int id);

// Collect all scholarships that match a condition
void collectIf(BSTNode *node, ResultList &res, function<bool(const Scholarship &)> pred);
void printResultList(ResultList &r);

// Free memory used by BST
void cleanupBST(BSTNode *node);

#endif
