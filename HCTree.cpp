#include "HCTree.hpp"
#include <queue>
#include <vector>
#include <stack>

// ── build ─────────────────────────────────────────────────────────────────────

void HCTree::build(const vector<int>& freqs) {
    // Min-heap ordered by frequency, then symbol value as tiebreaker
    priority_queue<HCNode*, vector<HCNode*>, HCNodePtrComp> pq;

    // Create a leaf node for every symbol that appears in the file
    for (unsigned int i = 0; i < freqs.size(); i++) {
        if (freqs[i] == 0) continue;
        HCNode* node = new HCNode(freqs[i], i);
        pq.push(node);
        leaves[i] = node;
    }

    // Combine the two lowest-frequency nodes until only one tree remains
    while (pq.size() > 1) {
        HCNode* s1 = pq.top(); pq.pop();
        HCNode* s2 = pq.top(); pq.pop();

        int count = s1->count + s2->count;
        HCNode* left = nullptr;
        HCNode* right = nullptr;
        unsigned char symbol = 0;

        // Lower-count node becomes the left child;
        // ties are broken by symbol value (lower symbol = left)
        if (s1->count > s2->count) {
            symbol = s2->symbol;
            left = s2; right = s1;
        } else if (s1->count == s2->count) {
            if (s1->symbol < s2->symbol) {
                symbol = s1->symbol;
                left = s1; right = s2;
            } else {
                symbol = s2->symbol;
                left = s2; right = s1;
            }
        } else {
            symbol = s1->symbol;
            left = s1; right = s2;
        }

        HCNode* parent = new HCNode(count, symbol);
        parent->c0 = left;
        parent->c1 = right;
        left->p = parent;
        right->p = parent;

        pq.push(parent);
    }

    root = pq.top();
}

// ── encode ────────────────────────────────────────────────────────────────────

void HCTree::encode(unsigned char symbol, FancyOutputStream& out) const {
    HCNode* curr = leaves[symbol];

    // Edge case: only one unique symbol in the file — write a single 0 bit
    if (curr == root) {
        out.write_bit(0);
        return;
    }

    // Trace the path from leaf to root, collecting bits in a stack
    // so they can be written in root-to-leaf order
    stack<int> bits;
    while (curr != root) {
        bits.push(curr->p->c0 == curr ? 0 : 1);
        curr = curr->p;
    }

    while (!bits.empty()) {
        out.write_bit(bits.top());
        bits.pop();
    }
}

// ── decode ────────────────────────────────────────────────────────────────────

unsigned char HCTree::decode(FancyInputStream& in) const {
    HCNode* curr = root;

    // Traverse the tree bit-by-bit until reaching a leaf
    while (curr->c0 != nullptr && curr->c1 != nullptr) {
        curr = (in.read_bit() == 0) ? curr->c0 : curr->c1;
    }

    return curr->symbol;
}

// ── destructor ────────────────────────────────────────────────────────────────

HCTree::~HCTree() {
    clear(root);
}

void HCTree::clear(HCNode* node) {
    if (node == nullptr) return;
    clear(node->c0);
    clear(node->c1);
    delete node;
}
