#ifndef HELPER
#define HELPER
#include <fstream>
#include <iostream>
using namespace std;

/**
 * Conveniently crash with error messages
 */
void error(const char* message);

/**
 * Handle reading from a file.
 * Note: Do not call read_byte or read_int after calling read_bit.
 */
class FancyInputStream {
    private:
        const char* FILENAME;
        ifstream input_file;
        unsigned char buffer;
        int buffer_index;

    public:
        FancyInputStream(const char* filename);

        // Returns true if no error state flags are set
        bool good() const;

        // Returns the size of the input file in bytes
        int filesize() const;

        // Resets stream to beginning and clears bitwise buffer
        void reset();

        // Reads a single 4-byte integer from the file
        int read_int();

        // Reads a single byte as int in [0,255], or -1 at EOF
        int read_byte();

        // Reads a single bit as 0 or 1, or -1 at EOF
        int read_bit();
};

/**
 * Handle writing to a file.
 * Note: Do not call write_byte or write_int after calling write_bit.
 */
class FancyOutputStream {
    private:
        ofstream output_file;
        unsigned char buffer;
        int buffer_index;

    public:
        FancyOutputStream(const char* filename);
        ~FancyOutputStream();

        // Returns true if no error state flags are set
        bool good() const;

        // Writes a single 4-byte integer to the file
        void write_int(int const & num);

        // Writes a single byte to the file
        void write_byte(unsigned char const & byte);

        // Writes a single bit (0 or 1) to the file
        void write_bit(int bit);

        // Flushes the bitwise buffer to the output stream
        void flush_bitwise();

        // Flushes everything to the file
        void flush();
};

/**
 * A node in the Huffman coding tree.
 */
class HCNode {
    public:
        int count;
        unsigned char symbol;
        HCNode* c0;   // '0' child
        HCNode* c1;   // '1' child
        HCNode* p;    // parent

        HCNode(int count, unsigned char symbol);
};

/**
 * Comparator for HCNode pointers — used in the min-heap priority queue.
 * Orders by count ascending; breaks ties by symbol value ascending.
 */
class HCNodePtrComp {
    public:
        bool operator()(HCNode*& lhs, HCNode*& rhs) const;
};

#endif // HELPER
