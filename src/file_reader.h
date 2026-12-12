//what does file reader do?
//opens a particular file,reads one word at a time,cleans each word,and 
// sends each word to trie and hashmap.cpp(records how many times word has appeared)
//trie  adds it to autocomplete tree 
#pragma once
#include <string>
#include <vector>
#include <filesystem> //helps in listing file c++ library
#include "hashmap.h"
#include "trie.h"
using namespace std;
struct DocInfo //bundles 2 facts about a single file 
//1. file name
//2. how many words are there
{
    string filename; //file name
    int wordCount; //word count of that file
};
string CleanWord(string word);
bool Read_File(string File_Path, hashmap& h, trie& hs, vector<DocInfo>& docs);
int Read_Folder(string folder_path, hashmap& h, trie& t, vector<DocInfo>& docs); //it loads every .txt file in a folder into your 
//HashMap and Trie, so you don't have to do it file by file.
//it doesn't load them simultaneously. It goes through them one after another in a loop, calling Read_File on each