#include <iostream>
#include <vector>
#include "hashmap.h"
#include "trie.h"
#include "file_reader.h"
using namespace std;
int main()
{
    // PREDICTIONS:
    // apple count: 
    // cat count:   
    // bird count:  
    // autocomplete("app"): 
    hashmap h;
    trie t;
    int n = Read_Folder("data", h, t);
    if (n < 0)
    {
        cout << "could not open folder" << endl;
        return 1;
    }
cout << "files loaded: " << n << endl;
    cout << "apple: " << h.get_document_count("apple") << endl;
    cout << "cat: " << h.get_document_count("cat") << endl;
    cout << "bird: " << h.get_document_count("bird") << endl;
    vector<string> results = t.autocomplete("app");
    for (size_t i = 0; i < results.size(); i++)
    {
        cout << results[i] << endl;
    }
    return 0;
}