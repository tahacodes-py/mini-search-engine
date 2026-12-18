#include <iostream>
#include<cmath>
#include "tfidf.h"
using namespace std;
vector<ScoredDoc> computeTfIdf(string word, hashmap& h, vector<DocInfo>& docs)
{
    vector<ScoredDoc> results;
    const Hashnode* node = h.search(word);
    if(node == nullptr)
    {
        return results;
    }
    double idf = log((double)docs.size() / node->document_count);
    DocEntry* d = node->doc_list;
    while (d != nullptr)
    {
        int wordCount = 0;
        for (size_t i = 0; i < docs.size(); i++)
        {
            if (docs[i].filename == d->filename)
            {
                wordCount = docs[i].wordCount;   // read it here, inside the loop
            }
        }
        double tf = (double)d->frequency / wordCount;
        results.push_back({d->filename, tf * idf});
        d = d->next;
    }
    return results;
}