#ifndef SEARCH_H
#define SEARCH_H

#include <string>
#include <vector>

namespace m2 {
    struct MatchingLine {
        std::string::size_type number;
        std::string preview;
    };

    struct SearchMatch {
        std::string filename;
        std::vector<MatchingLine> lines;
    };

    bool searchNotes(const std::string& query, std::vector<SearchMatch>& matches, std::string& error);
}

#endif
