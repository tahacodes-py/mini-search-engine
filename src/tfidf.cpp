#include <cctype>
#include <cmath>
#include <algorithm>
#include <unordered_set>
#include "tfidf.h"

// ---------- query cleaning ----------

std::string cleanQuery(const std::string& raw)
{
    std::string out;
    out.reserve(raw.size());
    for (char ch : raw)
    {
        unsigned char uc = static_cast<unsigned char>(ch);
        if (std::isalpha(uc))
            out.push_back(static_cast<char>(std::tolower(uc)));
    }
    return out;
}

// ---------- internal helper ----------

// Smoothed IDF: avoids log(1) = 0 when df == N, and avoids negative values.
static double idfValue(double N, double df)
{
    return std::log((N + 1.0) / (df + 1.0)) + 1.0;
}

// Function words skipped during multi-term queries so they don't dominate
// ranking (with smoothed IDF, df == N gives weight 1.0, not 0).
static bool isStopWord(const std::string& w)
{
    static const std::unordered_set<std::string> stop = {
        "the", "a", "an", "and", "or", "but", "if", "in", "on", "at", "to", "for",
        "of", "with", "by", "from", "is", "was", "are", "were", "be", "been", "being",
        "it", "its", "this", "that", "these", "those", "as", "he", "she", "they",
        "we", "you", "i", "his", "her", "their", "our", "my", "me", "him", "them",
        "have", "has", "had", "not", "no", "so", "up", "out", "do", "did", "which",
        "who", "what", "when", "where", "why", "how", "will", "would", "shall", "should",
        "can", "could", "may", "might", "must", "there", "here", "than", "then", "also",
        "very", "just", "about", "into", "over", "after", "before", "between"
    };
    return stop.count(w) > 0;
}

// ---------- single-term TF-IDF ----------

std::vector<ScoredDoc> computeTfIdf(const std::string& word,
                                    const hashmap& h,
                                    const std::vector<DocInfo>& docs,
                                    const std::unordered_map<std::string, int>& fileWordCount)
{
    std::vector<ScoredDoc> results;

    std::string q = cleanQuery(word);
    if (q.empty())
        return results;

    const Hashnode* node = h.search(q);
    if (node == nullptr)
        return results;

    const double N   = static_cast<double>(docs.size());
    const double df  = static_cast<double>(node->document_count);
    const double idf = idfValue(N, df);

    for (const DocEntry* d = node->doc_list; d != nullptr; d = d->next)
    {
        auto it = fileWordCount.find(d->filename);
        if (it == fileWordCount.end() || it->second <= 0)
            continue;

        double tf = static_cast<double>(d->frequency) / static_cast<double>(it->second);
        results.push_back({d->filename, tf * idf});
    }

    return results;
}

// ---------- multi-term TF-IDF (AND) ----------

std::vector<ScoredDoc> computeTfIdfMulti(const std::vector<std::string>& words,
                                         const hashmap& h,
                                         const std::vector<DocInfo>& docs,
                                         const std::unordered_map<std::string, int>& fileWordCount)
{
    // 1. clean every term, drop empties, separate stop-words and content words
    std::vector<std::string> terms;
    std::vector<std::string> stopOnly;

    for (const std::string& raw : words)
    {
        std::string q = cleanQuery(raw);
        if (q.empty()) continue;
        if (isStopWord(q))
        {
            if (std::find(stopOnly.begin(), stopOnly.end(), q) == stopOnly.end())
                stopOnly.push_back(q);
            continue;
        }
        if (std::find(terms.begin(), terms.end(), q) == terms.end())
            terms.push_back(q);
    }

    // Fallback: if the query is ONLY stop-words, search them instead of
    // falsely reporting "no single document contains all query terms".
    if (terms.empty())
        terms = stopOnly;

    std::vector<ScoredDoc> results;
    if (terms.empty())
        return results;

    // 2. per document: running score and how many distinct terms matched
    struct Acc
    {
        double score = 0.0;
        std::size_t matched = 0;
    };
    std::unordered_map<std::string, Acc> acc;

    for (const std::string& t : terms)
    {
        for (const ScoredDoc& s : computeTfIdf(t, h, docs, fileWordCount))
        {
            Acc& a = acc[s.file_name];
            a.score += s.score;
            a.matched++;
        }
    }

    // 3. keep only documents that matched every term (AND)
    for (const auto& kv : acc)
    {
        if (kv.second.matched == terms.size())
            results.push_back({kv.first, kv.second.score});
    }
    return results;
}