#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <filesystem>
#include "hashmap.h"
#include "trie.h"
#include "file_reader.h"
#include "tfidf.h"
#include "avl_tree.h"
using namespace std;
namespace fs = std::filesystem;

int main()
{
    hashmap h;
    trie t;
    vector<DocInfo> docs;

    int n = Read_Folder("data", h, t, docs);
    if (n < 0)
    {
        cout << "could not open folder 'data'" << endl;
        return 1;
    }
    if (n == 0)
    {
        cout << "no .txt files found in 'data'" << endl;
        return 1;
    }

    // filename -> total words, built once so TF-IDF doesn't scan docs
    unordered_map<string, int> fileWordCount;
    for (size_t i = 0; i < docs.size(); i++)
    {
        fileWordCount[docs[i].filename] = docs[i].wordCount;
    }

    cout << "Indexed " << n << " files, " << h.size() << " unique words." << endl;
    cout << "Type a search (several words = AND), or 'exit' to quit." << endl;

    string line;
    while (true)
    {
        cout << "\n> ";
        if (!getline(cin, line))
        {
            break;                                   // input closed
        }

        // split the line on spaces
        vector<string> words;
        istringstream iss(line);
        string w;
        while (iss >> w)
        {
            words.push_back(w);
        }
        if (words.empty())
        {
            continue;
        }

        // 'exit', 'Exit' and 'exit ' all quit
        if (words.size() == 1 && cleanQuery(words[0]) == "exit")
        {
            break;
        }

        vector<ScoredDoc> r = computeTfIdfMulti(words, h, docs, fileWordCount);

        if (r.empty())
        {
            cout << "No results." << endl;
            vector<string> sugg = t.autocomplete(words.back());
            if (!sugg.empty())
            {
                cout << "Suggestions: ";
                for (size_t i = 0; i < sugg.size(); i++)
                {
                    cout << sugg[i] << (i + 1 < sugg.size() ? ", " : "");
                }
                cout << endl;
            }
            continue;
        }

        // the AVL tree does the ranking
        avltree tree;
        for (size_t i = 0; i < r.size(); i++)
        {
            tree.insert(r[i]);
        }
        vector<ScoredDoc> sorted = tree.getSorted();   // highest score first

        for (size_t i = 0; i < sorted.size() && i < 10; i++)
        {
            cout << (i + 1) << ". "
                 << fs::path(sorted[i].file_name).filename().string()
                 << "  (score " << sorted[i].score << ")" << endl;
        }
    }
    return 0;
}