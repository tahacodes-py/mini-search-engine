#pragma once //tells the compiler to include this file only once even if it is called multiple times 
#include <string>
using namespace std;
struct DocEntry
{
    string filename;
    int frequency;
    DocEntry *next;
};
struct Hashnode
{
    string word;
    DocEntry *doc_list;
    int document_count;
    Hashnode *next;
};
class hashmap
{
    private:
    Hashnode* array[1000];
    int hashfunction(string word);
    public:
    void insert(string word, string file_name);
    Hashnode* search(string word);
    int get_document_count(string word);
};