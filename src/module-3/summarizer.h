#ifndef SUMMARIZER_H
#define SUMMARIZER_H

#include <string>
#include <vector>

namespace m3 {

    std::vector<std::string> summarize(const std::vector<std::string>& sentences, int count);
    double compareTexts(const std::string& first, const std::string& second);
}

#endif
