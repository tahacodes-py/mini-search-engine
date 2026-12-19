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

// Find which query term failed (not in hashmap). Returns index, or -1 if all exist.
static int findMissingTerm(const vector<string>& words, const hashmap& h)
{
    for (size_t i = 0; i < words.size(); i++)
    {
        if (h.get_document_count(words[i]) == 0)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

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

    // --- Startup stats ---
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
            break;
        }

        vector<string> words = Tokenize(line);
        if (words.empty())
        {
            continue;
        }

        if (words.size() == 1 && words[0] == "exit")
        {
            break;
        }

        // --- Benchmark: full query latency (TF-IDF + AVL + Top-K) ---
        auto qStart = chrono::steady_clock::now();

        vector<ScoredDoc> r = computeTfIdfMulti(words, h, docs, fileWordCount);

        vector<ScoredDoc> sorted;
        if (!r.empty())
        {
            avltree tree;
            for (size_t i = 0; i < r.size(); i++)
            {
                tree.insert(r[i]);
            }
            sorted = tree.getTopK(10);
        }

        auto qEnd = chrono::steady_clock::now();
        double qMs = chrono::duration<double, milli>(qEnd - qStart).count();

        if (sorted.empty())
        {
            cout << "No results. (" << qMs << " ms)" << endl;

            int missing = findMissingTerm(words, h);
            const string& prefix = (missing >= 0) ? words[missing] : words.back();

            vector<string> sugg = t.autocomplete(prefix);
            if (!sugg.empty())
            {
                cout << "Suggestions for '" << prefix << "': ";
                for (size_t i = 0; i < sugg.size(); i++)
                {
                    cout << sugg[i] << (i + 1 < sugg.size() ? ", " : "");
                }
                cout << endl;
            }
            continue;
        }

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