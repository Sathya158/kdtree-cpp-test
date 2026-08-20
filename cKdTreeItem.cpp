#include "cKdTreeItem.h"

cKdTreeItem::cKdTreeItem(unsigned int dim, unsigned int* values)
    : mDim(dim)
{
    mValues = new unsigned int[mDim];
    for (unsigned int i = 0; i < mDim; i++)
        mValues[i] = values[i];
}

cKdTreeItem::~cKdTreeItem() {
    delete[] mValues;
    mValues = nullptr;
}

unsigned int cKdTreeItem::get(unsigned int d) const {
    return mValues[d];
}

void cKdTreeItem::print() const {
    std::cout << "(";
    for (unsigned int i = 0; i < mDim; i++) {
        std::cout << mValues[i];
        if (i + 1 < mDim) std::cout << ", ";
    }
    std::cout << ")";
}