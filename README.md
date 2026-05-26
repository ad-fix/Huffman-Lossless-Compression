# Huffman File Compressor

A lossless file compression and decompression tool written in C++. Supports any file type through full symbol frequency analysis and bit-level encoding using a Huffman coding tree.

## How It Works

### Compression
1. Reads the input file and counts the frequency of every byte (0–255)
2. Builds a Huffman coding tree using a min-heap priority queue — symbols with lower frequency get longer codes, higher frequency gets shorter codes
3. Writes a **768-byte header** (256 symbols × 3 bytes each) encoding the frequency table so the tree can be reconstructed during decompression
4. Encodes every byte in the input as a variable-length bit sequence and writes it to the output file

### Decompression
1. Reads the 768-byte header and reconstructs the exact same Huffman tree
2. Traverses the tree bit-by-bit from the compressed file — left for `0`, right for `1` — until reaching a leaf node
3. Writes each decoded symbol to the output file, reconstructing the original exactly

### Header Optimization
Standard implementations store each frequency as a 4-byte integer, requiring a 1024-byte header. This implementation uses only **3 bytes per frequency value**, reducing the header to **768 bytes** — a 25% reduction — while still supporting frequencies up to 16,777,215 (2²⁴ − 1).

## Project Structure

```
├── compress.cpp       # Compression driver
├── uncompress.cpp     # Decompression driver
├── HCTree.hpp         # Huffman coding tree interface
├── HCTree.cpp         # Huffman coding tree implementation
├── Helper.hpp         # Bit-level I/O and HCNode interface
├── Helper.cpp         # Bit-level I/O and HCNode implementation
├── Makefile
└── tests/
    ├── test_input.txt     # Simple test: "ABRACADABRA"
    ├── alphaext.txt       # Extended character test file
    └── empty.txt          # Edge case: empty file
```

## Build

Requires `g++` with C++17 support.

```bash
make
```

This produces two executables: `compress` and `uncompress`.

To clean build artifacts:
```bash
make clean
```

## Usage

### Compress a file
```bash
./compress <input_file> <compressed_output_file>
```

### Decompress a file
```bash
./uncompress <compressed_file> <decompressed_output_file>
```

### Example
```bash
./compress test_input.txt compressed.bin
./uncompress compressed.bin restored.txt
diff test_input.txt restored.txt   # should produce no output — files are identical
```

### Run built-in test
```bash
make test
```
Compresses and decompresses `"ABRACADABRA"` and verifies the output matches the original using `diff`.

## Edge Cases Handled
- **Empty files** — compression returns an empty output file immediately; no tree is built
- **Single unique symbol** — encode writes a single `0` bit; decode handles a root-only tree
- **Any file type** — operates at the byte level, so binary files, images, and text files are all supported

## Technical Notes
- Tie-breaking in the priority queue is done by symbol value (lower symbol wins) to ensure deterministic tree construction
- Encoding traces a path from leaf to root using a stack, then writes bits in reverse (root to leaf order)
- `FancyInputStream` and `FancyOutputStream` handle buffered bit-level I/O, abstracting the complexity of reading/writing individual bits from byte-aligned files
