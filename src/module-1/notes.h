#ifndef NOTES_H
#define NOTES_H

#include <string>
#include <vector>

namespace m1 {
    struct Note {
        std::string filename;
        std::vector<std::string> tags;
    };

    bool loadCatalog(std::vector<Note>& notes, std::string& error);
    bool readNote(const std::string& filename, std::string& text, std::string& error);
    bool createNote(const std::string& filename, const std::string& text, std::string& error);
    bool editNote(const std::string& filename, const std::string& text, std::string& error);
    bool addTag(const std::string& filename, std::string tag, std::string& error);
}

#endif
