# Note Manager & Extractive Summarizer

A C++17 console application for summarizing and analyzing English plain-text notes.

## Features

### Module 3 — Summarization and Export

- Generate an extractive summary with a user-selected sentence count.
- Rank sentences using TF-IDF, cosine similarity, and LexRank.
- Display selected sentences in their original order.
- Export the latest summary with a heading containing the source filename.

### Module 4 — Note Analytics

- Count words and sentences.
- Calculate average words per sentence.
- Estimate reading time.
- Display the five most frequent keywords.
- Compare two notes and display a similarity score with a word-overlap verdict.

## Build and Run

Open the VS Code terminal inside `src/module-3`. Make sure a working `g++` compiler is installed.

**Windows PowerShell**

```powershell
g++ -std=c++17 *.cpp ../module-4/*.cpp -o app.exe
.\app.exe
```

**Ubuntu**

```bash
g++ -std=c++17 *.cpp ../module-4/*.cpp -o app
./app
```

Rebuild after editing the source files.

## Using the Menu

### Summarize a Note

1. Choose **1. Summarize a Note**.
2. Choose **1. Summarize**.
3. Enter the note filename, such as `note.txt`.
4. Enter your desired summary length in sentences.

The program prints the selected sentences in their original order. If the requested length exceeds the available sentences, it prints them all.

### Export a Summary

After generating a summary through the menu:

1. Choose **2. Export** in the **Summarize a Note** submenu.
2. Enter an output filename, such as `summary.txt`.

The summary is saved in the current working directory. Enter only a filename, without a folder path. Use a new filename to keep existing files.

Example output:

```text
Summary of note.txt

Selected summary sentences...
```

Export saves the most recently generated summary from the current session.

### View Note Statistics

Choose **4. View Note Statistics**, then select an option:

| Option | Output |
| --- | --- |
| Text Metrics | Word count, sentence count, average words per sentence, and estimated reading time. |
| Top Keywords | Up to five keywords with their occurrence counts. |
| Compare Notes | Cosine similarity score and a word-overlap verdict for two notes. |

Reading time assumes **200 words per minute** and is displayed in decimal minutes.

Keywords are converted to lowercase and filtered using an English stop-word list. They are ranked by frequency, with alphabetical order used for ties.

Comparison verdicts are:

| Similarity score | Verdict |
| --- | --- |
| 0 | No shared words after filtering |
| Above 0 and below 0.4 | Low word overlap |
| 0.4 to below 0.8 | Moderate word overlap |
| 0.8 and above | High word overlap |

The verdict gives a simple interpretation of word overlap between the notes.

Choose **0** to return from a submenu or exit from the main menu.

## Summarize Directly

Pass a note filename to skip the menu:

**Windows PowerShell**

```powershell
.\app.exe note.txt
```

**Ubuntu**

```bash
./app note.txt
```

The program asks for the desired sentence count, prints the summary, and exits.

## Source Files

| Folder | File | Purpose |
| --- | --- | --- |
| `src/module-3` | `main.cpp` | Displays menus, loads notes, handles summary input/output and export, and displays analytics. |
| `src/module-3` | `result.h` | Reports success or errors when loading notes. |
| `src/module-3` | `sorting.h` | Provides stable merge sort for ranking sentences and keywords. |
| `src/module-3` | `stopwords.h` | Stores common English words and checks stop-word membership. |
| `src/module-3` | `text_utils.h`, `text_utils.cpp` | Provide character checks and text helpers. |
| `src/module-3` | `text.h`, `text.cpp` | Split text into sentences and tokenize words. |
| `src/module-3` | `summarizer.h`, `summarizer.cpp` | Implement TF-IDF vectors, cosine similarity, LexRank, sentence selection, and text comparison. |
| `src/module-4` | `analytics.h`, `analytics.cpp` | Implement text metrics, keyword frequencies, and note comparison. |

There are **12 source/header files** across these two modules. Module 4 reuses Module 3’s text-processing, sorting, and similarity functions.

## How Summarization Works

1. Split the note into sentences.
2. Convert words to lowercase and remove common stop words for scoring.
3. Build TF-IDF vectors for the sentences.
4. Calculate cosine similarity between sentence pairs.
5. Build a weighted graph using similarities of at least `0.1`.
6. Run 50 LexRank iterations with a damping factor of `0.85`.
7. Select the highest-scoring sentences and return them in their original order.

The summary uses sentences taken directly from the original note.

## Current Status

Single-note summarization, summary export, and note analytics are implemented.

The program supports short English plain-text notes up to **20,000 bytes**, with a maximum of **200 sentences** for summarization.

Note management, searching, removal, multi-note summaries, and tag-based summaries are planned for later development. Existing menu options for unfinished features display `In Progress...`.