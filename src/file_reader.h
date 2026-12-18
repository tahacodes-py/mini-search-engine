#pragma once
#include <string>
#include <vector>
#include "hashmap.h"
#include "trie.h"

// One indexed file: its path and how many words were indexed from it.
struct DocInfo
{
    std::string filename;
    int wordCount;
};

// Splits text into lowercase a-z words. Any non-letter ends a word
// ("well-known" -> well, known). Apostrophes are dropped ("don't" -> dont).
// Used for indexing AND for queries, so the two always agree.
std::vector<std::string> Tokenize(const std::string& text);

// Reads one file into the HashMap and Trie.
// Returns false if the file can't be opened. A file with no indexable words
// is read but NOT added to `docs`, so it doesn't count toward N in IDF.
bool Read_File(const std::string& File_Path, hashmap& h, trie& t, std::vector<DocInfo>& docs);

// Reads every .txt/.TXT file under folder_path (subfolders included).
// Returns how many files were actually indexed (so it equals the number of
// entries added to `docs`), or -1 if the folder can't be opened.
int Read_Folder(const std::string& folder_path, hashmap& h, trie& t, std::vector<DocInfo>& docs);