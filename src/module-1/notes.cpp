#include "notes.h"
#include <fstream>
#include <filesystem>


using namespace std;

static bool validFilename(const string& filename) {
    const string allowed = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-.";
    return !filename.empty() && filename != "." && filename != ".." && filename.find_first_not_of(allowed) == string::npos;
}

bool m1::loadCatalog(vector<Note>& notes, string& error) {
    notes.clear();
    error.clear();
    ifstream input("notes.txt");
    if (!input) {
        ofstream create("notes.txt", ios::app);
        if (!create) {
            error = "Could not open the note catalog.";
            return false;
        }
        return true;
    }

    string line;
    while (getline(input, line)) {
        if (line.empty()) {
            continue;
        }
        size_t separator = line.find('|');
        if (separator == string::npos || !validFilename(line.substr(0, separator))) {
            error = "Invalid entry in notes.txt.";
            return false;
        }
        Note note;
        note.filename = line.substr(0, separator);
        size_t start = separator + 1;
        while (start < line.size()) {
            size_t end = line.find(',', start);
            if (end == string::npos) {
                end = line.size();
            }
            note.tags.push_back(line.substr(start, end - start));
            start = end + 1;
        }
        notes.push_back(note);
    }
    if (!input.eof()) {
        error = "Could not read the note catalog.";
        return false;
    }
    return true;
}

static bool saveCatalog(const vector<m1::Note>& notes, string& error) {
    ofstream output("notes.txt");
    for (const m1::Note& note : notes) {
        output << note.filename << '|';
        string separator;
        for (const string& tag : note.tags) {
            output << separator << tag;
            separator = ",";
        }
        output << '\n';
    }
    output.close();
    if (!output) {
        error = "Could not save the note catalog.";
        return false;
    }
    return true;
}

static int findNote(const vector<m1::Note>& notes, const string& filename) {
    for (size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].filename == filename) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static bool writeText(const string& filename, const string& text, string& error) {
    if (text.size() > 20000) {
        error = "Please use a note with at most 20,000 bytes.";
        return false;
    }
    ofstream output("notes/" + filename, ios::binary);
    output << text;
    output.close();
    if (!output) {
        error = "Could not save the note. Make sure the notes folder exists.";
        return false;
    }
    return true;
}

bool m1::readNote(const string& filename, string& text, string& error) {
    vector<Note> notes;
    text.clear();
    if (!loadCatalog(notes, error)) {
        return false;
    }
    if (findNote(notes, filename) < 0) {
        error = "That note is not registered.";
        return false;
    }
    ifstream input("notes/" + filename, ios::binary);
    if (!input) {
        error = "Could not open the note.";
        return false;
    }
    char c;
    while (input.get(c)) {
        if (text.size() == 20000) {
            error = "Please use a note with at most 20,000 bytes.";
            return false;
        }
        text += c;
    }
    if (!input.eof()) {
        error = "Could not read the note.";
        return false;
    }
    return true;
}

bool m1::createNote(const string& filename, const string& text, string& error) {
    vector<Note> notes;
    if (!loadCatalog(notes, error)) {
        return false;
    }
    if (!validFilename(filename)) {
        error = "Use only letters, digits, dots, underscores, and hyphens in the filename.";
        return false;
    }
    ifstream existing("notes/" + filename);
    if (findNote(notes, filename) >= 0 || existing.is_open()) {
        error = "That filename already exists. Choose another name.";
        return false;
    }
    if (!writeText(filename, text, error)) {
        return false;
    }
    notes.push_back({filename, {}});
    if (!saveCatalog(notes, error)) {
        error = "The note was saved, but its catalog entry could not be saved.";
        return false;
    }
    return true;
}

bool m1::editNote(const string& filename, const string& text, string& error) {
    string current;
    if (!readNote(filename, current, error)) {
        return false;
    }
    return writeText(filename, text, error);
}

bool m1::addTag(const string& filename, string tag, string& error) {
    vector<Note> notes;
    if (!loadCatalog(notes, error)) {
        return false;
    }
    int index = findNote(notes, filename);
    if (index < 0) {
        error = "That note is not registered.";
        return false;
    }
    if (tag.empty()) {
        error = "Enter a non-empty tag.";
        return false;
    }
    const string allowed = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-";
    if (tag.find_first_not_of(allowed) != string::npos) {
        error = "Use only letters, digits, underscores, and hyphens in a tag.";
        return false;
    }
    for (char& c : tag) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    for (const string& existing : notes[index].tags) {
        if (existing == tag) {
            error = "That tag is already attached to the note.";
            return false;
        }
    }
    notes[index].tags.push_back(tag);
    return saveCatalog(notes, error);
}

bool m1::moveNoteToTrash(const string& filename, string& error) {
    vector<Note> notes;
    if (!loadCatalog(notes, error)) {
        return false;
    }
    int index = findNote(notes, filename);
    if (index < 0) {
        error = "That note is not registered.";
        return false;
    }

    const string source = "notes/" + filename;
    const string destination = "trash/" + filename;
    error_code fileError;
    if (!filesystem::is_regular_file(filesystem::symlink_status(source, fileError))) {
        error = "Could not find the note file.";
        return false;
    }

    const auto destinationStatus = filesystem::symlink_status(destination, fileError);
    if (filesystem::exists(destinationStatus)) {
        error = "A file with that name is already in the trash.";
        return false;
    }
    if (fileError && fileError != errc::no_such_file_or_directory) {
        error = "Could not check the destination in the trash folder.";
        return false;
    }

    vector<Note> remaining = notes;
    remaining.erase(remaining.begin() + index);
    if (!saveCatalog(remaining, error)) {
        return false;
    }
    filesystem::rename(source, destination, fileError);
    if (!fileError) {
        return true;
    }
    if (!saveCatalog(notes, error)) {
        error = "Could not move the note or restore its catalog entry.";
        return false;
    }
    error = "Could not move the note. Make sure the trash folder exists.";
    return false;
}

bool m1::listTrash(vector<string>& filenames, string& error) {
    filenames.clear();
    error_code fileError;
    filesystem::directory_iterator entry("trash", fileError);
    const filesystem::directory_iterator end;
    while (!fileError && entry != end) {
        if (filesystem::is_regular_file(entry->symlink_status(fileError))) {
            const string filename = entry->path().filename().string();
            if (validFilename(filename)) {
                filenames.push_back(filename);
            }
        }
        if (!fileError) {
            entry.increment(fileError);
        }
    }
    if (fileError) {
        error = "Could not list the trash. Make sure the trash folder exists.";
        return false;
    }
    return true;
}

bool m1::deleteFromTrash(const string& filename, string& error) {
    if (!validFilename(filename)) {
        error = "Enter a valid note filename.";
        return false;
    }
    const string path = "trash/" + filename;
    error_code fileError;
    if (!filesystem::is_regular_file(filesystem::symlink_status(path, fileError))) {
        error = "That file is not in the trash.";
        return false;
    }
    if (!filesystem::remove(path, fileError)) {
        error = "Could not delete the file from the trash.";
        return false;
    }
    return true;
}
