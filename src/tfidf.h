//tf idf basically gives the relevance score to each file 
//TF=(term frequency) = TF = times the word appears in the file / total words in the file
//how much file talks about the word 

//IDF (inverse document frequency): how special is the word across all files
// IDF = log(total files / files containing the word)
#pragma once
#include <string>
#include <vector>
#include "hashmap.h"
#include "file_reader.h"
struct ScoredDoc //struct to store 
//the file name and the relevancy score 
{
    string file_name;
    double score;
};
vector<ScoredDoc> computeTfIdf( string word, hashmap& h, vector<DocInfo>& docs ); //fucntion to compute
//if/idf