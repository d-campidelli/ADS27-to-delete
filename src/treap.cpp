#include "treap.hpp"

// Treap from C. R. Aragon and R. G. Seidel, "Randomized Search Trees", FOCS 1989, section 2.
// [PAPER] marks what the paper describes, [OURS] marks our own decisions.
//
// Two rules hold after every operation:
//   key order:  left subtree < node < right subtree
//   heap order: a node's priority is never larger than its parent's
//
// Metrics [OURS]: one key comparison is counted for each node visited, even if the code
// tests both == and <, so a successful find costs exactly the depth of the node (root = 1).
// Comparisons between priorities have no field in TreeMetrics and are not counted.

// ---------- Helpers that work on a subtree, used only in this file ----------

// Children first, then the node itself.
static void delete_subtree(Node* t) noexcept {
    if (t == nullptr) {
        return;
    }
    delete_subtree(t->left);
    delete_subtree(t->right);
    delete t;
}

// Writes the keys of t in increasing order, starting at out_buf[pos], and stops at cap.
static void inorder_subtree(const Node* t, int* out_buf, std::size_t cap, std::size_t& pos) {
    if (t == nullptr || pos >= cap) {
        return;
    }
    inorder_subtree(t->left, out_buf, cap, pos);
    if (pos < cap) {
        out_buf[pos] = t->key;
        pos++;
    }
    inorder_subtree(t->right, out_buf, cap, pos);
}

static std::size_t subtree_height(const Node* t) {
    if (t == nullptr) {
        return 0;
    }
    std::size_t l = subtree_height(t->left);
    std::size_t r = subtree_height(t->right);
    return 1 + (l > r ? l : r);
}

// Every key in t must be > *low and < *high (nullptr means no limit on that side).
static bool check_subtree(const Node* t, const Node* parent, const int* low, const int* high) {
    if (t == nullptr) {
        return true;
    }
    if (t->parent != parent) {
        return false;
    }
    if (low != nullptr && t->key <= *low) {
        return false;
    }
    if (high != nullptr && t->key >= *high) {
        return false;
    }
    if (parent != nullptr && t->priority > parent->priority) {
        return false;
    }
    return check_subtree(t->left, t, low, &t->key) && check_subtree(t->right, t, &t->key, high);
}

// ---------- SearchTree ----------

SearchTree::SearchTree(std::uint32_t seed) : gen(seed) {}

SearchTree::~SearchTree() {
    clear();
}

// Rotation [PAPER, figure 1]. x moves above its parent p, and the subtree b between them
// changes parent. The order of the keys (a, x, b, p, c) stays the same:
//
//         p                 x
//        / \               / \              (right rotation, x is a left child;
//       x   c    --->     a   p              the left rotation is the mirror image)
//      / \                   / \                                                    .
//     a   b                 b   c
void SearchTree::rotate_up(Node* x, heritage::TreeMetrics& m) {
    Node* p = x->parent;
    Node* g = p->parent;

    // 1. move b from x to p, and put p below x
    if (x == p->left) {
        p->left = x->right;
        if (x->right != nullptr) {
            x->right->parent = p;
        }
        x->right = p;
    } else {
        p->right = x->left;
        if (x->left != nullptr) {
            x->left->parent = p;
        }
        x->left = p;
    }
    p->parent = x;

    // 2. attach x where p was
    x->parent = g;
    if (g == nullptr) {
        root = x;
    } else if (g->left == p) {
        g->left = x;
    } else {
        g->right = x;
    }

    m.rotations++;
}

// Insertion [PAPER]: attach the item as a leaf, then rotate it up as long as its parent
// has a smaller priority.
// The 1989 paper assumes distinct keys. If the key is already there we leave the treap
// unchanged, value included, like the authors' 1996 version (Algorithmica 16, figure 3).
void SearchTree::insert(int key, int val, heritage::TreeMetrics& m) {
    // find the parent of the new leaf
    Node* parent = nullptr;
    Node* cur = root;
    std::size_t depth = 0;
    while (cur != nullptr) {
        depth++;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        m.key_compares++;
        if (key == cur->key) {
            return;
        }
        parent = cur;
        cur = (key < cur->key) ? cur->left : cur->right;
    }

    // [OURS] priorities are 32-bit integers from mt19937, uniform in 0 .. 2^32 - 1
    // (the paper suggests a large range "such as 0 to 2^31")
    Node* x = new Node{key, val, static_cast<std::uint32_t>(gen())};
    m.node_allocs++;

    // attach it as a leaf
    x->parent = parent;
    if (parent == nullptr) {
        root = x;
    } else if (key < parent->key) {
        parent->left = x;
    } else {
        parent->right = x;
    }
    depth++;
    if (depth > m.max_depth) {
        m.max_depth = depth;
    }

    // restore heap order (equal priorities do not rotate)
    while (x->parent != nullptr && x->parent->priority < x->priority) {
        rotate_up(x, m);
    }
}

// Search [PAPER]: the usual search in a binary search tree, priorities are ignored.
// If the key is not found, out is left unchanged.
bool SearchTree::find(int key, int& out, heritage::TreeMetrics& m) const {
    const Node* cur = root;
    std::size_t depth = 0;
    while (cur != nullptr) {
        depth++;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        m.key_compares++;
        if (key == cur->key) {
            out = cur->value;
            return true;
        }
        cur = (key < cur->key) ? cur->left : cur->right;
    }
    return false;
}

// Deletion [PAPER], the inverse of insertion: rotate the node down until it is a leaf,
// then remove it. The child with the larger priority is the one that goes up, so heap
// order still holds between the other nodes. If the two priorities are equal the right
// child goes up, as in the 1996 version (figure 3); the 1989 paper does not say.
bool SearchTree::erase(int key, heritage::TreeMetrics& m) {
    Node* x = root;
    std::size_t depth = 0;
    while (x != nullptr) {
        depth++;
        if (depth > m.max_depth) {
            m.max_depth = depth;
        }
        m.key_compares++;
        if (key == x->key) {
            break;
        }
        x = (key < x->key) ? x->left : x->right;
    }
    if (x == nullptr) {
        return false;
    }

    // rotating a child up moves x one level down
    while (x->left != nullptr || x->right != nullptr) {
        Node* child;
        if (x->left == nullptr) {
            child = x->right;
        } else if (x->right == nullptr) {
            child = x->left;
        } else if (x->left->priority > x->right->priority) {
            child = x->left;
        } else {
            child = x->right;
        }
        rotate_up(child, m);
    }

    // x is a leaf now: unlink it from its parent and free it
    if (x->parent == nullptr) {
        root = nullptr;
    } else if (x->parent->left == x) {
        x->parent->left = nullptr;
    } else {
        x->parent->right = nullptr;
    }
    delete x;
    return true;
}

// If the tree has more than cap keys, only the smallest cap keys are written.
void SearchTree::inorder(int* out_buf, std::size_t cap) const {
    std::size_t pos = 0;
    inorder_subtree(root, out_buf, cap, pos);
}

void SearchTree::clear() noexcept {
    delete_subtree(root);
    root = nullptr;
}

std::size_t SearchTree::height() const {
    return subtree_height(root);
}

bool SearchTree::check_invariants() const {
    return check_subtree(root, nullptr, nullptr, nullptr);
}
