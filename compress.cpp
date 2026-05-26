#include "HCTree.hpp"

/**
 * compress <input_file> <compressed_output_file>
 *
 * Reads any file, builds a Huffman coding tree from byte frequencies,
 * writes a 768-byte header encoding the frequency table, then encodes
 * every byte as a variable-length bit sequence.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <input_file> <compressed_output_file>" << endl;
        return 1;
    }

    FancyInputStream input(argv[1]);
    if (!input.good()) {
        cerr << "Error: could not open input file '" << argv[1] << "'" << endl;
        return 1;
    }

    FancyOutputStream output(argv[2]);
    if (!output.good()) {
        cerr << "Error: could not create output file '" << argv[2] << "'" << endl;
        return 1;
    }

    // Count frequency of every byte value (0–255)
    vector<int> freqs(256, 0);
    int byte = input.read_byte();
    while (byte != -1) {
        freqs[byte]++;
        byte = input.read_byte();
    }

    // If the input file is empty, write an empty output file and exit
    bool emptyFile = true;
    for (unsigned int i = 0; i < freqs.size(); i++) {
        if (freqs[i] > 0) { emptyFile = false; break; }
    }
    if (emptyFile) return 0;

    // Build the Huffman tree
    HCTree tree;
    tree.build(freqs);

    // Write header: 256 frequency values, 3 bytes each = 768 bytes total
    // Stores values up to 2^24 - 1 = 16,777,215
    for (unsigned int i = 0; i < freqs.size(); i++) {
        output.write_byte(freqs[i] & 0xFF);
        output.write_byte((freqs[i] >> 8)  & 0xFF);
        output.write_byte((freqs[i] >> 16) & 0xFF);
    }

    // Encode every byte from the input and write compressed bits
    input.reset();
    byte = input.read_byte();
    while (byte != -1) {
        tree.encode(byte, output);
        byte = input.read_byte();
    }

    return 0;
}
