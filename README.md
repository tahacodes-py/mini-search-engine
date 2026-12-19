<div align="center">

# 🔍 Mini Search Engine

### A from-scratch C++17 search engine with ranked autocomplete and TF-IDF result ranking

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Standard library only](https://img.shields.io/badge/dependencies-STL%20only-2ea44f?style=for-the-badge)
![Corpus](https://img.shields.io/badge/corpus-793K%20words-8250df?style=for-the-badge)
![Course](https://img.shields.io/badge/CS214-Data%20Structures%20%26%20Algorithms-d29922?style=for-the-badge)

[Demo](#-demo) · [Features](#-features) · [Architecture](#-architecture) · [Dataset](#-the-dataset) · [Results](#-what-the-data-showed) · [Quick start](#-quick-start) · [Limitations](#-known-limitations)

</div>

---

## ✨ What is this?

Point it at a folder of `.txt` files and it builds an index in a fraction of a second. After that you can:

- 🔎 **search** with one or several words and get documents ranked by relevance (TF-IDF),
- ⌨️ **autocomplete** any prefix, with suggestions ordered by how often the word occurs in the corpus,
- ⚡ get answers in well under a millisecond, because nothing is rescanned at query time.

The core data structures are implemented by hand: a **chained hash map** (the inverted index), a **trie** (autocomplete) and an **AVL tree** (ranking).

---

## 🎬 Demo

Real session on the five-book corpus described below:

```text
Indexed 5 files, 29429 unique words, 793635 total words.
Build time: 130.997 ms
Buckets: 64639 | Load factor: 0.455282
Commands: :ac <prefix> (autocomplete), :quit (exit)
Search: type words (AND semantics).

> whale
1. pg15.txt  (score 0.0110405)
(0.723476 ms, 1 result)

> lord henry
1. pg174.txt  (score 0.00701971)
2. pg15.txt  (score 0.000372091)
3. pg883.txt  (score 0.00018617)
4. pg39272.txt  (score 3.61445e-05)
(0.004476 ms, 4 results)

> alternating current
1. pg39272.txt  (score 0.0073552)
2. pg15.txt  (score 4.59038e-05)
(0.007149 ms, 2 results)

> whale tesla
No single document contains all query terms. (0.001167 ms)

> :ac whal
Autocomplete('whal'): whale, whales, whaling, whalemen, whaleman, whaler, whalers, whalebone, whalemans, whaleboats

> :ac elec
Autocomplete('elec'): electrostatic, electrical, electronic, electric, electrode, electricity, electromotive, electrodes, electro, electrified
```

---

## 🚀 Features

| | Feature | How it works |
|---|---|---|
| 🧮 | **TF-IDF ranking** | Term frequency × smoothed inverse document frequency, so rare words weigh more than common ones |
| 🔗 | **Multi-word queries** | AND semantics: only documents containing every term are returned; their scores are summed |
| ⌨️ | **Ranked autocomplete** | `:ac <prefix>` walks a trie and returns the most frequent completions first |
| 🌲 | **Self-balancing ranking** | Results go into an AVL tree and are read back highest score first, stopping after the top 10 |
| 📈 | **Growing hash table** | Rehashes automatically when the load factor passes 0.75, so lookups stay fast as the vocabulary grows |
| 🧹 | **Real-world tokenizer** | Lowercases, splits on punctuation, joins apostrophes (including curly `’`), drops 1-letter and over-long tokens |
| 🚫 | **Stop-word handling** | Common function words are ignored in queries (unless the query is made only of them) so they do not dominate the ranking |
| 📂 | **Recursive folder loading** | Indexes every `.txt` / `.TXT` file under the folder, subfolders included |
| ⏱️ | **Built-in benchmarks** | Prints build time, table size, load factor, and the full latency of each query |
| 🧯 | **Memory safe** | Every structure frees what it allocates; copying is disabled so nothing is freed twice |

---

## 🏗️ Architecture

```mermaid
flowchart LR
    subgraph IDX["📥 Indexing (once at startup)"]
        A["data/*.txt"] --> B["Read_Folder<br/>(recursive)"]
        B --> C["Tokenize"]
        C --> D[("Hash map<br/>word → files + counts")]
        C --> E[("Trie<br/>every word + frequency")]
    end
    subgraph QRY["🔎 Querying (every search)"]
        Q["user input"] --> T["Tokenize"]
        T --> F["TF-IDF<br/>AND over all terms"]
        D --> F
        F --> G["AVL tree<br/>ordered by score"]
        G --> R["Top 10 results"]
        Q -. ":ac prefix" .-> E
        E -.-> S["Top suggestions"]
    end
```

### The three data structures

| Structure | Role | Key ideas |
|---|---|---|
| **Hash map** (`hashmap.h/.cpp`) | Inverted index: word → the files containing it, with a count per file | Separate chaining; polynomial hash (×31) on unsigned bytes; starts at 1009 buckets and roughly doubles once the load factor passes 0.75; each word keeps a linked list of `(file, frequency)` entries and a document count |
| **Trie** (`trie.h/.cpp`) | Prefix lookup for autocomplete | 26 children per node; each word-ending node stores how often the word occurs; a DFS collects every word under the prefix, then `partial_sort` keeps the top *k* |
| **AVL tree** (`avl_tree.h/.cpp`) | Orders the scored documents | Rotations keep the height at O(log n); ties on score are broken by file name; an early-stopping reverse in-order walk returns just the top *k* |

### How ranking works

For a term *t* and a document *d*:

$$\text{tf}(t,d)=\frac{\text{occurrences of } t \text{ in } d}{\text{words indexed from } d}\qquad
\text{idf}(t)=\ln\!\frac{N+1}{\text{df}(t)+1}+1$$

$$\text{score}(t,d)=\text{tf}(t,d)\cdot\text{idf}(t)$$

*N* is the number of indexed documents and *df(t)* is the number of documents containing *t*. The `+1` smoothing keeps a word that appears in every document from scoring zero. For a multi-word query the engine drops stop words, keeps only documents that contain **all** remaining terms, and adds up the per-term scores.

### Complexity

*L* = word length, *c* = chain length (about the load factor on average), *d* = documents containing a word, *S* = trie nodes under a prefix, *M* = words under that prefix, *k* = suggestions returned.

| Operation | Time |
|---|---|
| Hash map insert / search | O(L + c) expected; insert is O(1) in the number of documents |
| Trie insert | O(L) |
| Autocomplete | O(L + S + M log k) |
| Score one term | O(d) |
| Rank *d* documents in the AVL tree | O(d log d) to build, O(k) to read the top *k* |

---

## 📚 The dataset

Five books from [Project Gutenberg](https://www.gutenberg.org/), which are public-domain in the United States, free to redistribute, and genuine real-world text rather than hand-made test files. They were picked to be as different from each other as possible, so that the ranking has something to distinguish:

| File | Book | Author | Language | Words indexed | Unique words |
|---|---|---|---|---:|---:|
| [`pg15.txt`](https://www.gutenberg.org/ebooks/15) | *Moby-Dick; or, The Whale* | Herman Melville | English | 212,893 | 17,456 |
| [`pg174.txt`](https://www.gutenberg.org/ebooks/174) | *The Picture of Dorian Gray* | Oscar Wilde | English | 79,330 | 7,164 |
| [`pg883.txt`](https://www.gutenberg.org/ebooks/883) | *Our Mutual Friend* | Charles Dickens | English | 317,539 | 15,295 |
| [`pg39272.txt`](https://www.gutenberg.org/ebooks/39272) | *The Inventions, Researches and Writings of Nikola Tesla* | Thomas Commerford Martin | English | 163,555 | 6,079 |
| [`pg80009.txt`](https://www.gutenberg.org/ebooks/80009) | *Ödlan* | Mikael Lybeck | **Swedish** | 20,318 | 3,623 |
| | **Whole corpus** | | | **793,635** | **29,429** |

What each choice stresses:

- 🐋 **Moby-Dick** – large, with specialised vocabulary (whaling, ships) that appears nowhere else.
- 🎭 **Dorian Gray** – dialogue-heavy prose with recurring character names.
- 📖 **Our Mutual Friend** – the largest file, and full of typographic (curly) apostrophes. About 15,000 of them, which the tokenizer has to handle correctly.
- ⚡ **Tesla** – technical, non-fiction vocabulary (electricity, currents, dynamos), so it should win technical queries.
- 🇸🇪 **Ödlan** – deliberately non-English. A stress test for text the tokenizer was *not* designed for.

---

## 📊 What the data showed

### Index statistics

| Metric | Value |
|---|---|
| Files indexed | 5 |
| Total words indexed | 793,635 |
| Unique words | 29,429 |
| Hash table size after growing from 1,009 | 64,639 buckets |
| Load factor | 0.455 (rehashing keeps it below 0.75) |
| Build time (`-O2`) | ≈ 131 ms |
| Query latency | well under 1 ms |
| Peak memory | ≈ 26 MB |

### Queries and what they prove

| Query | Result | What it shows |
|---|---|---|
| `whale` | Moby-Dick only | Words unique to one book are found in exactly that book |
| `harpoon` | Moby-Dick only | Same, for a rarer word |
| `dorian gray` | Dorian Gray only | Multi-word AND finds the right book |
| `lord henry` | Dorian Gray first, then Moby-Dick, Our Mutual Friend, Tesla | Dorian Gray scores highest because it uses the words most often relative to its length. The other books contain both words *somewhere*; AND is not a phrase search |
| `alternating current` | Tesla first, Moby-Dick second | The technical book wins the technical query |
| `whale tesla` | *No single document contains all query terms* | Both words exist in the index, but never in the same book, and the engine says exactly that |
| `wahle` (typo) | *No results* | A misspelling matches nothing |

### Autocomplete

| Prefix | Top suggestions (most frequent first) |
|---|---|
| `whal` | whale, whales, whaling, whalemen, whaleman |
| `elec` | electrostatic, electrical, electronic, electric, electrode |
| `gutenb` | gutenberg, gutenbergs |

Suggestions come from the whole vocabulary, so `elec` is dominated by the Tesla book and `whal` by Moby-Dick.

### Tokenizer check

The straight and curly apostrophes join words (`don’t` → `dont`), and `dont` really is a word in the index (found in 3 of the 5 books). Without this, `don’t` would split into `don` and `t`, and junk tokens would fill the vocabulary.

### Verification

- `tools/verify.py` is an independent Python re-implementation of the tokenizer and TF-IDF scoring. On this corpus its totals (files, unique words, total words) and every sampled score match the C++ program to six significant digits.
- The program was also built with AddressSanitizer and UndefinedBehaviorSanitizer and run over the whole corpus and a set of queries, with no errors reported.

```bash
python tools/verify.py data "whale" "lord henry" "alternating current"
```

---

## ⚡ Quick start

**1. Get the data.** Download the five books as *Plain Text UTF-8* from the links in the [dataset table](#-the-dataset) and put them in `data/` (or use any folder of `.txt` files).

**2. Build** (needs a C++17 compiler such as g++ 9 or newer):

```bash
# Linux / macOS
g++ -std=c++17 -O2 src/main.cpp src/hashmap.cpp src/trie.cpp src/file_reader.cpp src/tfidf.cpp src/avl_tree.cpp -o search
```

```powershell
# Windows (MinGW g++)
g++ -std=c++17 -O2 -static-libstdc++ -static-libgcc src/main.cpp src/hashmap.cpp src/trie.cpp src/file_reader.cpp src/tfidf.cpp src/avl_tree.cpp -o search.exe
```

**3. Run:**

```bash
./search            # indexes ./data
./search my_folder  # indexes any other folder
```

| Input | What it does |
|---|---|
| `some words` | Ranked search; every word must appear in the document |
| `:ac prefix` | Autocomplete (up to 10 suggestions) |
| `:quit` | Exit |

---

## 🗂️ Project structure

```text
mini-search-engine/
├── data/                  # .txt documents to index
├── tools/
│   └── verify.py          # independent cross-check of the scores
└── src/
    ├── main.cpp           # interactive loop, benchmarks, commands
    ├── hashmap.h/.cpp     # inverted index (chained hash map, rehashing)
    ├── trie.h/.cpp        # autocomplete (frequency-ranked top-k)
    ├── file_reader.h/.cpp # Tokenize, Read_File, Read_Folder
    ├── tfidf.h/.cpp       # single-term and multi-term (AND) TF-IDF
    └── avl_tree.h/.cpp    # self-balancing tree used to rank results
```

<details>
<summary><b>🧠 Design notes (click to expand)</b></summary>

- **Why a hash map *and* a trie?** A hash function scatters `app` and `apple` into unrelated buckets, so a hash map cannot list words by prefix. A trie can, but it does not know which documents a word came from. Each covers the other's weakness.
- **Why rehash?** A fixed table makes chains grow with the vocabulary. Doubling at load factor 0.75 keeps the average chain short.
- **Constant-time document lists.** Files are read one at a time, so if a word already has an entry for the current file, that entry is at the head of its list. `insert` checks only the head instead of walking the list. This relies on `Read_File` indexing a whole file before the next; the contract is stated in `hashmap.h`.
- **Stop words only at query time.** They stay in the index, so they remain searchable and still get autocompleted. They are ignored only when they would dominate a multi-word query.
- **Why an AVL tree for ranking?** It keeps results ordered with guaranteed O(log n) inserts, and the reverse in-order traversal reads the best results first and can stop early.
- **Standard library use.** The index structures are hand-written. TF-IDF uses `std::unordered_map` for filename → word-count lookups and the accumulator in multi-term queries.

</details>

---

## ⚠️ Known limitations

These came straight out of running real data:

- **Project Gutenberg's licence text is indexed too.** Searching `gutenberg` returns all five books, with the shortest one (the Swedish book) ranked first because the boilerplate is a bigger share of it. Indexing only the text between the `*** START OF` and `*** END OF` marker lines would fix it.
- **English only.** In the Swedish book, letters like `å`, `ä`, `ö` are not ASCII, so words split around them (`Ödlan` becomes `dlan`). 2,818 of the 29,429 unique words (about 9.6%) occur only in that one file.
- **Suggestions are completions, not spell-correction.** A mistyped word with nothing after it (`wahle`) gets no suggestion, because no word *starts with* it.
- **AND is not a phrase search.** `lord henry` matches any document containing both words anywhere.
- **No stemming.** `whale`, `whales` and `whaling` are separate words.

### Ideas for next steps

- [ ] Strip Gutenberg headers and footers while reading
- [ ] Edit-distance "did you mean" over the trie
- [ ] Store integer document IDs in the postings instead of file-name strings
- [ ] Phrase queries and OR queries
- [ ] Stemming

---

<div align="center">

**Taha Ahmed** · CS214 Data Structures and Algorithms · Ghulam Ishaq Khan Institute (GIKI)

[github.com/tahacodes-py/mini-search-engine](https://github.com/tahacodes-py/mini-search-engine)

</div>