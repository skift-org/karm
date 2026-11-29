export module Karm.A11y;

import Karm.Core;

namespace Karm::A11y {

// clang-format off
export enum Role {
#define ROLE(ID, ...) ID,
#include "defs/roles.inc"
#undef ROLE
    _LEN,
};
// clang-format on

} // namespace Karm::A11y
