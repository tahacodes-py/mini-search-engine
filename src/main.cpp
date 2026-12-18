#include <iostream>
#include <vector>
#include "hashmap.h"
#include "trie.h"
#include "file_reader.h"
#include "tfidf.h"
#include "avl_tree.h"
using namespace std;
int main()
{
    hashmap h;
    trie t;
    vector<DocInfo> docs;
    int n = Read_Folder("data", h, t, docs);
    if (n < 0)
    {
        cout << "could not open folder" << endl;
        return 1;
    }
    cout << "files loaded: " << n << endl;
    for (size_t i = 0; i < docs.size(); i++)
    {
        cout << docs[i].filename << ": " << docs[i].wordCount << endl;
    }
    cout << "apple: " << h.get_document_count("apple") << endl;
    cout << "cat: " << h.get_document_count("cat") << endl;
    cout << "bird: " << h.get_document_count("bird") << endl;
    vector<string> results = t.autocomplete("app");
    for (size_t i = 0; i < results.size(); i++)
    {
        cout << results[i] << endl;
    }

    vector<ScoredDoc> r = computeTfIdf("apple", h, docs);
    for (size_t i = 0; i < r.size(); i++)
    {
        cout << r[i].file_name << ": " << r[i].score << endl;
    }
    avltree tree;
    for (size_t i = 0; i < r.size(); i++)
    {
        tree.insert(r[i]);
    }
    vector<ScoredDoc> sorted = tree.getSorted();
    for (size_t i = 0; i < sorted.size(); i++)
    {
        cout << sorted[i].file_name << ": " << sorted[i].score << endl;
    }
    return 0;   // always the LAST line
}