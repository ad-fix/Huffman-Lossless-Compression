#ifndef HCTREE_HPP
#define HCTREE_HPP
#include <queue>
#include <vector>
#include <fstream>
#include "Helper.hpp"
using namespace std;

/**
 * Huffman Coding Tree
 *
 * Builds an optimal prefix-free code from a frequency table,
 * then encodes and decodes byte streams using that code.
 */
class HCTree {
    private:
        HCNode* root;
        vector<HCNode*> leaves;  // leaves[i] points to the node for byte value i

        void clear(HCNode* node);

    public:
        HCTree() : root(nullptr) {
            leaves = vector<HCNode*>(256, nullptr);
        }

        ~HCTree();

        /**
         * Build the Huffman tree from a frequency table.
         * freqs[i] is the number of times byte i appears in the input file.
         */
        void build(const vector<int>& freqs);

        /**
         * Encode a single symbol by writing its Huffman bit sequence
         * to the output stream.
         * Precondition: build() has been called.
         */
        void encode(unsigned char symbol, FancyOutputStream& out) const;

        /**
         * Decode the next symbol from the input bit stream by
         * traversing the tree.
         * Precondition: build() has been called.
         */
        unsigned char decode(FancyInputStream& in) const;
};

#endif // HCTREE_HPP
