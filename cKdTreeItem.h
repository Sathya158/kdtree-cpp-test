#pragma once
#include <iostream>

class cKdTreeItem {
public:
    unsigned int mDim;
    unsigned int* mValues;

    cKdTreeItem(unsigned int dim, unsigned int* values);
    ~cKdTreeItem();

    unsigned int get(unsigned int d) const;
    void print() const;
};