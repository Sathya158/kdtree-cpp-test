#pragma once
#include <vector>
#include "cKdTreeNode.h"

typedef unsigned int uint; 

class cKdTree {
private:
    cKdTreeNode* root;
    unsigned int mDim;

    cKdTreeNode* insertRec(cKdTreeNode* node, cKdTreeItem* item, unsigned int depth);
    void printRec(cKdTreeNode* node) const;
    void freeRec(cKdTreeNode* node);

    bool searchRec(cKdTreeNode* node, unsigned int* values, unsigned int depth) const;
    cKdTreeNode* findMin(cKdTreeNode* node, unsigned int d, unsigned int depth);
    cKdTreeNode* removeRec(cKdTreeNode* node, unsigned int* values, unsigned int depth);
    void rangeQueryRec(cKdTreeNode* node, uint* minB, uint* maxB, std::vector<cKdTreeItem*>& results, uint depth) const;

public:
    cKdTree(unsigned int dim);
    ~cKdTree();

    void insert(cKdTreeItem* item);
    void print() const;
    void generateRandom2D(unsigned int count, unsigned int maxValue = 100);

    bool search(unsigned int* values) const;
    void remove(unsigned int* values);
    void rangeQuery(uint* minB, uint* maxB, std::vector<cKdTreeItem*>& results) const;
};