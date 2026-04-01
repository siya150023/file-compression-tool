# File Compression Tool — Huffman Encoding

A lossless file compression and decompression tool built in C++ using the Huffman Encoding algorithm.

## Features
- Compresses any text file using Huffman prefix coding
- Decompresses back to original content without data loss
- Achieves 40-60% size reduction on typical text files
- Built using OOP principles with modular C++ classes

## Concepts Used
- Huffman Encoding Algorithm
- Priority Queue (min-heap) using STL
- Binary Tree construction
- Bitwise operations and binary File I/O
- STL: unordered_map, priority_queue, bitset

## How to Run

### Step 1 — Compile
```
g++ main.cpp -o compress
```

### Step 2 — Run
```
compress.exe
```

### Step 3 — Compress a file
```
Enter choice: 1
Enter input file name  : input.txt
Enter output file name : compressed.bin
```

### Step 4 — Decompress
```
Enter choice: 2
Enter compressed file  : compressed.bin
Enter output file name : output.txt
```

## Technologies
- Language: C++
- Concepts: Huffman Encoding, OOP, STL, File I/O, Bitwise Operations