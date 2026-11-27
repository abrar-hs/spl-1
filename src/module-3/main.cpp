#include "summarizer.h"
#include "text.h"
#include "result.h"
#include "../module-1/notes.h"
#include "../module-2/search.h"
#include "../module-4/analytics.h"

#include <fstream>
#include <iostream>

using namespace std;

static m3::Status loadNote(const string& path, string& text) {
    string filename = path;
    if (filename.compare(0, 6, "notes/") == 0 || filename.compare(0, 6, "notes\\") == 0) {
        filename.erase(0, 6);
    }
    if (filename.empty() || filename.find_first_of("/\\:") != string::npos) {
        return {false, "Enter a note filename from the notes folder."};
    }
    string error;
    if (!m1::readNote(filename, text, error)) {
        return {false, error};
    }
    return {};
}

static int summarizeNote(const string& path, vector<string>& lastSummary, string& lastFilename) {
    string text;
    const m3::Status status = loadNote(path, text);
    if (!status.ok) {
        cerr << status.error << '\n';
        return 1;
    }

    const auto sentences = m3::splitSentences(text);
    if (sentences.empty()) {
        cout << "The note is empty.\n";
        return 0;
    }
    if (sentences.size() > 200) {
        cerr << "Please use a note with at most 200 sentences.\n";
        return 1;
    }

    cerr << "Enter your desired summary length (in sentences): ";
    string answer;
    if (!getline(cin, answer)) {
        return 1;
    }

    int summaryLength;
    size_t parsed;
    try {
        summaryLength = stoi(answer, &parsed);
    } catch (...) {
        cerr << "Enter a positive whole number.\n";
        return 1;
    }
    if (summaryLength <= 0 || parsed != answer.size()) {
        cerr << "Enter a positive whole number.\n";
        return 1;
    }

    lastSummary = m3::summarize(sentences, summaryLength);
    lastFilename = path;
    size_t separator = path.find_last_of("/\\");
    if (separator != string::npos) {
        lastFilename = path.substr(separator + 1);
    }

    for (const string& sentence : lastSummary) {
        cout << sentence << '\n';
    }
    return 0;
}

static void exportSummary(const vector<string>& lastSummary, const string& lastFilename) {
    if (lastSummary.empty()) {
        cout << "Generate a summary first.\n";
        return;
    }

    cout << "Enter the output filename: ";
    string filename;
    if (!getline(cin, filename)) {
        return;
    }
    if (filename.empty() || filename == "." || filename == ".." ||
        filename.find_first_of("/\\:") != string::npos ||
        filename.find('\0') != string::npos) {
        cerr << "Enter a filename without a folder path.\n";
        return;
    }

    ifstream existing(filename);
    if (existing.is_open()) {
        cout << "That file already exists. Choose a different filename.\n";
        return;
    }

    ofstream output(filename);
    if (!output) {
        cerr << "Could not create the output file.\n";
        return;
    }
    output << "Summary of " << lastFilename << "\n\n";
    for (const string& sentence : lastSummary) {
        output << sentence << '\n';
    }
    output.close();
    if (!output) {
        cerr << "Could not finish writing the summary.\n";
        return;
    }
    cout << "Summary saved to " << filename << ".\n";
}

static void summarizeMenu(vector<string>& lastSummary, string& lastFilename) {
    while (cin) {
        cout << "\nSummarize a Note\n"
        "1. Summarize\n"
        "2. Export\n"
        "0. Back\n"
        "Choose an option: ";

        string choice;
        if (!getline(cin, choice) || choice == "0") {
            return;
        }
        if (choice == "1") {
            cout << "Enter the note filename: ";
            string path;
            if (!getline(cin, path)) {
                return;
            }
            summarizeNote(path, lastSummary, lastFilename);
        }
        else if (choice == "2") {
            exportSummary(lastSummary, lastFilename);
        }
        else {
            cout << "Choose 1, 2, or 0.\n";
        }
    }
}

static void removeNoteMenu() {
    while (cin) {
        cout << "\nRemove Note\n"
                "1. Move to Trash\n"
                "2. Permanently Delete\n"
                "0. Back\nChoose an option: ";
        string choice;
        if (!getline(cin, choice) || choice == "0") {
            return;
        }
        if (choice != "1" && choice != "2") {
            cout << "Choose 1, 2, or 0.\n";
            continue;
        }
        string error;
        vector<string> trashFiles;
        if (choice == "2") {
            if (!m1::listTrash(trashFiles, error)) {
                cerr << error << '\n';
                continue;
            }
            if (trashFiles.empty()) {
                cout << "Trash is empty.\n";
                continue;
            }
            cout << "Files in Trash:\n";
            for (const string& file : trashFiles) {
                cout << "  " << file << '\n';
            }
        }
        cout << "Enter the note filename: ";
        string filename;
        if (!getline(cin, filename)) {
            return;
        }
        if (choice == "2") {
            bool found = false;
            for (const string& file : trashFiles) {
                if (file == filename) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "That file is not in the trash.\n";
                continue;
            }
            cout << "Permanently delete " << filename << "? (y/N): ";
            string answer;
            if (!getline(cin, answer)) {
                return;
            }
            if (answer != "y" && answer != "Y") {
                cout << "Deletion cancelled.\n";
                continue;
            }
        }
        bool removed = choice == "1" ? m1::moveNoteToTrash(filename, error)
                                     : m1::deleteFromTrash(filename, error);
        if (!removed) {
            cerr << error << '\n';
            continue;
        }
        cout << (choice == "1" ? "Note moved to trash.\n" : "Note permanently deleted.\n");
    }
}

static bool enterNoteText(string& text) {
    cout << "Enter note text. Type END on a separate line to finish:\n";
    string line;
    bool tooLong = false;
    while (getline(cin, line)) {
        if (line == "END") {
            if (tooLong) {
                cerr << "Please use a note with at most 20,000 bytes.\n";
            }
            return !tooLong;
        }
        if (text.size() + line.size() + 1 > 20000) {
            tooLong = true;
        }
        if (!tooLong) {
            text += line + '\n';
        }
    }
    return false;
}

static void manageNotesMenu() {
    while (cin) {
        cout << "\nManage Notes\n"
                "1. List Notes\n"
                "2. Read a Note\n"
                "3. Create a Note\n"
                "4. Edit a Note\n"
                "5. Add Tag\n"
                "6. Remove Note\n"
                "0. Back\nChoose an option: ";
        string choice;
        if (!getline(cin, choice) || choice == "0") {
            return;
        }

        if (choice == "6") {
            removeNoteMenu();
            continue;
        }

        if (choice.size() != 1 || choice[0] < '1' || choice[0] > '5') {
            cout << "Choose an option from the menu.\n";
            continue;
        }

        string error;
        if (choice == "1") {
            vector<m1::Note> notes;
            if (!m1::loadCatalog(notes, error)) {
                cerr << error << '\n';
                continue;
            }
            if (notes.empty()) {
                cout << "No notes found.\n";
            }
            for (size_t i = 0; i < notes.size(); ++i) {
                cout << i + 1 << ". " << notes[i].filename << "\n   Tags: ";
                if (notes[i].tags.empty()) {
                    cout << "None";
                }
                for (size_t j = 0; j < notes[i].tags.size(); ++j) {
                    if (j > 0) {
                        cout << ", ";
                    }
                    cout << notes[i].tags[j];
                }
                cout << '\n';
            }
            continue;
        }

        cout << "Enter note filename: ";
        string filename;
        if (!getline(cin, filename)) {
            return;
        }
        string text;
        if (choice == "2" || choice == "4") {
            if (!m1::readNote(filename, text, error)) {
                cerr << error << '\n';
                continue;
            }
            cout << "Current text:\n" << text << '\n';
            if (choice == "2") {
                continue;
            }
            cout << "The new text will replace the complete note.\n";
            text.clear();
        }
        if (choice == "3" || choice == "4") {
            if (!enterNoteText(text)) {
                continue;
            }
            bool saved = choice == "3"
                ? m1::createNote(filename, text, error)
                : m1::editNote(filename, text, error);
            if (saved) {
                cout << "Note saved.\n";
            }
            else {
                cerr << error << '\n';
            }
        }
        else if (choice == "5") {
            cout << "Enter tag: ";
            string tag;
            if (!getline(cin, tag)) {
                return;
            }
            if (m1::addTag(filename, tag, error)) {
                cout << "Tag added.\n";
            }
            else {
                cerr << error << '\n';
            }
        }
    }
}

static void statisticsMenu() {
    while (cin) {
        cout << "\nView Note Statistics\n"
                "1. Text Metrics\n"
                "2. Top Keywords\n"
                "3. Compare Notes\n"
                "0. Back\n"
                "Choose an option: ";
        string choice;
        if (!getline(cin, choice) || choice == "0") {
            return;
        }
        if (choice != "1" && choice != "2" && choice != "3") {
            cout << "Choose 1, 2, 3, or 0.\n";
            continue;
        }

        cout << "Enter the note filename: ";
        string path;
        if (!getline(cin, path)) {
            return;
        }
        string text;
        const m3::Status status = loadNote(path, text);
        if (!status.ok) {
            cerr << status.error << '\n';
            continue;
        }

        if (choice == "1") {
            const m4::Metrics metrics = m4::textMetrics(text);
            cout << "Words: " << metrics.words << '\n'
                 << "Sentences: " << metrics.sentences << '\n'
                 << "Average words per sentence: " << metrics.averageWords << '\n'
                 << "Estimated reading time: " << metrics.readingMinutes << " minutes\n";
        }
        else if (choice == "2") {
            const auto keywords = m4::topKeywords(text);
            if (keywords.empty()) {
                cout << "No keywords found after word filtering.\n";
            }
            for (const m4::Keyword& keyword : keywords) {
                cout << keyword.word << " - " << keyword.count << '\n';
            }
        }
        else {
            cout << "Enter the second note filename: ";
            string secondPath;
            if (!getline(cin, secondPath)) {
                return;
            }
            string secondText;
            const m3::Status secondStatus = loadNote(secondPath, secondText);
            if (!secondStatus.ok) {
                cerr << secondStatus.error << '\n';
                continue;
            }
            const m4::Comparison comparison = m4::compareNotes(text, secondText);
            if (!comparison.hasWords) {
                cout << "Both notes need words remaining after filtering to compare.\n";
            }
            else {
                cout << "Similarity score: " << comparison.score << '\n';

                if (comparison.score == 0) {
                    cout << "Verdict: No shared words after filtering\n";
                }
                else if (comparison.score < 0.4) {
                    cout << "Verdict: Low word overlap\n";
                }
                else if (comparison.score < 0.8) {
                    cout << "Verdict: Moderate word overlap\n";
                }
                else {
                    cout << "Verdict: High word overlap\n";
                }
            }
        }
    }
}

static void searchNotesMenu() {
    cout << "Enter a word (add * for prefix search): ";
    string query;
    if (!getline(cin, query)) {
        return;
    }

    vector<m2::SearchMatch> matches;
    string error;
    if (!m2::searchNotes(query, matches, error)) {
        cerr << error << '\n';
        return;
    }
    if (matches.empty()) {
        cout << "No matching notes.\n";
        return;
    }
    cout << "Matching notes:\n";
    for (const m2::SearchMatch& match : matches) {
        cout << "  " << match.filename << '\n';
        for (const m2::MatchingLine& line : match.lines) {
            cout << "    Line " << line.number << ": " << line.preview << '\n';
        }
    }
}

int main(int argc, char* argv[]) {
    vector<string> lastSummary;
    string lastFilename;
    if (argc == 2) {
        return summarizeNote(argv[1], lastSummary, lastFilename);
    }
    if (argc != 1) {
        cerr << "Usage: app [note.txt]\n";
        return 1;
    }

    while (cin) {
        cout << "\n#Note Manager & Extractive Summarizer#\n"
                "1. Summarize a Note\n"
                "2. Manage Notes\n"
                "3. Search Notes\n"
                "4. View Note Statistics\n"
                "0. Exit\nChoose an option: ";
        string choice;
        if (!getline(cin, choice) || choice == "0") {
            return 0;
        }
        if (choice == "1") {
            summarizeMenu(lastSummary, lastFilename);
        }
        else if (choice == "2") {
            manageNotesMenu();
        }
        else if (choice == "3") {
            searchNotesMenu();
        }
        else if (choice == "4") {
            statisticsMenu();
        }
        else {
            cout << "Choose an option from the menu.\n";
        }
    }
}
