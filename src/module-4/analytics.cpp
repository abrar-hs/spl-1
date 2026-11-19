#include "analytics.h"
#include "../module-3/text.h"
#include "../module-3/text_utils.h"
#include "../module-3/sorting.h"
#include "../module-3/summarizer.h"

using namespace std;

m4::Metrics m4::textMetrics(const string& text) {
    Metrics result;
    bool insideWord = false;
    for (unsigned char c : text) {
        if (m3::isLetter(c)) {
            if (!insideWord) {
                ++result.words;
            }
            insideWord = true;
        } 
        else {
            insideWord = false;
        }
    }
    result.sentences = m3::splitSentences(text).size();
    if (result.sentences > 0) {
        result.averageWords = static_cast<double>(result.words) / result.sentences;
    }
    const double wordsPerMinute = 200;
    result.readingMinutes = result.words / wordsPerMinute;
    return result;
}

vector<m4::Keyword> m4::topKeywords(const string& text, int limit) {
    vector<Keyword> counts;
    for (const string& word : m3::tokenize(text)) {
        size_t i = 0;
        while (i < counts.size() && counts[i].word != word) {
            ++i;
        }
        if (i == counts.size()) {
            counts.push_back({word, 1});
        }
        else {
            ++counts[i].count;
        }
    }

    vector<m3::Index> order;
    for (m3::Index i = 0; i < counts.size(); ++i) {
        order.push_back(i);
    }
    m3::mergeSortIndices(order, [&counts](m3::Index a, m3::Index b) {
        if (counts[a].count == counts[b].count) {
            return counts[a].word < counts[b].word;
        }
        return counts[a].count > counts[b].count;
    });

    vector<Keyword> result;
    for (int i = 0; i < limit && static_cast<size_t>(i) < order.size(); ++i) {
        result.push_back(counts[order[i]]);
    }
    return result;
}

m4::Comparison m4::compareNotes(const string& first, const string& second) {
    if (m3::tokenize(first).empty() || m3::tokenize(second).empty()) {
        return {};
    }
    return {true, m3::compareTexts(first, second)};
}
