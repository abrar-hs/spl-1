#include "search.h"
#include "../module-1/notes.h"
#include "../module-3/text_utils.h"

using namespace std;

struct IndexEntry {
    string word;
    vector<size_t> noteIds;
};

static bool isSearchCharacter(unsigned char c) {
    return m3::isLetter(c) || m3::isDigit(c);
}

static void addWordToIndex(const string& word, size_t noteId, vector<IndexEntry>& index) {
    for (IndexEntry& entry : index) {
        if (entry.word != word) {
            continue;
        }
        if (entry.noteIds.back() != noteId) {
            entry.noteIds.push_back(noteId);
        }
        return;
    }
    index.push_back({word, {noteId}});
}

static void indexNote(const string& text, size_t noteId, vector<IndexEntry>& index) {
    string word;
    for (unsigned char c : text) {
        if (isSearchCharacter(c)) {
            word += static_cast<char>(m3::toLower(c));
        }
        else if (!word.empty()) {
            addWordToIndex(word, noteId, index);
            word.clear();
        }
    }
    if (!word.empty()) {
        addWordToIndex(word, noteId, index);
    }
}

static bool matchesWord(const string& word, const string& query, bool prefix) {
    if (prefix) {
        return word.substr(0, query.size()) == query;
    }
    return word == query;
}

static bool highlightLine(const string& line, const string& query, bool prefix, string& preview) {
    bool found = false;
    size_t i = 0;
    while (i < line.size()) {
        if (!isSearchCharacter(line[i])) {
            preview += line[i];
            ++i;
            continue;
        }
        size_t start = i;
        while (i < line.size() && isSearchCharacter(line[i])) {
            ++i;
        }
        const string original = line.substr(start, i - start);
        if (matchesWord(m3::lowerAscii(original), query, prefix)) {
            preview += "\x1b[1;33m" + original + "\x1b[0m";
            found = true;
        }
        else {
            preview += original;
        }
    }
    return found;
}

static void findMatchingLines(const string& text, const string& query, bool prefix, vector<m2::MatchingLine>& lines) {
    size_t start = 0;
    size_t number = 1;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == string::npos) {
            end = text.size();
        }
        string line = text.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        string preview;
        if (highlightLine(line, query, prefix, preview)) {
            lines.push_back({number, preview});
        }
        start = end + 1;
        ++number;
    }
}

static bool parseQuery(const string& query, string& word, bool& prefix, string& error) {
    word = m3::lowerAscii(m3::trim(query));
    prefix = false;
    if (!word.empty() && word.back() == '*') {
        prefix = true;
        word.pop_back();
    }
    if (word.empty()) {
        error = "Enter a word to search for.";
        return false;
    }
    return true;
}

static bool buildIndex(const vector<m1::Note>& notes, vector<IndexEntry>& index, string& error) {
    for (size_t noteId = 0; noteId < notes.size(); ++noteId) {
        const string& filename = notes[noteId].filename;
        string text;
        if (!m1::readNote(filename, text, error)) {
            error = filename + ": " + error;
            return false;
        }
        indexNote(text, noteId, index);
    }
    return true;
}

static vector<bool> markMatchingNotes(const vector<IndexEntry>& index, size_t noteCount, const string& word, bool prefix) {
    vector<bool> matched(noteCount, false);
    for (const IndexEntry& entry : index) {
        if (!matchesWord(entry.word, word, prefix)) {
            continue;
        }
        for (size_t noteId : entry.noteIds) {
            matched[noteId] = true;
        }
        if (!prefix) {
            break;
        }
    }
    return matched;
}

static bool collectPreviews(const vector<m1::Note>& notes, const vector<bool>& matched, const string& word, bool prefix, vector<m2::SearchMatch>& matches, string& error) {
    for (size_t noteId = 0; noteId < notes.size(); ++noteId) {
        if (!matched[noteId]) {
            continue;
        }
        m2::SearchMatch match;
        match.filename = notes[noteId].filename;
        string text;
        if (!m1::readNote(match.filename, text, error)) {
            error = match.filename + ": " + error;
            return false;
        }
        findMatchingLines(text, word, prefix, match.lines);
        if (!match.lines.empty()) {
            matches.push_back(match);
        }
    }
    return true;
}

bool m2::searchNotes(const string& query, vector<SearchMatch>& matches, string& error) {
    matches.clear();
    error.clear();

    string word;
    bool prefix = false;
    if (!parseQuery(query, word, prefix, error)) {
        return false;
    }

    vector<m1::Note> notes;
    if (!m1::loadCatalog(notes, error)) {
        return false;
    }

    vector<IndexEntry> index;
    if (!buildIndex(notes, index, error)) {
        return false;
    }

    const vector<bool> matched = markMatchingNotes(index, notes.size(), word, prefix);
    return collectPreviews(notes, matched, word, prefix, matches, error);
}
