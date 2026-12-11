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
int Read_Folder(string folder_path, hashmap& h, trie& t)
{
    if (!fs::exists(folder_path) || !fs::is_directory(folder_path)) //to check if the file is actually present or not?
    {
        return -1;
    }

    int count = 0; //return the number of the read txt files 
    for (const auto& entry : fs::directory_iterator(folder_path))
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt")
        { //if the file is not a txt file, let it continue, otherwise loop thru the file
            continue;
        }
        if (Read_File(entry.path().string(), h, t))
        {
            count++; //counts files that were read sucessfully 
        }
    }
    return count;
}