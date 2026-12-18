#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <filesystem>
#include <chrono>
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

    // --- Benchmark: index build time ---
    auto buildStart = chrono::steady_clock::now();
    int n = Read_Folder("data", h, t, docs);
    auto buildEnd = chrono::steady_clock::now();
    double buildMs = chrono::duration<double, milli>(buildEnd - buildStart).count();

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
    fileWordCount.reserve(docs.size() * 2);
    for (size_t i = 0; i < docs.size(); i++)
    {
        fileWordCount[docs[i].filename] = docs[i].wordCount;
    }

    // --- Startup stats (great for README / viva) ---
    cout << "Indexed " << n << " files, " << h.size() << " unique words." << endl;
    cout << "Build time: " << buildMs << " ms" << endl;
    cout << "Buckets: " << h.bucket_count()
         << " | Load factor: " << h.load_factor() << endl;
    cout << "Type a search (several words = AND), or 'exit' to quit." << endl;

    string line;
    while (true)
    {
        cout << "\n> ";
        if (!getline(cin, line))
        {
            break;                                   // input closed
        }

        // FIX: use Tokenize so queries split identically to indexing
        // ("well-known" -> "well", "known"; "don't" -> "dont")
        vector<string> words = Tokenize(line);
        if (words.empty())
        {
            continue;
        }

        // 'exit', 'Exit', 'exit!' all quit (Tokenize lowercases + strips punctuation)
        if (words.size() == 1 && words[0] == "exit")
        {
            break;
        }

        // --- Benchmark: per-query latency ---
        auto qStart = chrono::steady_clock::now();
        vector<ScoredDoc> r = computeTfIdfMulti(words, h, docs, fileWordCount);
        auto qEnd = chrono::steady_clock::now();
        double qMs = chrono::duration<double, milli>(qEnd - qStart).count();

        if (r.empty())
        {
            cout << "No results. (" << qMs << " ms)" << endl;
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

        // FIX: use getTopK(10) instead of getSorted() + manual slice
        vector<ScoredDoc> sorted = tree.getTopK(10);

        for (size_t i = 0; i < sorted.size(); i++)
        {
            cout << (i + 1) << ". "
                 << fs::path(sorted[i].file_name).filename().string()
                 << "  (score " << sorted[i].score << ")" << endl;
        }
        cout << "(" << qMs << " ms, " << sorted.size() << " result"
             << (sorted.size() == 1 ? "" : "s") << ")" << endl;
    }
    return 0;
}