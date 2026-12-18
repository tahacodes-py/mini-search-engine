#pragma once
#include <vector>
#include "tfidf.h"   // gives us ScoredDoc

struct avlnode
{
    ScoredDoc data;
    avlnode* left;
    avlnode* right;
    int height;

    explicit avlnode(const ScoredDoc& d)
        : data(d), left(nullptr), right(nullptr), height(1) {}
};

class avltree
{
private:
    avlnode* root;

    static int height(const avlnode* n);
    static int balanceFactor(const avlnode* n);
    static void updateHeight(avlnode* n);
    static avlnode* rotateRight(avlnode* y);
    static avlnode* rotateLeft(avlnode* x);
    static avlnode* insertNode(avlnode* node, const ScoredDoc& d);
    static void destroy(avlnode* n);
    void collect(const avlnode* node, std::vector<ScoredDoc>& out) const;
    void collectTopK(const avlnode* node, std::vector<ScoredDoc>& out, int& remaining) const;

public:
    avltree() : root(nullptr) {}
    ~avltree();
    avltree(const avltree&) = delete;              // a copy would double-free
    avltree& operator=(const avltree&) = delete;

    void insert(const ScoredDoc& d);
    std::vector<ScoredDoc> getSorted() const;      // all results, highest score first
    std::vector<ScoredDoc> getTopK(int k) const;   // first k only, stops early
    void clear();
    int treeHeight() const { return height(root); }
};