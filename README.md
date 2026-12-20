# Inverted_search

# Inverted Search Engine in C

## 📌 Project Overview

The **Inverted Search Engine** is a file-based search application developed using the C programming language. It creates an inverted index for multiple text files, allowing users to search for a word and identify all the files in which that word occurs along with its frequency.

Instead of searching each file individually, the project maintains a database of words and their corresponding file information using a hash table and linked lists.

## 🎯 Objectives

- Create an inverted index for multiple text files.
- Store words along with their file names and word counts.
- Search for a particular word efficiently.
- Display the complete database in a structured format.
- Save the database into a backup file.
- Update the database using an existing backup file and additional input files.
- Validate command-line arguments and input files.

## ✨ Features

The project provides the following operations through a menu-driven interface:

### 1. Create Database
- Reads multiple text files.
- Extracts individual words from the files.
- Creates an inverted index using a hash table.
- Maintains the frequency of each word in different files.

### 2. Display Database
- Displays all indexed words.
- Shows the number of files containing each word.
- Displays the corresponding file names and word frequencies.

### 3. Search Database
- Searches for a user-specified word.
- Displays the files containing that word.
- Shows the occurrence count in each file.

### 4. Save Database
- Saves the created database into a backup file (`backup.txt`).
- Uses a structured format to store words, file counts, file names and word counts.

### 5. Update Database
- Reads an existing backup database.
- Restores the previously saved index.
- Adds information from new input files.
- Updates the database without losing existing indexed information.

### 6. Exit
- Exits the application safely.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Data Structures:** Hash Table, Singly Linked Lists
- **Concepts:** Pointers, Structures, Dynamic Memory Allocation, File Handling, String Manipulation
- **Compiler:** GCC
- **Platform:** Linux / Ubuntu (WSL)

## 🧠 Data Structures Used

### Hash Table
- Uses 27 buckets to organize words based on their first character.
- Uses a hashing technique to determine the appropriate bucket.
- Improves the organization and retrieval of indexed words.

### Main Node
- Stores the indexed word.
- Maintains the number of files containing the word.
- Points to the corresponding sub-nodes.

### Sub Node
- Stores file names.
- Maintains the occurrence count of each word in a particular file.
- Links multiple file records associated with the same word.

### Singly Linked List
- Maintains the list of input file names.
- Helps in managing multiple files during database creation and updating.

## 📂 Project Structure

```text
INVERTED_SEARCH/
│
├── main.c
├── invertedsearch.h
├── valid.c
├── create_database.c
├── display_database.c
├── search_database.c
├── save_database.c
├── update_database.c
├── backup.txt
├── f1.txt
├── f2.txt
└── README.md
```

## ⚙️ Compilation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/venammachelluri/INVERTED_SEARCH.git
```

### Step 2: Navigate to the Project Directory

```bash
cd INVERTED_SEARCH
```

### Step 3: Compile the Source Files

```bash
gcc *.c
```

### Step 4: Run the Executable

```bash
./a.out f1.txt f2.txt
```

You can provide multiple text files as command-line arguments.

## 🔍 Sample Menu

```text
================================
         INVERTED SEARCH
================================
1. Create Database
2. Display Database
3. Search Database
4. Save Database
5. Update Database
6. Exit
================================
Enter your choice:
```

## 🔐 Input Validation

- Validates command-line arguments.
- Checks whether input files exist.
- Rejects empty files.
- Prevents duplicate file names.
- Validates backup file format before updating the database.
- Handles invalid menu choices.

## 📚 Concepts Learned

- Implementation of hash tables.
- Working with multiple linked lists.
- Dynamic memory allocation and deallocation.
- File reading and writing operations.
- String processing and manipulation.
- Command-line argument handling.
- Database creation, searching and updating.
- Memory management using pointers.

## 🚀 Future Enhancements

- Implement case-insensitive searching.
- Support searching for multiple words.
- Improve search performance for large datasets.
- Add support for more file formats.

## 👩‍💻 Author

**Venamma Chelluri**

GitHub: [venammachelluri](https://github.com/venammachelluri)

