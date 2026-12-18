#pragma once
#include <string>
#include <vector>
#include <utility>
using namespace std;
struct trienode
{ 
    trienode* children[26]; //array for 26 alphabets
    bool isEndOfWord;
    int freq;
};
class trie
{
    private: //root is private so that no other fucntion should be able to access root directly
    trienode *root; //starting point of the trie root tree 
    void collectWords(trienode* node, string currentWord, vector<pair<string,int>>& results);  //a helper recursive function 
    // which helps to collect words "suggestions" using DFS 
    void destroy(trienode* node);
    public:
    trie() //constructor
    {
        root = new trienode{}; 
    }
    ~trie()
    {
        destroy(root);
    }
    trie(const trie&) = delete; //stops anyone from copying a trie ovbject 
    trie & operator = (const trie&) = delete;//stops assigning one trie object to another that already exists
    void insert(string word); //inserts letter by letter of the word into the trie 
    vector<string> autocomplete(string prefix,int k =5);
};