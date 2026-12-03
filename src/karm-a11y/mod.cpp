export module Karm.A11y;

import Karm.Core;

namespace Karm::A11y {

export enum Role {
#define ROLE(ID, ...) ID,
#include "defs/roles.inc"
#undef ROLE
    _LEN,
};

export using NodeId = Distinct<i64, struct _NodeIdTag>;
export constexpr NodeId NIL = NodeId{-1};

export struct Props {
    Role role;
    String label;
};

export struct Node {
    Props props;
    NodeId first = NIL;
    NodeId last = NIL;
    NodeId next = NIL;
    NodeId prev = NIL;
};

export struct Tree {
    Vec<Node> _nodes;

    NodeId insert(NodeId parent, Props const& props) {
        NodeId id{static_cast<i64>(_nodes.len())};
        _nodes.pushBack(Node{props});
        auto& n = node(id);
        n.first = n.last = n.next = n.prev = NIL;
        if (parent == NIL)
            return id;
        auto& p = node(parent);
        n.prev = p.last;
        if (p.last != NIL)
            node(p.last).next = id;
        else
            p.first = id;
        p.last = id;
        return id;
    }

    Node& node(NodeId id) {
        return _nodes[id.value()];
    }

    Node const& node(NodeId id) const {
        return _nodes[id.value()];
    }

    Props& operator[](NodeId id) {
        return node(id).props;
    }

    Props const& operator[](NodeId id) const {
        return node(id).props;
    }

    void clear() {
        _nodes.clear();
    }
};

} // namespace Karm::A11y
