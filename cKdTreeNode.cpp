#include "cKdTreeNode.h"

cKdTreeNode::cKdTreeNode(cKdTreeItem* it, unsigned int dim)
    : item(it), left(nullptr), right(nullptr), splitDim(dim) {}