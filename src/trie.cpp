#include <algorithm>
#include <cctype>
#include "trie.h"
using namespace std;
void trie::destroy(trienode* node)
{
    if (node == nullptr)
    {
        return;
    }
    for (int i = 0; i < 26; i++)
    {
        destroy(node->children[i]);
    }
    delete node;
}
void trie::insert(string word)
{
    for (size_t i = 0; i < word.size(); i++)
    {
        if (word[i] < 'a' || word[i] > 'z')
        {
            return;                                                                 // reject before creating any nodes
        }
    }
    trienode* current = root;
    for (size_t i = 0; i < word.size(); i++)
    {
        int index = word[i] - 'a';
        if (current->children[index] == nullptr)
        {
            current->children[index] = new trienode();
        }
        current = current->children[index];
    }
    current->isEndOfWord = true;
    current->freq++;
}
vector<string> trie::autocomplete(string prefix, int k)
{
    vector<string> out;
    string p;
    trienode* current = root;
    for (size_t i = 0; i < prefix.size(); i++)
    {
        char c = static_cast<char>(tolower(static_cast<unsigned char>(prefix[i])));
        if (c < 'a' || c > 'z')
        {
            return out;                                                             // bad character: no suggestions, no crash
        }
        p += c;
        current = current->children[c - 'a'];
        if (current == nullptr)
        {
            return out;
        }
    }
    vector<pair<string,int>> found;
    collectWords(current, p, found);
    sort(found.begin(), found.end(), [](const pair<string,int>& a, const pair<string,int>& b)
    {
        if (a.second != b.second)
        {
            return a.second > b.second;                                             // higher frequency first
        }
        return a.first < b.first;                                                   // tie: alphabetical
    });
    for (size_t i = 0; i < found.size() && (int)i < k; i++)
    {
        out.push_back(found[i].first);
    }
    return out;
}
void trie::collectWords(trienode* node, string currentWord, vector<pair<string,int>>& results)
{
    if (node->isEndOfWord)
    {
        results.push_back({currentWord, node->freq});
    }
    for (int i = 0; i < 26; i++)
    {
        if (node->children[i] != nullptr)
        {
            collectWords(node->children[i], currentWord + static_cast<char>('a' + i), results);
        }
    }
}