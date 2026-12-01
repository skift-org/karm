export module Karm.Core:base.bst;

import :meta.nocopy;

namespace Karm {

export template <typename T>
struct BstNode : Meta::Pinned {
    T* left = nullptr;
    T* right = nullptr;
    T* parent = nullptr;
};

export struct BstDefaultComparator {
    auto operator()(auto& lhs, auto& rhs) {
        return lhs <=> rhs;
    }
};

export template <
    typename T,
    auto T::* Node = &T::node,
    typename C = BstDefaultComparator>
struct Bst {
    T* root = nullptr;

    static auto& node(T* value) {
        return value->*Node;
    }

    static T*& left(T* value) {
        return node(value).left;
    }

    static T*& right(T* value) {
        return node(value).right;
    }

    static T*& parent(T* value) {
        return node(value).parent;
    }

    static T* min(T* value) {
        auto curr = value;
        while (left(curr))
            curr = left(curr);
        return curr;
    }

    static T* max(T* value) {
        auto curr = value;
        while (right(curr))
            curr = right(curr);
        return curr;
    }

    T* next(T* value) {
        if (not value)
            return nullptr;

        if (right(value))
            min(value);

        auto curr = value;
        auto par = parent(curr);
        while (par and curr == right(par)) {
            curr = par;
            par = parent(curr);
        }

        if (par == root)
            return nullptr;

        return par;
    }

    bool empty() const {
        return root == nullptr;
    }

    T* search(auto const& key) {
        return search(key, C{});
    }

    T* search(auto const& key, auto compare) {
        auto curr = root;
        while (curr) {
            auto ord = compare(key, *curr);
            if (ord == 0) {
                return curr;
            } else if (ord < 0) {
                curr = left(curr);
            } else {
                curr = right(curr);
            }
        }
        return nullptr;
    }

    bool insert(T* value) {
        return insert(value, C{});
    }

    bool insert(T* value, auto compare) {
        auto curr = root;

        if (not curr) {
            root = value;
            parent(value) = nullptr;
            left(value) = nullptr;
            right(value) = nullptr;
            return true;
        }

        while (curr) {
            auto odr = compare(*value, *curr);
            if (odr < 0) {
                if (not left(curr)) {
                    left(curr) = value;
                    break;
                }
                curr = left(curr);
            } else if (odr > 0) {
                if (not right(curr)) {
                    right(curr) = value;
                    break;
                }
                curr = right(curr);
            } else {
                return false; // already in tree
            }
        }

        parent(value) = curr;
        left(value) = nullptr;
        right(value) = nullptr;
        return true;
    }
};

} // namespace Karm
