#include "hashmap.h"
using namespace std;

hashmap::hashmap(std::size_t initialBuckets)
    : table(initialBuckets, nullptr), uniqueWords(0)
{
}

hashmap::~hashmap()
{
    for (size_t i = 0; i < table.size(); i++)
    {
        Hashnode* node = table[i];
        while (node != nullptr)
        {
            DocEntry* doc = node->doc_list;
            while (doc != nullptr)
            {
                DocEntry* nextDoc = doc->next;
                delete doc;
                doc = nextDoc;
            }
            Hashnode* nextNode = node->next;
            delete node;
            node = nextNode;
        }
    }
}

size_t hashmap::hashfunction(const string& word, size_t bucketCount) const
{
    size_t hash = 0;
    for (size_t i = 0; i < word.size(); i++)
    {
        hash = hash * 31 + static_cast<unsigned char>(word[i]);   // size_t: wraps safely
    }
    return hash % bucketCount;
}

void hashmap::rehash()
{
    size_t newCount = table.size() * 2 + 1;
    vector<Hashnode*> newTable(newCount, nullptr);

    for (size_t i = 0; i < table.size(); i++)
    {
        Hashnode* node = table[i];
        while (node != nullptr)
        {
            Hashnode* nextNode = node->next;                    // save before relinking
            size_t idx = hashfunction(node->word, newCount);
            node->next = newTable[idx];                         // push onto the new chain
            newTable[idx] = node;
            node = nextNode;
        }
    }
    table.swap(newTable);                                       // old vector freed here
}

void hashmap::insert(const string& word, const string& file_name)
{
    if (word.empty() || file_name.empty())
    {
        return;                                                 // nothing to index
    }

    size_t slot = hashfunction(word, table.size());

    Hashnode* temp = table[slot];
    while (temp != nullptr)
    {
        if (temp->word == word)
        {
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
            DocEntry* newDoc = new DocEntry{file_name, 1, temp->doc_list};
            temp->doc_list = newDoc;
            temp->document_count++;
            return;
        }
        temp = temp->next;
    }

    // word is not in the chain: create it
    DocEntry* newDoc = new DocEntry{file_name, 1, nullptr};
    Hashnode* newNode = new Hashnode{word, newDoc, 1, table[slot]};
    table[slot] = newNode;
    uniqueWords++;

    if (uniqueWords > table.size() * 3 / 4)    // load factor > 0.75
    {
        rehash();
    }
}

const Hashnode* hashmap::search(const string& word) const
{
    size_t slot = hashfunction(word, table.size());
    const Hashnode* temp = table[slot];
    while (temp != nullptr)
    {
        if (temp->word == word)
        {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

int hashmap::get_document_count(const string& word) const
{
    const Hashnode* node = search(word);
    if (node == nullptr)
    {
        return 0;
    }
    return node->document_count;
}