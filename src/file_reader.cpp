#include <iostream>
#include "file_reader.h"
#include <filesystem>
#include <cctype>
#include<fstream>
#include <vector>
using namespace std;
namespace fs = std::filesystem;
string CleanWord(string word)
{
    string word1;
    for(size_t i=0; i< word.size(); i++)
    {
        unsigned char c = word[i];
        if(isalpha(static_cast<unsigned char>(c))) //tocheck is the string contains and alphabet
        {
            word1 += static_cast<char>(tolower(c)); //adding lower case letter to the new string 
        }
        else
        {
            continue;
        }
    }
    return word1;
}
bool Read_File(string File_Path, hashmap& h, trie& hs, vector<DocInfo>& docs) // vector of Document info added which 
//is treated like an ectra parameter 
{
    ifstream file(File_Path);
    if (!file.is_open())
    {
        return false;
    }
    int wordCount = 0; // NEW: counts only words that get indexed
    string token;
    while (file >> token)
    {
        string clean = CleanWord(token);
        if (clean.empty())
        {
            continue;
        }
        h.insert(clean, File_Path);
        hs.insert(clean);
        wordCount++; // NEW: one more indexed word
    }
    docs.push_back({File_Path, wordCount}); // NEW: save this file's total
    return true;
}
int Read_Folder(string folder_path, hashmap& h, trie& t, vector<DocInfo>& docs) // CHANGED: extra parameter
{
    if (!fs::exists(folder_path) || !fs::is_directory(folder_path))
    {
        return -1;
    }

    int count = 0;
    for (const auto& entry : fs::directory_iterator(folder_path))
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt")
        {
            continue;
        }
        if (Read_File(entry.path().string(), h, t, docs)) // CHANGED: pass docs through
        {
            count++;
        }
    }
    return count;
}
//tells total words per dcoument for TF/IDF file