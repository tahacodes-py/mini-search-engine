#pragma once
#include <string>
#include <vector>
#include <utility>

struct trienode
{
    trienode* children[26];
    bool isEndOfWord;
    int freq;   // total occurrences of this word across all indexed files

    trienode() : children{}, isEndOfWord(false), freq(0) {}
};

class trie
{
private:
    trienode* root;

    void collectWords(const trienode* node,
                      std::string& currentWord,
                      std::vector<std::pair<std::string, int>>& results) const;

    static void destroy(trienode* node);

public:
    trie() : root(new trienode()) {}

    ~trie() { destroy(root); }

    trie(const trie&) = delete;
    trie& operator=(const trie&) = delete;

    void insert(const std::string& word);
    std::vector<std::string> autocomplete(const std::string& prefix, int k = 5) const;
};