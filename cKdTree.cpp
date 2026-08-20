#include "cKdTree.h"
#include <cstdlib>

cKdTree::cKdTree(unsigned int dim)
    : root(nullptr), mDim(dim) {}

cKdTree::~cKdTree()
{
    freeRec(root);
}

cKdTreeNode *cKdTree::insertRec(cKdTreeNode *node, cKdTreeItem *item, unsigned int depth)
{
    if (!node)
        return new cKdTreeNode(item, depth % mDim);

    unsigned int cd = node->splitDim;

    if (item->get(cd) < node->item->get(cd))
        node->left = insertRec(node->left, item, depth + 1);
    else
        node->right = insertRec(node->right, item, depth + 1);

    return node;
}

void cKdTree::insert(cKdTreeItem *item)
{
    root = insertRec(root, item, 0);
}

void cKdTree::printRec(cKdTreeNode *node) const
{
    if (!node)
        return;
    printRec(node->left);
    node->item->print();
    std::cout << "\n";
    printRec(node->right);
}

void cKdTree::print() const
{
    printRec(root);
}

void cKdTree::freeRec(cKdTreeNode *node)
{
    if (!node)
        return;
    freeRec(node->left);
    freeRec(node->right);
    delete node->item;
    delete node;
}

void cKdTree::generateRandom2D(unsigned int count, unsigned int maxValue)
{
    for (unsigned int i = 0; i < count; i++)
    {
        unsigned int *vals = new unsigned int[2];
        vals[0] = rand() % maxValue;
        vals[1] = rand() % maxValue;

        insert(new cKdTreeItem(2, vals));
        delete[] vals;
    }
}

bool cKdTree::search(unsigned int *values) const
{
    return searchRec(root, values, 0);
}

bool cKdTree::searchRec(cKdTreeNode *node, unsigned int *values, unsigned int depth) const
{
    if (!node)
        return false;

    bool match = true;
    for (unsigned int i = 0; i < mDim; i++)
    {
        if (node->item->get(i) != values[i])
        {
            match = false;
            break;
        }
    }
    if (match)
        return true;

    unsigned int cd = depth % mDim;
    if (values[cd] < node->item->get(cd))
        return searchRec(node->left, values, depth + 1);
    else
        return searchRec(node->right, values, depth + 1);
}

cKdTreeNode *cKdTree::findMin(cKdTreeNode *node, unsigned int d, unsigned int depth)
{
    if (!node)
        return nullptr;

    unsigned int cd = depth % mDim;

    if (cd == d)
    {
        if (!node->left)
            return node;
        return findMin(node->left, d, depth + 1);
    }

    cKdTreeNode *res = node;
    cKdTreeNode *l = findMin(node->left, d, depth + 1);
    cKdTreeNode *r = findMin(node->right, d, depth + 1);

    if (l && l->item->get(d) < res->item->get(d))
        res = l;
    if (r && r->item->get(d) < res->item->get(d))
        res = r;
    return res;
}

void cKdTree::remove(unsigned int *values)
{
    root = removeRec(root, values, 0);
}

cKdTreeNode *cKdTree::removeRec(cKdTreeNode *node, unsigned int *values, unsigned int depth)
{
    if (!node)
        return nullptr;

    unsigned int cd = depth % mDim;

    bool match = true;
    for (unsigned int i = 0; i < mDim; i++)
    {
        if (node->item->get(i) != values[i])
        {
            match = false;
            break;
        }
    }

    if (match)
    {
        if (node->right)
        {
            cKdTreeNode *min = findMin(node->right, cd, depth + 1);
            delete node->item;
            node->item = new cKdTreeItem(mDim, min->item->mValues);
            node->right = removeRec(node->right, min->item->mValues, depth + 1);
        }
        else if (node->left)
        {
            cKdTreeNode *min = findMin(node->left, cd, depth + 1);
            delete node->item;
            node->item = new cKdTreeItem(mDim, min->item->mValues);
            node->right = removeRec(node->left, min->item->mValues, depth + 1);
            node->left = nullptr;
        }
        else
        {
            delete node->item;
            delete node;
            return nullptr;
        }
        return node;
    }

    if (values[cd] < node->item->get(cd))
        node->left = removeRec(node->left, values, depth + 1);
    else
        node->right = removeRec(node->right, values, depth + 1);

    return node;
}

void cKdTree::rangeQuery(unsigned int *minB, unsigned int *maxB, std::vector<cKdTreeItem *> &results) const
{
    rangeQueryRec(root, minB, maxB, results, 0);
}

void cKdTree::rangeQueryRec(cKdTreeNode *node, unsigned int *minB, unsigned int *maxB, std::vector<cKdTreeItem *> &results, unsigned int depth) const
{
    if (node == nullptr)
        return;

    bool isInside = true;
    for (unsigned int i = 0; i < mDim; i++)
    {
        if (node->item->get(i) < minB[i] || node->item->get(i) > maxB[i])
        {
            isInside = false;
            break;
        }
    }
    if (isInside)
        results.push_back(node->item);

    unsigned int cd = depth % mDim;

    if (minB[cd] <= node->item->get(cd))
    {
        rangeQueryRec(node->left, minB, maxB, results, depth + 1);
    }

    if (maxB[cd] >= node->item->get(cd))
    {
        rangeQueryRec(node->right, minB, maxB, results, depth + 1);
    }
}