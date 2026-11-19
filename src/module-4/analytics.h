#ifndef ANALYTICS_H
#define ANALYTICS_H

#include <string>
#include <vector>

namespace m4 {
    struct Metrics {
        std::size_t words = 0;
        std::size_t sentences = 0;
        double averageWords = 0;
        double readingMinutes = 0;
    };

    struct Keyword {
        std::string word;
        int count = 0;
    };

    struct Comparison {
        bool hasWords = false;
        double score = 0;
    };

    Metrics textMetrics(const std::string& text);
    std::vector<Keyword> topKeywords(const std::string& text, int limit = 5);
    Comparison compareNotes(const std::string& first, const std::string& second);
}

#endif