# 🔍 Inverted Search Engine

<div align="center">

![Inverted Search](https://img.shields.io/badge/Inverted%20Search-Engine-purple?style=for-the-badge&logo=elasticsearch&logoColor=white)
![C Language](https://img.shields.io/badge/C-Language-00599C?style=for-the-badge&logo=c&logoColor=white)
![Build Status](https://img.shields.io/badge/Build-Passing-brightgreen?style=for-the-badge&logo=github-actions&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge&logo=open-source-initiative&logoColor=white)

*A powerful text indexing and search system built in C with advanced data structures*

[Features](#-features) • [Installation](#-installation) • [Usage](#-usage) • [Architecture](#-architecture) • [Contributing](#-contributing)

</div>

---

## ✨ Features

<table>
<tr>
<td width="50%">

### 🎯 Core Functionality
- **📊 Create Database** - Build inverted index from text files
- **🔍 Lightning Search** - Fast word lookup with file locations
- **📋 Display Database** - View complete index structure
- **💾 Save Database** - Export to CSV format
- **🔄 Update Database** - Import and merge CSV data

</td>
<td width="50%">

### 🛡️ Data Management
- **🔒 Input Validation** - Secure file handling
- **📁 Multi-file Support** - Process multiple .txt files
- **🚫 Duplicate Prevention** - No redundant entries
- **⚡ Hash-based Indexing** - O(1) average lookup time
- **📈 Word Frequency** - Track word occurrences per file

</td>
</tr>
</table>

---

## 🚀 Quick Start

### 📋 Prerequisites

```bash
# Ensure you have GCC compiler installed
gcc --version

# Create sample text files
echo "hello world programming" > file1.txt
echo "world of data structures" > file2.txt
echo "programming in c language" > file3.txt
```

### 💻 Installation

```bash
# Clone the repository
git clone <your-repo-url>
cd "INVERTED SEARCH PROJECT"

# Build the project
gcc -o inverted_search *.c

# Run with text files
./inverted_search file1.txt file2.txt file3.txt
```

---

## 🎮 Usage

### 📱 Main Menu

```
┌─────────────────────────────────┐
│      Inverted Search Menu       │
├─────────────────────────────────┤
│  1. 📊 Create Database         │
│  2. 🔍 Search Database         │
│  3. 📋 Display Database        │
│  4. 💾 Save Database           │
│  5. 🔄 Update Database         │
│  6. 🚪 Exit                    │
└─────────────────────────────────┘
```

### 🔧 Operations

| Operation | Description | Time Complexity |
|-----------|-------------|-----------------|
| **Create** | Build inverted index | O(n×m) where n=files, m=words |
| **Search** | Find word occurrences | O(1) average case |
| **Display** | Show complete index | O(total_words) |
| **Save** | Export to CSV | O(total_words) |
| **Update** | Import CSV data | O(imported_words) |

---

## 🏗️ Architecture

### 📊 Data Structure Design

```mermaid
graph TD
    A[Hash Array 26] --> B[Index 0: A-words]
    A --> C[Index 1: B-words]
    A --> D[Index 25: Z-words]
    B --> E[Main Node: 'apple']
    E --> F[Sub Node: file1.txt, count: 3]
    F --> G[Sub Node: file2.txt, count: 1]
    E --> H[Next Main Node: 'algorithm']
```

### 🔧 Core Components

```c
// Main hash table node
typedef struct MAIN_NODE {
    char word[50];              // Indexed word
    int file_count;             // Number of files containing word
    int index;                  // Hash index (0-25)
    struct MAIN_NODE *link;     // Next word in same index
    struct SUB_NODE *main_link; // File occurrence list
} main_node;

// File occurrence node
typedef struct SUB_NODE {
    char file_name[50];         // File containing the word
    int count;                  // Word frequency in file
    struct SUB_NODE *sub_link;  // Next file occurrence
} sub_node;
```

---

## 📁 Project Structure

```
📦 INVERTED SEARCH PROJECT
├── 📄 main.c              # Application entry point & menu
├── 📄 main.h              # Structure definitions & prototypes
├── 📄 create_database.c   # Index creation logic
├── 📄 display_database.c  # Index visualization
├── 📄 search_database.c   # Word search functionality
├── 📄 save_database.c     # CSV export functionality
├── 📄 update_database.c   # CSV import functionality
├── 📄 file1.txt          # Sample text file
├── 📄 file2.txt          # Sample text file
├── 📄 file3.txt          # Sample text file
├── 📄 save.csv           # Exported database
└── 📄 README.md          # This file
```

---

## 🎯 Algorithm Showcase

<div align="center">

### ⚡ Hash-based Indexing
![Hash Function](https://img.shields.io/badge/Hash-A--Z%20Mapping-success?style=flat-square)
![Collision Handling](https://img.shields.io/badge/Collision-Linked%20List-success?style=flat-square)

### 🔍 Search Performance
![Average Case](https://img.shields.io/badge/Average-O(1)-green?style=flat-square)
![Worst Case](https://img.shields.io/badge/Worst-O(n)-orange?style=flat-square)

### 💾 Storage Format
![CSV Export](https://img.shields.io/badge/Format-CSV-blue?style=flat-square)
![Structured Data](https://img.shields.io/badge/Structure-Hierarchical-blue?style=flat-square)

</div>

---

## 📈 Performance Metrics

| Metric | Value | Description |
|--------|-------|-------------|
| **Hash Buckets** | 26 | A-Z alphabetical indexing |
| **Max Word Length** | 50 chars | Configurable buffer size |
| **Max Filename** | 50 chars | File path limitation |
| **Search Time** | O(1) avg | Hash-based lookup |
| **Memory Usage** | Dynamic | Linked list allocation |

---

## 🔧 Build & Run

```bash
# Standard compilation
gcc -o search main.c create_database.c display_database.c \
    search_database.c save_database.c update_database.c

# With debugging symbols
gcc -g -o search_debug *.c

# Run with multiple files
./search file1.txt file2.txt file3.txt file4.txt

# Example CSV update
./search
# Choose option 5, enter: save.csv
```

---

## 📊 Sample Output

### Database Display
```
[0]  algorithm           2 File/s   file1.txt 3   file3.txt 1   
[2]  computer             1 File/s   file2.txt 5   
[7]  hello                2 File/s   file1.txt 2   file2.txt 1   
[15] programming          3 File/s   file1.txt 4   file2.txt 2   file3.txt 1   
```

### Search Results
```
Enter the word to be searched: programming
Total Files: 3
  File name: file1.txt, Count: 4
  File name: file2.txt, Count: 2
  File name: file3.txt, Count: 1
```

---

## 🛡️ Security Features

- ✅ **Buffer Overflow Protection** - Bounded string operations
- ✅ **Input Validation** - File extension and path checking
- ✅ **Memory Safety** - Proper allocation and deallocation
- ✅ **Error Handling** - Comprehensive error checking
- ✅ **Null Pointer Guards** - Safe pointer operations

---

## 🚀 Future Enhancements

- [ ] 🌐 Web-based interface
- [ ] 📱 REST API endpoints
- [ ] 🔄 Real-time file monitoring
- [ ] 🎯 Fuzzy search capabilities
- [ ] 📊 Search analytics dashboard
- [ ] 🔍 Boolean search operators
- [ ] 📈 Performance benchmarking
- [ ] 🗄️ Database backend integration

---

## 🤝 Contributing

<div align="center">

[![Contributors Welcome](https://img.shields.io/badge/Contributors-Welcome-brightgreen?style=for-the-badge&logo=github)](CONTRIBUTING.md)

</div>

1. 🍴 Fork the repository
2. 🌿 Create feature branch (`git checkout -b feature/SearchOptimization`)
3. 💾 Commit changes (`git commit -m 'Add advanced search features'`)
4. 📤 Push to branch (`git push origin feature/SearchOptimization`)
5. 🔄 Open Pull Request

---

## 📄 License

<div align="center">

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

[![MIT License](https://img.shields.io/badge/License-MIT-blue.svg?style=for-the-badge)](LICENSE)

</div>

---

## 🏆 Acknowledgments

- **Data Structures** - Efficient hash table implementation
- **File I/O** - Robust file handling in C
- **Memory Management** - Dynamic linked list structures
- **Algorithm Design** - Optimized search algorithms

---

<div align="center">

### 🌟 Show your support

Give a ⭐️ if this project helped you learn data structures and algorithms!

[![GitHub stars](https://img.shields.io/github/stars/yourusername/inverted-search?style=social)](https://github.com/yourusername/inverted-search)
[![GitHub forks](https://img.shields.io/github/forks/yourusername/inverted-search?style=social)](https://github.com/yourusername/inverted-search)

---

**Made with ❤️ and C | Powered by Hash Tables & Linked Lists**

*"Searching made simple, indexing made smart"*

</div>