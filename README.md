# search-engine

A small full-text search engine in C++17.

## Features
- Tokenizer: lowercases and splits on non-alphanumeric characters
- Inverted index with posting lists (doc ID, term frequency)
- TF-IDF ranking (OR semantics across query terms)
- CLI: indexes a text file (one document per line) and prints ranked results
- Unit tests with GoogleTest

## Build and run
```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/search data/docs.txt "brown fox"
```

## Layout
- `include/search/`, `src/`: library `search_core` (no I/O) and the CLI in `src/main.cpp`
- `tests/`: GoogleTest suites for the tokenizer and the index
- `data/docs.txt`: sample documents

## Scoring
score(doc) = sum over query terms of tf(term, doc) * ln(1 + N / df(term))

## Known limitations
- No stop words or stemming; `don't` is tokenized as `don`, `t`
- No phrase or boolean queries; the index is in memory only
- Not benchmarked yet
