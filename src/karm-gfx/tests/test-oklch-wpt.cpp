/* Ported from web-platform-tests @ ba6d9f67 */
/* https://github.com/web-platform-tests/wpt/tree/ba6d9f678ee91de9f58097921ed34e9b6b6849d3 */

/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * The 3-Clause BSD License
 *
 * Copyright © web-platform-tests contributors
 *
 * Redistribution and use in source and binary forms, with or without modification, are permitted
 * provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of
 *    conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list of
 *    conditions and the following disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 * 3. Neither the name of the copyright holder nor the names of its contributors may be used to
 *    endorse or promote products derived from this software without specific prior written
 *    permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
 * FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <karm/test>

import Karm.Core;
import Karm.Gfx;
import Karm.Math;

namespace Karm::Gfx::Tests {

// NOTE: Each test and its reference are the same color, so they are checked in both directions.
//       Their values are rounded, so they are compared with a tolerance, the hue with 0.01 degree.
static Res<> _expectSameColor(Test::Driver& _driver, Oklch oklch, Srgb srgb) {
    auto toSrgb = linearToSrgb(xyzToLinearSrgb(oklabToXyz(oklchToOklab(oklch))));
    assert$(Math::epsilonEq(toSrgb.r, srgb.r, 1e-3));
    assert$(Math::epsilonEq(toSrgb.g, srgb.g, 1e-3));
    assert$(Math::epsilonEq(toSrgb.b, srgb.b, 1e-3));

    auto toOklch = oklabToOklch(xyzToOklab(linearSrgbToXyz(srgbToLinear(srgb))));
    assert$(Math::epsilonEq(toOklch.l, oklch.l, 1e-3));
    assert$(Math::epsilonEq(toOklch.c, oklch.c, 1e-3));
    assert$(Math::epsilonEq(toOklch.h.unwrapOr(0), oklch.h.unwrapOr(0), 1e-2));

    return Ok();
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-001.html
test$("karm-gfx-wpt-css-css-color-oklch-001") {
    // oklch(51.975% 0.17686 142.495), greensquare-ref.html: #008000
    return _expectSameColor(_driver, {0.51975, 0.17686, Some(142.495)}, {0, 128.0 / 255, 0});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-002.html
test$("karm-gfx-wpt-css-css-color-oklch-002") {
    // oklch(0% 0 0), blacksquare-ref.html: #000000
    return _expectSameColor(_driver, {0, 0, Some(0)}, {0, 0, 0});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-003.html
test$("karm-gfx-wpt-css-css-color-oklch-003") {
    // oklch(100% 0 0), whitesquare-ref.html: #FFFFFF
    return _expectSameColor(_driver, {1, 0, Some(0)}, {1, 1, 1});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-004.html
test$("karm-gfx-wpt-css-css-color-oklch-004") {
    // oklch(50% 0.2 0), oklch-004-ref.html: rgb(70.492% 2.351% 37.073%)
    return _expectSameColor(_driver, {0.5, 0.2, Some(0)}, {0.70492, 0.02351, 0.37073});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-005.html
test$("karm-gfx-wpt-css-css-color-oklch-005") {
    // oklch(50% 0.2 270), oklch-005-ref.html: rgb(23.056% 31.73% 82.628%)
    return _expectSameColor(_driver, {0.5, 0.2, Some(270)}, {0.23056, 0.3173, 0.82628});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-006.html
test$("karm-gfx-wpt-css-css-color-oklch-006") {
    // oklch(80% 0.15 160), oklch-006-ref.html: rgb(32.022% 85.805% 61.147%)
    return _expectSameColor(_driver, {0.8, 0.15, Some(160)}, {0.32022, 0.85805, 0.61147});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/oklch-007.html
test$("karm-gfx-wpt-css-css-color-oklch-007") {
    // oklch(55% 0.15 345), oklch-007-ref.html: rgb(67.293% 27.791% 52.28%)
    return _expectSameColor(_driver, {0.55, 0.15, Some(345)}, {0.67293, 0.27791, 0.5228});
}

// https://github.com/web-platform-tests/wpt/blob/ba6d9f67/css/css-color/parsing/relative-color-out-of-gamut.html
test$("karm-gfx-wpt-css-css-color-parsing-relative-color-out-of-gamut") {
    // rgb(from oklch(1 0.399 336.3) r g b): color(srgb 1.59331 0.35856 1.38647)
    try$(_expectSameColor(_driver, {1, 0.399, Some(336.3)}, {1.59331, 0.35856, 1.38647}));
    // rgb(from oklch(0 0.399 336.3) r g b): color(srgb 0.07651 -0.04579 0.0937)
    try$(_expectSameColor(_driver, {0, 0.399, Some(336.3)}, {0.07651, -0.04579, 0.0937}));
    return Ok();
}

} // namespace Karm::Gfx::Tests
