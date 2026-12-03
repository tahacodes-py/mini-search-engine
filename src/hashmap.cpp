#include <iostream>
#include "hashmap.h"
#include <string>
using namespace std;
int hashmap:: hashfunction(string word) 
{
    int hash = 0;
    for(size_t i = 0; i < word.length() ; i++)
    {
        hash = (hash * 31 + static_cast<unsigned char>(word[i])) % 1000; //hashing fucntion 
    }
    return hash; //returns the hash integer
}
void hashmap::insert(string word, string file_name)
{
    int slot_num = hashfunction(word);

    // Part B: walk the chain looking for the word
    Hashnode* temp = array[slot_num];
    while (temp != nullptr)
    {
        if (temp->word == word)
        {
            // Part C: word exists, so look for the file in its doc list
            DocEntry* doc = temp->doc_list;
            while (doc != nullptr)
            {
                if (doc->filename == file_name)
                {
                    doc->frequency++;
                    return;
                }
                doc = doc->next;
            }
            // word exists but this file is new for it
            DocEntry* newDoc = new DocEntry();
            newDoc->filename = file_name;
            newDoc->frequency = 1;
            newDoc->next = temp->doc_list;
            temp->doc_list = newDoc;
            temp->document_count++;
            return;
        }
        temp = temp->next;   // outside the if: runs for every non-matching node
    }

    // Part D: loop finished, so the word is not in the chain
    DocEntry* newDoc = new DocEntry();
    newDoc->filename = file_name;
    newDoc->frequency = 1;
    newDoc->next = nullptr;

    Hashnode* newNode = new Hashnode();
    newNode->word = word;
    newNode->doc_list = newDoc;
    newNode->document_count = 1;
    newNode->next = array[slot_num];   // point at the old front of the chain
    array[slot_num] = newNode;         // now become the front
}
Hashnode* hashmap ::search(string word) //returns pointer of the type hashnode
{ //traverses thru the array, finds the word matching the target, returns its pointer 
    int slot_num = hashfunction(word);                  // the first line of insert
    Hashnode* temp = array[slot_num];    // the Part B pointer
    while (temp != nullptr)              // the Part B loop line
    {
        if (temp->word == word)
        {
            return temp;                       // here's the only part that differs
        }
        temp = temp->next;               // the advance line, outside the if
    }
    return nullptr;
}
int hashmap::get_document_count(string word)
{
    Hashnode* node = search(word);       
    if (node == nullptr)                    // the "not found" case, checked FIRST
    {
        return 0 ;              // what number means "no documents"?
    }
    return node->document_count;               // found: which field of the node?
}
