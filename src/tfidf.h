#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include "hashmap.h"
#include "file_reader.h"

struct ScoredDoc
{
    std::string file_name;
    double score;
};

// Single-term TF-IDF. Returns one ScoredDoc per file containing `word`.
// `fileWordCount` maps filename -> total indexed words in that file (build it once).
// IDF is smoothed: log((N + 1) / (df + 1)) + 1, so a word found in every file
// still gets a positive score.
std::vector<ScoredDoc> computeTfIdf(const std::string& word,
                                    const hashmap& h,
                                    const std::vector<DocInfo>& docs,
                                    const std::unordered_map<std::string, int>& fileWordCount);

// Multi-term TF-IDF with AND semantics: each term is cleaned, empty and duplicate
// terms are dropped, and only documents containing EVERY remaining term are
// returned. A document's score is the sum of its per-term scores.
std::vector<ScoredDoc> computeTfIdfMulti(const std::vector<std::string>& words,
                                         const hashmap& h,
                                         const std::vector<DocInfo>& docs,
                                         const std::unordered_map<std::string, int>& fileWordCount);

// Lowercase + keep only a-z. Used on each query term.
std::string cleanQuery(const std::string& raw);