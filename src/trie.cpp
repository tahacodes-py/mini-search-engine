#include <iostream>
#include <vector>
#include "trie.h"
using namespace std;
void trie :: insert(string word)
{
    trienode *current = root; //pointer starting at the root
    for(int i=0; i< word.length();i++)
    {
        int index = word[i] - 'a';  // convert letter to 0-25
        if (current->children[index] == nullptr) //true->letter doesnt exists, have to make a new node and attach it
        {
            trienode *newnode = new trienode;
            for(int j = 0; j < 26; j++)
                newnode->children[j] = nullptr;
            newnode->isEndOfWord = false;
            current->children[index] = newnode;  // attach FIRST
            current = current->children[index];  // move AFTER
// attach to current
        }
        else
        {
            current = current->children[index]; //just move forward to existing node 
        }
    }
    current->isEndOfWord = true; //after the word ends, end of word changes to true
}
vector<string> trie :: autocomplete(string prefix)
{
    vector<string> results;  // empty vector to store suggestions
    trienode* current = root; //for traversing through the array
    for(int i = 0; i < prefix.length(); i++)
    {
        int index = prefix[i] - 'a';
        if(current->children[index] == nullptr)
        {
            return results;  // prefix not found, return empty
        }
        current = current->children[index];  // just move forward
    }
// current is now at the end of the prefix
    collectWords(current, prefix, results);
    return results;
}
void trie ::  collectWords(trienode* node, string currentWord, vector<string>& results)//recursive function 
{
    if(node->isEndOfWord == true)
    {
        results.push_back(currentWord);
    }
    for(int i = 0; i < 26; i++)
    {
        if(node->children[i] != nullptr)
        {
            char letter = 'a' + i;
            collectWords(node->children[i], currentWord + letter, results);
        }
    }
}