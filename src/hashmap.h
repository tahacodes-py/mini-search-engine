#pragma once
#include <string>
#include <vector>
#include <cstddef>

struct DocEntry
{
    std::string filename;
    int frequency;
    DocEntry* next;
};

struct Hashnode
{
    std::string word;
    DocEntry* doc_list;
    int document_count;
    Hashnode* next;
};

class hashmap
{
private:
    std::vector<Hashnode*> table;      // buckets live on the heap, so the table can grow
    std::size_t uniqueWords;           // how many distinct words are stored

    std::size_t hashfunction(const std::string& word, std::size_t bucketCount) const;
    void rehash();                     // grow the table and re-place every word

public:
    explicit hashmap(std::size_t initialBuckets = 1009);   // 1009 is prime
    ~hashmap();
    hashmap(const hashmap&) = delete;              // a copy would double-free
    hashmap& operator=(const hashmap&) = delete;

    // Precondition: all insertions for a word from the same file arrive
    // consecutively (true because Read_File indexes one file completely
    // before moving to the next). Therefore:
    //   - if the head of doc_list matches file_name -> freq++ (O(1))
    //   - otherwise this file is new for the word   -> prepend new DocEntry (O(1))
    void insert(const std::string& word, const std::string& file_name);

    const Hashnode* search(const std::string& word) const;   // read-only view
    int get_document_count(const std::string& word) const;

    std::size_t size() const { return uniqueWords; }
    std::size_t bucket_count() const { return table.size(); }
    double load_factor() const
    {
        return table.empty() ? 0.0
                             : static_cast<double>(uniqueWords) / table.size();
    }
};