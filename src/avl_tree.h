#pragma once
#include <vector>
#include "tfidf.h"   // gives us ScoredDoc (file_name + score)
using namespace std;

struct avlnode
{
    ScoredDoc data;    // the file name and its TF-IDF score
    avlnode* left;      // lower scores go left
    avlnode* right;     // higher scores go right
    int height;         // height of the subtree under this node
};
class avltree
{
private:
    avlnode* root;      // top of the tree, hidden like Trie's root
    int height(avlnode* n);                       // height of a node (0 if nullptr)
    int balanceFactor(avlnode* n);                // left height - right height
    avlnode* rotateRight(avlnode* y);             // fixes the LL case
    avlnode* rotateLeft(avlnode* x);              // fixes the RR case
    avlnode* insertNode(avlnode* node, ScoredDoc d);                // recursive insert + rebalance
    void collect(avlnode* node, vector<ScoredDoc>& out);            // recursive traversal
public:
    avltree()           // constructor: an empty tree
    {
        root = nullptr;
    }
    void insert(ScoredDoc d);                     // public entry point
    vector<ScoredDoc> getSorted();                // results, highest score first
};