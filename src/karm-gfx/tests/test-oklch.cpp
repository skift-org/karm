#include <karm/test>

import Karm.Core;
import Karm.Gfx;
import Karm.Math;

namespace Karm::Gfx::Tests {

// https://drafts.csswg.org/css-color-4/#ex-hsl-sucks
// In OkLCh, sRGB blue is oklch(0.452 0.313 264.1) while sRGB yellow is oklch(0.968 0.211 109.8).
// NOTE: The values of the specification are rounded, so they are compared with half a unit of their last digit.
test$("oklch-from-srgb") {
    auto blue = srgbToOklch({0, 0, 1});
    assert$(Math::epsilonEq(blue.l, 0.452, 0.0005));
    assert$(Math::epsilonEq(blue.c, 0.313, 0.0005));
    assert$(Math::epsilonEq(*blue.h, 264.1, 0.05));

    auto yellow = srgbToOklch({1, 1, 0});
    assert$(Math::epsilonEq(yellow.l, 0.968, 0.0005));
    assert$(Math::epsilonEq(yellow.c, 0.211, 0.0005));
    assert$(Math::epsilonEq(*yellow.h, 109.8, 0.05));

    return Ok();
}

// https://drafts.csswg.org/css-color-4/#specifying-oklab-oklch
// If the chroma of an OkLCh color is 0% or 0, the hue component is powerless.
test$("oklch-powerless-hue") {
    assert$(oklabToOklch({0.5, 0, 0}).h == NONE);

    // NOTE: White converted from sRGB has a chroma very close to 0, its hue is powerless too.
    assert$(srgbToOklch({1, 1, 1}).h == NONE);

    return Ok();
}

// https://drafts.csswg.org/css-color-4/#missing
// For all other purposes, a missing component behaves as a zero value
test$("oklch-missing-hue") {
    assertEq$(oklchToOklab({0.5, 0.1, NONE}), oklchToOklab({0.5, 0.1, Some(0)}));

    return Ok();
}

// https://drafts.csswg.org/css-color-4/#color-difference-OK
test$("delta-eok") {
    assertEq$(deltaEOk({0.5, 0.1, 0.2}, {0.5, 0.1, 0.2}), 0.0);
    assertEq$(deltaEOk({0.5, 0.1, 0.2}, {0.2, 0.5, 0.2}), 0.5);

    return Ok();
}

} // namespace Karm::Gfx::Tests
