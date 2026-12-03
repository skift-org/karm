export module Karm.Core:base.searchTree;

import :meta.nocopy;

namespace Karm {

// MARK: Binary Search Tree ----------------------------------------------------

export template <typename T>
struct BstNode : Meta::Pinned {
    T* left = nullptr;
    T* right = nullptr;
    T* parent = nullptr;
};

export struct BstDefaultComparator {
    auto operator()(auto const& lhs, auto const& rhs) const {
        return lhs <=> rhs;
    }
};

export template <
    typename T,
    auto T::* Node = &T::node,
    typename C = BstDefaultComparator>
struct BsTree {
    T* root = nullptr;

    static auto& node(T* value) { return value->*Node; }

    static T*& left(T* value) { return node(value).left; }

    static T*& right(T* value) { return node(value).right; }

    static T*& parent(T* value) { return node(value).parent; }

    T*& link(T* value) {
        auto p = parent(value);
        if (not p)
            return root;
        if (left(p) == value)
            return left(p);
        return right(p);
    }

    static T* min(T* value) {
        while (left(value))
            value = left(value);
        return value;
    }

    static T* max(T* value) {
        while (right(value))
            value = right(value);
        return value;
    }

    static T* successor(T* value) {
        if (not value)
            return nullptr;
        if (right(value))
            return min(right(value));

        auto curr = value;
        auto par = parent(curr);
        while (par and curr == right(par)) {
            curr = par;
            par = parent(curr);
        }
        return par; // nullptr if value was the maximum
    }

    bool empty() const { return root == nullptr; }

    T* search(auto const& key) const { return search(key, C{}); }

    T* search(auto const& key, auto compare) const {
        auto curr = root;
        while (curr) {
            auto ord = compare(key, *curr);
            if (ord == 0)
                return curr;
            curr = ord < 0 ? left(curr) : right(curr);
        }
        return nullptr;
    }

    bool insert(T* value) { return insert(value, C{}); }

    bool insert(T* value, auto compare) {
        T* par = nullptr;
        T** slot = &root;
        while (*slot) {
            par = *slot;
            auto ord = compare(*value, *par);
            if (ord == 0)
                return false; // already in tree
            slot = ord < 0 ? &left(par) : &right(par);
        }
        *slot = value;
        parent(value) = par;
        left(value) = nullptr;
        right(value) = nullptr;
        return true;
    }

    void transplant(T* u, T* v) {
        link(u) = v;
        if (v)
            parent(v) = parent(u);
    }

    void remove(T* value) {
        if (not left(value)) {
            transplant(value, right(value)); // also covers the leaf case
        } else if (not right(value)) {
            transplant(value, left(value));
        } else {
            auto succ = min(right(value));
            if (parent(succ) != value) {
                transplant(succ, right(succ));
                right(succ) = right(value);
                parent(right(succ)) = succ;
            }
            transplant(value, succ);
            left(succ) = left(value);
            parent(left(succ)) = succ;
        }
        left(value) = nullptr;
        right(value) = nullptr;
        parent(value) = nullptr;
    }
};

// MARK: Red Black Search Tree -------------------------------------------------

export template <typename T>
struct RbNode : BstNode<T> {
    bool red = false;
};

export template <
    typename T,
    auto T::* Node = &T::node,
    typename C = BstDefaultComparator>
struct RbTree : BsTree<T, Node, C> {
    using Base = BsTree<T, Node, C>;
    using Base::left;
    using Base::min;
    using Base::node;
    using Base::parent;
    using Base::right;
    using Base::root;
    using Base::transplant;

    static bool red(T* value) {
        return value and node(value).red;
    }

    static void colorRed(T* value) { node(value).red = true; }

    static void colorBlack(T* value) { node(value).red = false; }

    void rotateLeft(T* x) {
        auto y = right(x);
        right(x) = left(y);
        if (left(y))
            parent(left(y)) = x;
        transplant(x, y);
        left(y) = x;
        parent(x) = y;
    }

    void rotateRight(T* x) {
        auto y = left(x);
        left(x) = right(y);
        if (right(y))
            parent(right(y)) = x;
        transplant(x, y);
        right(y) = x;
        parent(x) = y;
    }

    bool insert(T* value) {
        return insert(value, C{});
    }

    bool insert(T* value, auto compare) {
        if (not Base::insert(value, compare))
            return false;
        colorRed(value);
        insertFixup(value);
        return true;
    }

    void insertFixup(T* z) {
        while (red(parent(z))) {
            auto p = parent(z);
            auto g = parent(p);
            if (p == left(g)) {
                auto u = right(g);
                if (red(u)) {
                    colorBlack(p);
                    colorBlack(u);
                    colorRed(g);
                    z = g;
                } else {
                    if (z == right(p)) {
                        rotateLeft(p);
                        z = p;
                        p = parent(z);
                    }
                    colorBlack(p);
                    colorRed(g);
                    rotateRight(g);
                }
            } else {
                auto u = left(g);
                if (red(u)) {
                    colorBlack(p);
                    colorBlack(u);
                    colorRed(g);
                    z = g;
                } else {
                    if (z == left(p)) {
                        rotateRight(p);
                        z = p;
                        p = parent(z);
                    }
                    colorBlack(p);
                    colorRed(g);
                    rotateLeft(g);
                }
            }
        }
        colorBlack(root);
    }

    void remove(T* z) {
        T* x;
        T* xp;
        bool removedBlack;

        if (not left(z)) {
            x = right(z);
            xp = parent(z);
            removedBlack = not red(z);
            transplant(z, x);
        } else if (not right(z)) {
            x = left(z);
            xp = parent(z);
            removedBlack = not red(z);
            transplant(z, x);
        } else {
            auto y = min(right(z));
            removedBlack = not red(y);
            x = right(y);
            if (parent(y) == z) {
                xp = y;
            } else {
                xp = parent(y);
                transplant(y, x);
                right(y) = right(z);
                parent(right(y)) = y;
            }
            transplant(z, y);
            left(y) = left(z);
            parent(left(y)) = y;
            node(y).red = node(z).red;
        }

        left(z) = nullptr;
        right(z) = nullptr;
        parent(z) = nullptr;
        colorBlack(z);

        if (removedBlack)
            removeFixup(x, xp);
    }

    void removeFixup(T* x, T* xp) {
        while (x != root and not red(x)) {
            if (x == left(xp)) {
                auto w = right(xp);
                if (red(w)) {
                    colorBlack(w);
                    colorRed(xp);
                    rotateLeft(xp);
                    w = right(xp);
                }
                if (not red(left(w)) and not red(right(w))) {
                    colorRed(w);
                    x = xp;
                    xp = parent(x);
                } else {
                    if (not red(right(w))) {
                        colorBlack(left(w));
                        colorRed(w);
                        rotateRight(w);
                        w = right(xp);
                    }
                    node(w).red = node(xp).red;
                    colorBlack(xp);
                    colorBlack(right(w));
                    rotateLeft(xp);
                    x = root;
                }
            } else {
                auto w = left(xp);
                if (red(w)) {
                    colorBlack(w);
                    colorRed(xp);
                    rotateRight(xp);
                    w = left(xp);
                }
                if (not red(left(w)) and not red(right(w))) {
                    colorRed(w);
                    x = xp;
                    xp = parent(x);
                } else {
                    if (not red(left(w))) {
                        colorBlack(right(w));
                        colorRed(w);
                        rotateLeft(w);
                        w = left(xp);
                    }
                    node(w).red = node(xp).red;
                    colorBlack(xp);
                    colorBlack(left(w));
                    rotateRight(xp);
                    x = root;
                }
            }
        }
        if (x)
            colorBlack(x);
    }
};

} // namespace Karm
