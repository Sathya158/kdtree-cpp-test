#include <iostream>
typedef unsigned int uint;
#include "cKdTree.h"
using namespace std;

// Global counters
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

    tree.print();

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

    // Intentional FAIL example
    assertTest(!tree.search(p1), "Intentional FAIL: expecting NOT FOUND for (3,6)");
}

// ===============================
// DELETION TESTS
// ===============================
void testDeletion(cKdTree &tree) {
    cout << "\n=== UNIT TEST: DELETION ===\n";

    uint p1[2] = {17, 15};
    uint p2[2] = {3, 6};
    uint p3[2] = {999, 999}; // non-existing

    tree.remove(p1);
    assertTest(!tree.search(p1), "Delete existing (17,15)");

    tree.remove(p2);
    assertTest(!tree.search(p2), "Delete existing (3,6)");

    // Intentional FAIL example
    assertTest(tree.search(p3), "Intentional FAIL: delete/search non-existing (999,999)");
}

// ===============================
// RANDOM DATASET TEST
// ===============================
void testRandom() {
    cout << "\n=== END-TO-END TEST: RANDOM DATASET ===\n";

    cKdTree randomTree(2);
    randomTree.generateRandom2D(20, 100);
    randomTree.print();

    uint p[2] = {999, 999};
    assertTest(!randomTree.search(p), "Search random non-existing");
}

// ===============================
// MAIN
// ===============================
int main() {
    cKdTree tree(2);

    testInsertion(tree);
    testSearch(tree);
    testDeletion(tree);
    testRandom();

    cout << "\n=== SUMMARY ===\n";
    cout << "Passed: " << passCount << "\n";
    cout << "Failed: " << failCount << "\n";
    cout << "=== ALL TESTS COMPLETED ===\n";

    return 0;
}
