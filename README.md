# Flashcard Quiz

A simple command-line flashcard quiz application written in C.

## Features

- Load flashcards from a text file
- Randomized question order
- Case-insensitive answer checking
- Score tracking
- Simple text-based interface

## Building

```bash
make
```

## Running

```bash
./flashcard-quiz
```

Or use the Makefile shortcut:

```bash
make run
```

## Flashcard File Format

The application reads flashcards from `flashcards.txt` by default. Each flashcard should be on a separate line with the question and answer separated by a pipe character (`|`):

```
Question text | Answer text
```

Example:

```
What is the capital of France? | Paris
What is 2 + 2? | 4
```

- Lines starting with `#` are treated as comments
- Empty lines are ignored
- Leading and trailing whitespace is automatically trimmed

## Project Structure

- `main.c` - Entry point and main program logic
- `flashcard.h` - Header file with data structures and function declarations
- `flashcard.c` - Implementation of flashcard loading and quiz logic
- `flashcards.txt` - Sample flashcard data file
- `Makefile` - Build configuration

## Customization

You can edit `flashcards.txt` to add your own questions and answers. The application supports up to 100 flashcards.

## Cleaning Build Files

```bash
make clean
```
