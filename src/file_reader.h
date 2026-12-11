//what does file reader do?
//opens a particular file,reads one word at a time,cleans each word,and 
// sends each word to trie and hashmap.cpp(records how many times word has appeared)
//trie  adds it to autocomplete tree 
#pragma once
#include <string>
#include "hashmap.h"
#include "trie.h"
using namespace std;
string CleanWord(string word);
bool Read_File(string File_Path,hashmap& h,trie &hs);
int Read_Folder(string folder_path, hashmap&, trie& );