#include <karm/test>

import Karm.Core;

namespace Karm::Base::Tests {

struct MyNode {
    u32 value;
    BstNode<MyNode> node = {};

    auto operator<=>(MyNode const& other) const {
        return value <=> other.value;
    }
};

test$("bst-insert") {
    BsTree<MyNode> tree;

    Array nodes = {
        MyNode{.value = 5},
        MyNode{.value = 3},
        MyNode{.value = 7},
        MyNode{.value = 2},
        MyNode{.value = 4},
        MyNode{.value = 6},
        MyNode{.value = 8},
    };


    debug("insert");
    for (auto& n : nodes)
        tree.insert(&n);

    debug("search");
    for (auto& n : nodes) {
        auto res = tree.search(n);
        assert$(res != nullptr);
        assertEq$(n.value, res->value);
    }

    return Ok();
}

} // namespace Karm::Base::Tests
