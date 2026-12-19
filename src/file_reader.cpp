#include <cctype>
#include <filesystem>
#include <fstream>
#include <system_error>
#include "file_reader.h"
using namespace std;
namespace fs = std::filesystem;

vector<string> Tokenize(const string& text)
{
    vector<string> words;
    string current;
    for (size_t i = 0; i < text.size(); i++)
    {
        unsigned char c = static_cast<unsigned char>(text[i]);
        if (isalpha(c))
        {
            current.push_back(static_cast<char>(tolower(c)));
        }
        else if (c == '\'')
        {
            continue;                       // straight apostrophe: join
        }
        else if (c == 0xE2 && i + 2 < text.size() &&
                 static_cast<unsigned char>(text[i + 1]) == 0x80 &&
                 (static_cast<unsigned char>(text[i + 2]) == 0x99 ||
                  static_cast<unsigned char>(text[i + 2]) == 0x98))
        {
            i += 2;                         // UTF-8 curly apostrophe: skip & join
            continue;
        }
        else if (!current.empty())
        {
            if (current.size() > 1 && current.size() <= 40)   // drop 1-letter & >40-letter junk
                words.push_back(current);
            current.clear();
        }
    }
    if (!current.empty() && current.size() > 1 && current.size() <= 40)
        words.push_back(current);
    return words;
}

bool Read_File(const string& File_Path, hashmap& h, trie& t, vector<DocInfo>& docs)
{
    ifstream file(File_Path);
    if (!file.is_open())
    {
        return false;
    }

    int wordCount = 0;
    string line;
    while (getline(file, line))
    {
        for (const string& w : Tokenize(line))
        {
            h.insert(w, File_Path);
            t.insert(w);
            wordCount++;
        }
    }

    if (wordCount > 0)
    {
        docs.push_back({File_Path, wordCount});
    }
    return true;
}

int Read_Folder(const string& folder_path, hashmap& h, trie& t, vector<DocInfo>& docs)
{
    error_code ec;
    if (!fs::is_directory(folder_path, ec) || ec)
    {
        return -1;
    }

    fs::recursive_directory_iterator it(folder_path,
                                        fs::directory_options::skip_permission_denied, ec);
    fs::recursive_directory_iterator end;
    if (ec)
    {
        return -1;
    }

    int count = 0;
    for (; it != end; it.increment(ec))
    {
        if (ec)
        {
            break;
        }
        if (!it->is_regular_file(ec) || ec)
        {
            continue;
        }

        string ext = it->path().extension().string();
        for (char& ch : ext)
        {
            ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        }
        if (ext != ".txt")
        {
            continue;
        }

        size_t before = docs.size();
        if (Read_File(it->path().string(), h, t, docs) && docs.size() > before)
        {
            count++;
        }
    }
    return count;
}