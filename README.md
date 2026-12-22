# Huffman File Compressor

A command-line tool written in C that compresses and decompresses files using **Huffman coding**, a lossless compression algorithm. It was built as a mini project to practise data structures (trees, arrays, bit manipulation) and file handling in C.

## Table of Contents
- [Features](#features)
- [How Huffman Coding Works](#how-huffman-coding-works)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Build](#build)
- [Usage](#usage)
- [Example](#example)
- [Compressed File Format](#compressed-file-format)
- [Time Complexity](#time-complexity)
- [Limitations](#limitations)
- [Future Improvements](#future-improvements)
- [What I Learned](#what-i-learned)

## Features
- Compresses any file (text or binary) with `c`
- Restores the original file exactly with `d` (lossless)
- Handles edge cases: empty files and files with only one unique byte
- Frees all memory it allocates
- A single source file with no external libraries

## How Huffman Coding Works
Normal text uses 8 bits for every character. Huffman coding gives **short codes to common bytes** and **long codes to rare bytes**, so the file needs fewer bits overall.

1. **Count frequencies** of every byte in the input file.
2. **Build a tree:** create a leaf node for each byte, then repeatedly join the two nodes with the smallest counts under a new parent whose count is their sum, until one node (the root) remains.
3. **Generate codes:** walk from the root to each leaf, adding `0` for a left move and `1` for a right move. The path is that byte's code.
4. **Encode:** replace each byte with its code and pack the bits into bytes.
5. **Decode:** rebuild the same tree and follow the bits from the root to a leaf to recover each byte.

For the text `banana`:

| Byte | Count | Code |
|------|-------|------|
| a    | 3     | 0    |
| b    | 1     | 10   |
| n    | 2     | 11   |

`banana` becomes `10 0 11 0 11 0`, which is 9 bits instead of 48.

No code is the start of another code (a *prefix code*), so the decoder needs no separators between codes.

## Project Structure
```
huffman-compressor/
├── huffman.c    # full source code
├── README.md    # this file
└── .gitignore   # ignores compiled and test files
```

## Requirements
- A C compiler such as GCC (MinGW-w64 on Windows)

Check that GCC is installed:
```
gcc --version
```

## Build
```
gcc -Wall -o huffman huffman.c
```
This creates `huffman.exe` on Windows or `huffman` on Linux and macOS.

## Usage
```
huffman c <input file> <output file>    # compress
huffman d <input file> <output file>    # decompress
```
On Windows PowerShell, put `.\` in front, for example `.\huffman`. On Linux and macOS, use `./huffman`.

## Example
```
.\huffman c input.txt compressed.huf
.\huffman d compressed.huf output.txt
fc.exe /b input.txt output.txt
```
On Linux or macOS, check the result with `cmp input.txt output.txt`.

If the files are identical, `fc` prints `FC: no differences encountered`.

Sample result on a repetitive text file (18,000 bytes), compiled on Linux:

| File | Size |
|------|------|
| input.txt | 18,000 bytes |
| compressed.huf | 10,923 bytes |

Sizes depend on how repetitive the input is.

## Compressed File Format
```
+-------------------------------+---------------------------+
| Header: 256 frequency counts  | Encoded data (packed bits)|
| (one per possible byte value) | last byte padded with 0s  |
+-------------------------------+---------------------------+
```
- The **header** lets the decompressor rebuild the identical tree. Its size is 256 times the size of `unsigned long`: 2,048 bytes on Linux and 1,024 bytes on Windows.
- The **total original length** is the sum of the counts, so the decoder knows when to stop and ignores the padding bits.

## Time Complexity
Let *n* be the file size in bytes and *k* the number of distinct bytes (at most 256).

| Part | Complexity |
|------|------------|
| Counting frequencies | O(n) |
| Building the tree (linear search for the smallest node) | O(k²) |
| Encoding and decoding | O(n) |

Since k is at most 256, the tree-building cost is a small constant, and the total runtime is effectively O(n).

## Limitations
- The fixed-size header makes **small files bigger** after compression.
- Already-compressed or random data (images, zip files, videos) will not shrink.
- Files compressed on one operating system may not decompress on another, because `unsigned long` has different sizes on Windows and Linux.
- The whole file is read twice during compression.

## Future Improvements
- Replace the linear search with a **min-heap (priority queue)**, giving O(k log k) tree building
- Use fixed-width integers (`uint32_t`) so files work across systems
- Store a compact tree instead of 256 counts, so small files shrink too
- Add a magic number and checksum to detect corrupt files
- Print compression ratio and timing after each run
- Add automated tests

## What I Learned
- Building and traversing binary trees in C
- Dynamic memory with `malloc` and `free`
- Reading and writing binary files
- Bit manipulation with shifts and masks
- Why prefix codes can be decoded without separators
