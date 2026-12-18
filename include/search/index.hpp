#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

struct SearchResult {
    std::uint32_t doc_id;
    double score;
};

class Index {
public:
    std::uint32_t add_document(const std::string& text);
    std::vector<SearchResult> search(const std::string& query,
                                     std::size_t limit = 10) const;
    std::size_t num_documents() const { return doc_lengths_.size(); }

private:
    struct Posting {
        std::uint32_t doc_id;
        std::uint32_t tf;
    };
    std::unordered_map<std::string, std::vector<Posting>> postings_;
    std::vector<std::uint32_t> doc_lengths_;
};
