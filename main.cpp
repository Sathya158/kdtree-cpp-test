#include <iostream>
#include <vector>
#include <string>
typedef unsigned int uint;
#include "cKdTree.h"
using namespace std;

int passCount = 0, failCount = 0;

// Assertion helper
void assertTest(bool condition, const string &message) {
    if (condition) {
        cout << "[PASS] " << message << "\n";
        passCount++;
    } else {
        cout << "[FAIL] " << message << "\n";
        failCount++;
    }
}

// ===============================
// INSERTION TESTS
// ===============================
void testInsertion(cKdTree &tree) {
    cout << "\n=== UNIT TEST: INSERTION ===\n";

    uint p1[2] = {3, 6};
    uint p2[2] = {17, 15};
    uint p3[2] = {13, 15};
    uint p4[2] = {6, 12};
    uint p5[2] = {9, 1};

    tree.insert(new cKdTreeItem(2, p1));
    tree.insert(new cKdTreeItem(2, p2));
    tree.insert(new cKdTreeItem(2, p3));
    tree.insert(new cKdTreeItem(2, p4));
    tree.insert(new cKdTreeItem(2, p5));

    assertTest(tree.search(p1), "Insert/Search existing (3,6)");
    assertTest(tree.search(p2), "Insert/Search existing (17,15)");
    assertTest(tree.search(p3), "Insert/Search existing (13,15)");
}

// ===============================
// SEARCH TESTS
// ===============================
void testSearch(cKdTree &tree) {
    cout << "\n=== UNIT TEST: SEARCH ===\n";

    uint p1[2] = {3, 6};
    uint p2[2] = {100, 200};

    assertTest(tree.search(p1), "Search existing (3,6)");
    assertTest(!tree.search(p2), "Search non-existing (100,200)");
}

// ===============================
// DELETION TESTS
// ===============================
void testDeletion(cKdTree &tree) {
    cout << "\n=== UNIT TEST: DELETION ===\n";

    uint p1[2] = {17, 15};
    uint p2[2] = {3, 6};

    tree.remove(p1);
    assertTest(!tree.search(p1), "Delete existing (17,15)");

    tree.remove(p2);
    assertTest(!tree.search(p2), "Delete existing (3,6)");
}

// ===============================
// DEMO: INTENTIONAL FAIL CASES
// ===============================
void testFailExamples(cKdTree &tree) {
    cout << "\n=== INTENTIONAL FAIL EXAMPLES ===\n";

    // Fail Case 1: Searching for an item we just deleted in testDeletion
    uint deletedPoint[2] = {3, 6};
    assertTest(tree.search(deletedPoint), "Checking if (3,6) is still in tree (Should FAIL because we deleted it)");

    // Fail Case 2: Demanding a completely imaginary node exists
    uint fakePoint[2] = {555, 777};
    assertTest(tree.search(fakePoint), "Checking if imaginary point (555,777) exists (Should FAIL)");
}

// ===============================
// MAIN EXECUTIVE
// ===============================
int main() {
    cKdTree tree(2);

    testInsertion(tree);
    testSearch(tree);
    testDeletion(tree);
    
    // Running our intentional error behaviors
    testFailExamples(tree);

    cout << "\n=== SUMMARY ===\n";
    cout << "Passed: " << passCount << "\n";
    cout << "Failed: " << failCount << "\n";
    cout << "=== ALL TESTS COMPLETED ===\n";

    return 0;
}