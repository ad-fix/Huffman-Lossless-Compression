#include "HCTree.hpp"

/**
 * uncompress <compressed_file> <output_file>
 *
 * Reads the 768-byte header to reconstruct the Huffman tree,
 * then decodes the compressed bit stream symbol by symbol,
 * restoring the original file exactly.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <compressed_file> <output_file>" << endl;
        return 1;
    }

    FancyInputStream input(argv[1]);
    if (!input.good()) {
        cerr << "Error: could not open compressed file '" << argv[1] << "'" << endl;
        return 1;
    }

    FancyOutputStream output(argv[2]);
    if (!output.good()) {
        cerr << "Error: could not create output file '" << argv[2] << "'" << endl;
        return 1;
    }

    // Empty compressed file → empty output file
    if (input.filesize() == 0) return 0;

    // Read 768-byte header: reconstruct frequency table (3 bytes per value)
    vector<int> freqs(256, 0);
    for (int i = 0; i < 256; i++) {
        int b0 = input.read_byte();
        int b1 = input.read_byte();
        int b2 = input.read_byte();
        freqs[i] = b0 | (b1 << 8) | (b2 << 16);
    }

    // Rebuild the Huffman tree from the frequency table
    HCTree tree;
    tree.build(freqs);

    // Count total symbols in the original file
    int total = 0;
    for (unsigned int i = 0; i < freqs.size(); i++) {
        total += freqs[i];
    }

    // Decode exactly 'total' symbols and write them to the output file
    while (total > 0) {
        output.write_byte(tree.decode(input));
        total--;
    }

    return 0;
}
