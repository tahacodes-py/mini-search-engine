#include <iostream>
using namespace std;
struct trienode
{ 
    trienode* children[26]; //array for 26 alphabets
    bool isEndOfWord;
};
class trie
{
    private: //root is private so that no other fucntion should be able to access root directly
    trienode *root; //starting point of the trie root tree 
    public:
    trie() //constructor
    {
        trienode *newnode = new trienode;
        root = newnode; //root assigned to the very first node of the array
        for(int i = 0 ; i < 26 ; i++)
        {
            newnode->children[i]=nullptr;
        }
        newnode->isEndOfWord = false; //initally is false, when the word is complete, it become true
    }
    void insert(string word); //inserts letter by letter of the word into the trie 
    void autocomplete(string prefix); //
};