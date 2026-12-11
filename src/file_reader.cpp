#include <iostream>
#include "file_reader.h"
#include <cctype>
#include<fstream>
#include <vector>
using namespace std;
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
bool Read_File(string File_Path,hashmap& h,trie &hs) //reads and adds every word in the hashmap 
{
    ifstream file(File_Path); //opening a file using fstream
    if (!file.is_open()) //to bascially check that the file has actually opened
    {
        return false;
    }
    string token;
    while (file >> token) //loooping through the 
        {
            string clean = CleanWord(token);
            if (clean.empty()) //basically skips empty results 
            {
                continue;
            }
            h.insert(clean, File_Path);//after cleaning, insert the word into hashmap 
            hs.insert(clean); //ading clean word to trie as well 
        }
        //after inserting since the process is done, we will return true 
        return true;
}