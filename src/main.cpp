#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "search/index.hpp"

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "usage: search <docs.txt> <query...>\n";
        return 1;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << "\n";
        return 1;
    }
    Index index;
    std::vector<std::string> docs;
    std::string line;
    while (std::getline(in, line)) {
        index.add_document(line);
        docs.push_back(line);
    }
    std::string query;
    for (int i = 2; i < argc; ++i) {
        if (i > 2) query += ' ';
        query += argv[i];
    }
    for (const SearchResult& r : index.search(query)) {
        std::cout << r.score << "\t" << docs[r.doc_id] << "\n";
    }
    return 0;
}
