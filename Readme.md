# Note Manager & Extractive Summarizer

A C++17 console application for managing, summarizing, and analyzing English plain-text notes.

## Build and run

Open a terminal in the project root, the folder containing `src`. Make sure `notes` and `trash` are beside `src`. Create those two folders if they are missing.

**Windows PowerShell with Clang**

```powershell
clang++ -std=c++17 -static src/module-1/*.cpp src/module-3/*.cpp src/module-4/*.cpp -o app.exe
.\app.exe
```

**Ubuntu with GCC**

```bash
g++ -std=c++17 src/module-1/*.cpp src/module-3/*.cpp src/module-4/*.cpp -o app
./app
```

Run the program from the project root so it can find the note folders. Rebuild after editing the source files.

## Module 1 — Manage Notes

Choose **2. Manage Notes** from the main menu.

| Option | What it does |
| --- | --- |
| List Notes | Shows registered notes and their tags. |
| Read a Note | Displays the contents of a registered note. |
| Create a Note | Saves a new note and registers it in the catalog. |
| Edit a Note | Shows the current text and lets you replace it. The tags are kept. |
| Add Tag | Adds a tag to a registered note. |
| Remove Note | Opens the trash and permanent deletion options. |

Enter just the filename, such as `sorting.txt`. When creating or editing a note, type `END` on a separate line to finish.

The `notes/` folder holds active note files. The program creates `notes.txt` when needed to store their filenames and tags. A catalog entry looks like `sorting.txt|algorithms,study`.

### Remove a note

Choose **6. Remove Note** inside **Manage Notes**.

- **Move to Trash** moves an active note to `trash/` and removes its catalog entry. If Trash already contains a file with that name, the move is cancelled.
- **Permanently Delete** lists the files in Trash and asks which one to delete. Enter `y` to confirm, or press Enter or type `n` to cancel. Only the trashed copy is deleted, even if an active note has the same name.

To recover the text manually, move the file back to `notes/` and register it in `notes.txt`. For example, `sorting.txt|` registers the note without tags. Add any previous tags again if needed.

## Module 3 — Summarize and export

Choose **1. Summarize a Note → 1. Summarize**, enter the note path, and enter the desired number of sentences. For a managed note, use a path such as `notes/sorting.txt`. If you ask for more sentences than the note contains, the program returns all available sentences.

The summarizer builds TF-IDF sentence vectors, compares them with cosine similarity, and connects sentence pairs with a similarity of at least `0.1`. It runs 50 LexRank iterations with a damping factor of `0.85`, then prints the selected sentences in their original order.

To save the latest summary from the current session, choose **2. Export** in the same submenu. Enter an output filename such as `summary.txt`. The file is saved in the project root with a heading such as `Summary of sorting.txt`.

## Module 4 — View Note Statistics

Choose **4. View Note Statistics** and enter a note path such as `notes/sorting.txt`.

| Option | Output |
| --- | --- |
| Text Metrics | Word count, sentence count, average words per sentence, and estimated reading time at 200 words per minute. |
| Top Keywords | Up to five keywords ranked by frequency after removing common English words. |
| Compare Notes | A TF-IDF cosine similarity score and a verdict describing word overlap between two notes. |

## Source files

| Folder | Main files | Purpose |
| --- | --- | --- |
| `src/module-1` | `notes.h`, `notes.cpp` | Note storage, catalog, tags, and removal. |
| `src/module-3` | `main.cpp`, `summarizer.h`, `summarizer.cpp`, `text.h`, `text.cpp` | Menus, summary export, text processing, and sentence ranking. |
| `src/module-4` | `analytics.h`, `analytics.cpp` | Text metrics, keywords, and note comparison. |

The program supports English plain-text notes up to 20,000 bytes and summarizes up to 200 sentences per note. Search, unified summaries, and tag-based summaries are planned work.