#include "treap.hpp"

// SKELETON: every function marked TODO only compiles, it does nothing yet.
// Unused parameter names are commented out because of -Werror:
// uncomment them when you write the body.

SearchTree::SearchTree(std::uint32_t seed) : gen(seed) {}

SearchTree::~SearchTree() {
    clear();
}

// TODO
void SearchTree::rotate_up(Node* /*x*/, heritage::TreeMetrics& /*m*/) {
}

// TODO
void SearchTree::insert(int /*key*/, int /*val*/, heritage::TreeMetrics& /*m*/) {
}

// TODO
bool SearchTree::find(int /*key*/, int& /*out*/, heritage::TreeMetrics& /*m*/) const {
    return false;
}

// TODO
void SearchTree::inorder(int* /*out_buf*/, std::size_t /*cap*/) const {
}

// TODO: delete every node, then set root to nullptr
void SearchTree::clear() noexcept {
}

// TODO
bool SearchTree::erase(int /*key*/, heritage::TreeMetrics& /*m*/) {
    return false;
}

// TODO
std::size_t SearchTree::height() const {
    return 0;
}

// TODO: returns false until it is written, so no test can pass by accident
bool SearchTree::check_invariants() const {
    return false;
}
