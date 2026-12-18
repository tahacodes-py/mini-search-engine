#include "avl_tree.h"
#include <cmath>
#include <algorithm>

int avltree::height(const avlnode* n)
{
    return n ? n->height : 0;
}

int avltree::balanceFactor(const avlnode* n)
{
    if (!n) return 0;
    return height(n->left) - height(n->right);
}

void avltree::updateHeight(avlnode* n)
{
    if (n)
        n->height = 1 + std::max(height(n->left), height(n->right));
}

avlnode* avltree::rotateRight(avlnode* y)
{
    avlnode* x = y->left;
    avlnode* middle = x->right;

    x->right = y;
    y->left = middle;

    updateHeight(y);
    updateHeight(x);
    return x;
}

avlnode* avltree::rotateLeft(avlnode* x)
{
    avlnode* y = x->right;
    avlnode* middle = y->left;

    y->left = x;
    x->right = middle;

    updateHeight(x);
    updateHeight(y);
    return y;
}

static bool goesLeft(const ScoredDoc& d, const ScoredDoc& nodeData)
{
    const double EPS = 1e-12;
    if (d.score < nodeData.score - EPS) return true;
    if (d.score > nodeData.score + EPS) return false;
    return d.file_name < nodeData.file_name;
}

avlnode* avltree::insertNode(avlnode* node, const ScoredDoc& d)
{
    if (node == nullptr)
        return new avlnode(d);

    if (node->data.file_name == d.file_name &&
        std::fabs(node->data.score - d.score) < 1e-12)
    {
        return node; // duplicate -> do nothing
    }

    if (goesLeft(d, node->data))
        node->left = insertNode(node->left, d);
    else
        node->right = insertNode(node->right, d);

    updateHeight(node);

    int bf = balanceFactor(node);

    if (bf > 1 && balanceFactor(node->left) >= 0)
        return rotateRight(node);

    if (bf > 1 && balanceFactor(node->left) < 0)
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (bf < -1 && balanceFactor(node->right) <= 0)
        return rotateLeft(node);

    if (bf < -1 && balanceFactor(node->right) > 0)
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void avltree::collect(const avlnode* node, std::vector<ScoredDoc>& out) const
{
    if (!node) return;
    collect(node->right, out);
    out.push_back(node->data);
    collect(node->left, out);
}

void avltree::collectTopK(const avlnode* node,
                          std::vector<ScoredDoc>& out,
                          int& remaining) const
{
    if (!node || remaining <= 0) return;

    collectTopK(node->right, out, remaining);
    if (remaining <= 0) return;

    out.push_back(node->data);
    --remaining;
    if (remaining <= 0) return;

    collectTopK(node->left, out, remaining);
}

void avltree::insert(const ScoredDoc& d)
{
    root = insertNode(root, d);
}

std::vector<ScoredDoc> avltree::getSorted() const
{
    std::vector<ScoredDoc> out;
    collect(root, out);
    return out;
}

std::vector<ScoredDoc> avltree::getTopK(int k) const
{
    std::vector<ScoredDoc> out;
    if (k <= 0) return out;
    int remaining = k;
    collectTopK(root, out, remaining);
    return out;
}

void avltree::destroy(avlnode* n)
{
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

avltree::~avltree()
{
    destroy(root);
}

void avltree::clear()
{
    destroy(root);
    root = nullptr;
}