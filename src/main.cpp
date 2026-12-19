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

static int findMissingTerm(const vector<string>& words, const hashmap& h)
{
    for (size_t i = 0; i < words.size(); i++)
    {
        if (h.get_document_count(words[i]) == 0)
            return static_cast<int>(i);
    }
    return -1;
}

int main(int argc, char** argv)
{
    string folder = (argc > 1) ? argv[1] : "data";

    hashmap h;
    trie t;
    vector<DocInfo> docs;

    auto buildStart = chrono::steady_clock::now();
    int n = Read_Folder(folder, h, t, docs);
    auto buildEnd = chrono::steady_clock::now();
    double buildMs = chrono::duration<double, milli>(buildEnd - buildStart).count();

    if (n < 0)
    {
        cout << "could not open folder '" << folder << "'\n";
        return 1;
    }
    if (n == 0)
    {
        cout << "no .txt files found in '" << folder << "'\n";
        return 1;
    }

    unordered_map<string, int> fileWordCount;
    fileWordCount.reserve(docs.size() * 2);
    long long totalWords = 0;
    for (size_t i = 0; i < docs.size(); i++)
    {
        fileWordCount[docs[i].filename] = docs[i].wordCount;
        totalWords += docs[i].wordCount;
    }

    cout << "Indexed " << n << " files, " << h.size() << " unique words, "
         << totalWords << " total words.\n";
    cout << "Build time: " << buildMs << " ms\n";
    cout << "Buckets: " << h.bucket_count() << " | Load factor: " << h.load_factor() << "\n";
    cout << "Commands: :ac <prefix> (autocomplete), :quit (exit)\n";
    cout << "Search: type words (AND semantics).\n";

    string line;
    while (true)
    {
        cout << "\n> ";
        if (!getline(cin, line))
            break;

        if (line == ":quit" || line == ":q")
            break;

        if (line.rfind(":ac ", 0) == 0)
        {
            string prefix = line.substr(4);
            auto sugg = t.autocomplete(prefix, 10);
            cout << "Autocomplete('" << prefix << "'): ";
            if (sugg.empty())
                cout << "(none)";
            else
                for (size_t i = 0; i < sugg.size(); i++)
                    cout << sugg[i] << (i + 1 < sugg.size() ? ", " : "");
            cout << "\n";
            continue;
        }

        vector<string> words = Tokenize(line);
        if (words.empty())
            continue;

        auto qStart = chrono::steady_clock::now();
        vector<ScoredDoc> r = computeTfIdfMulti(words, h, docs, fileWordCount);

        vector<ScoredDoc> sorted;
        if (!r.empty())
        {
            avltree tree;
            for (const auto& s : r)
                tree.insert(s);
            sorted = tree.getTopK(10);
        }
        auto qEnd = chrono::steady_clock::now();
        double qMs = chrono::duration<double, milli>(qEnd - qStart).count();

        if (sorted.empty())
        {
            int missing = findMissingTerm(words, h);
            if (missing == -1)
            {
                cout << "No single document contains all query terms. (" << qMs << " ms)\n";
                continue;
            }
            cout << "No results. (" << qMs << " ms)\n";
            const string& bad = words[missing];
            auto sugg = t.autocomplete(bad, 5);
            if (!sugg.empty())
            {
                cout << "Did you mean: ";
                for (size_t i = 0; i < sugg.size(); i++)
                    cout << sugg[i] << (i + 1 < sugg.size() ? ", " : "");
                cout << "\n";
            }
            continue;
        }

        for (size_t i = 0; i < sorted.size(); i++)
        {
            cout << (i + 1) << ". "
                 << fs::path(sorted[i].file_name).filename().string()
                 << "  (score " << sorted[i].score << ")\n";
        }
        cout << "(" << qMs << " ms, " << sorted.size() << " result"
             << (sorted.size() == 1 ? "" : "s") << ")\n";
    }
    return 0;
}