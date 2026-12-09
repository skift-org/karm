module;

#include <karm/macros>

export module Karm.Sys:ids;

import :process;
import :thread;

namespace Karm::Sys {

export Box<u8[]> machineId() {
    static auto memo = _Embed::machineId().unwrapOr({});
    return memo;
}

export Box<u8[]> bootId() {
    static auto memo = _Embed::bootId().unwrapOr({});
    return memo;
}

export Box<u8[]> containerId() {
    static auto memo = _Embed::containerId().unwrapOr({});
    return memo;
}

} // namespace Karm::Sys
