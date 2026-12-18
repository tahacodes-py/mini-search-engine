#include "avl_tree.h"
using namespace std;

int avltree::height(avlnode* n)
{
    if (n == nullptr)
    {
        return 0;
    }
    return n->height;
}

int avltree::balanceFactor(avlnode* n)
{
    if (n == nullptr)
    {
        return 0;
    }
    return height(n->left) - height(n->right);
}

avlnode* avltree::rotateRight(avlnode* y)
{
    avlnode* x = y->left;
    avlnode* middle = x->right;

    x->right = y;       // x moves up, y becomes its right child
    y->left = middle;   // x's old right subtree is re-attached under y

    y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
    x->height = 1 + (height(x->left) > height(x->right) ? height(x->left) : height(x->right));
    return x;           // x is the new top of this subtree
}

avlnode* avltree::rotateLeft(avlnode* x)
{
    avlnode* y = x->right;
    avlnode* middle = y->left;

    y->left = x;        // y moves up, x becomes its left child
    x->right = middle;  // y's old left subtree is re-attached under x

    x->height = 1 + (height(x->left) > height(x->right) ? height(x->left) : height(x->right));
    y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
    return y;
}

avlnode* avltree::insertNode(avlnode* node, ScoredDoc d)
{
    // 1. normal BST insert
    if (node == nullptr)
    {
        avlnode* n = new avlnode;
        n->data = d;
        n->left = nullptr;
        n->right = nullptr;
        n->height = 1;
        return n;
    }

    bool goLeft = (d.score < node->data.score) ||
                  (d.score == node->data.score && d.file_name < node->data.file_name); // tie-break

    if (goLeft)
    {
        node->left = insertNode(node->left, d);
    }
    else
    {
        node->right = insertNode(node->right, d);
    }

    // 2. update this node's height
    node->height = 1 + (height(node->left) > height(node->right) ? height(node->left) : height(node->right));

    // 3. check balance and rotate if needed
    int bf = balanceFactor(node);

    if (bf > 1 && balanceFactor(node->left) >= 0)      // LL
    {
        return rotateRight(node);
    }
    if (bf > 1 && balanceFactor(node->left) < 0)       // LR
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (bf < -1 && balanceFactor(node->right) <= 0)    // RR
    {
        return rotateLeft(node);
    }
    if (bf < -1 && balanceFactor(node->right) > 0)     // RL
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;    // already balanced
}

void avltree::collect(avlnode* node, vector<ScoredDoc>& out)
{
    if (node == nullptr)
    {
        return;
    }
    collect(node->right, out);   // highest scores first
    out.push_back(node->data);
    collect(node->left, out);
}

void avltree::insert(ScoredDoc d)
{
    root = insertNode(root, d);
}

vector<ScoredDoc> avltree::getSorted()
{
    vector<ScoredDoc> out;
    collect(root, out);
    return out;
}