#pragma once
#include "cKdTreeItem.h"

class cKdTreeNode {
public:
    cKdTreeItem* item;
    cKdTreeNode* left;
    cKdTreeNode* right;
    unsigned int splitDim;

    cKdTreeNode(cKdTreeItem* it, unsigned int dim);
};