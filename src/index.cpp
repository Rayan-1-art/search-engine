#include "search/index.hpp"

#include <algorithm>
#include <cmath>

#include "search/tokenizer.hpp"

std::uint32_t Index::add_document(const std::string& text) {
    const auto id = static_cast<std::uint32_t>(doc_lengths_.size());
    const std::vector<std::string> tokens = tokenize(text);
    std::unordered_map<std::string, std::uint32_t> counts;
    for (const std::string& t : tokens) ++counts[t];
    for (const auto& [term, tf] : counts) postings_[term].push_back({id, tf});
    doc_lengths_.push_back(static_cast<std::uint32_t>(tokens.size()));
    return id;
}

std::vector<SearchResult> Index::search(const std::string& query,
                                        std::size_t limit) const {
    std::unordered_map<std::uint32_t, double> scores;
    const double n = static_cast<double>(doc_lengths_.size());
    for (const std::string& term : tokenize(query)) {
        auto it = postings_.find(term);
        if (it == postings_.end()) continue;
        const double idf = std::log(1.0 + n / static_cast<double>(it->second.size()));
        for (const Posting& p : it->second) scores[p.doc_id] += p.tf * idf;
    }
    std::vector<SearchResult> results;
    results.reserve(scores.size());
    for (const auto& [id, s] : scores) results.push_back({id, s});
    std::sort(results.begin(), results.end(),
              [](const SearchResult& a, const SearchResult& b) {
                  if (a.score != b.score) return a.score > b.score;
                  return a.doc_id < b.doc_id;
              });
    if (results.size() > limit) results.resize(limit);
    return results;
}
