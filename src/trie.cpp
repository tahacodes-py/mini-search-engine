#include <algorithm>
#include <cctype>
#include <cstddef>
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

void trie::insert(const string& word)
{
    if (word.empty())
    {
        return;                                   // never mark the root as a word
    }
    for (size_t i = 0; i < word.size(); i++)
    {
        if (word[i] < 'a' || word[i] > 'z')
        {
            return;                               // reject before creating any nodes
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

vector<string> trie::autocomplete(const string& prefix, int k) const
{
    vector<string> out;

    if (prefix.empty() || k <= 0)
    {
        return out;                               // nothing typed -> no suggestions
    }

    string p;
    p.reserve(prefix.size());
    const trienode* current = root;

    for (size_t i = 0; i < prefix.size(); i++)
    {
        char c = static_cast<char>(tolower(static_cast<unsigned char>(prefix[i])));
        if (c < 'a' || c > 'z')
        {
            return out;                           // bad character: no suggestions, no crash
        }
        p.push_back(c);
        current = current->children[c - 'a'];
        if (current == nullptr)
        {
            return out;
        }
    }

    vector<pair<string, int>> found;
    collectWords(current, p, found);

    // higher frequency first, ties broken alphabetically
    auto better = [](const pair<string, int>& a, const pair<string, int>& b)
    {
        if (a.second != b.second)
        {
            return a.second > b.second;
        }
        return a.first < b.first;
    };

    // only the first `take` elements get ordered; the rest are left alone
    size_t take = min(found.size(), static_cast<size_t>(k));
    partial_sort(found.begin(),
                 found.begin() + static_cast<ptrdiff_t>(take),
                 found.end(),
                 better);

    for (size_t i = 0; i < take; i++)
    {
        out.push_back(found[i].first);
    }
    return out;
}

void trie::collectWords(const trienode* node, string& currentWord,
                        vector<pair<string, int>>& results) const
{
    if (node->isEndOfWord)
    {
        results.push_back({currentWord, node->freq});
    }
    for (int i = 0; i < 26; i++)
    {
        if (node->children[i] != nullptr)
        {
            currentWord.push_back(static_cast<char>('a' + i));   // choose
            collectWords(node->children[i], currentWord, results);
            currentWord.pop_back();                              // un-choose (backtrack)
        }
    }
}