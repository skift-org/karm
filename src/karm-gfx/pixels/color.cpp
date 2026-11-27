module;

#include <karm/macros>

export module Karm.Gfx.Pixels:color;

import Karm.Core;
import Karm.Math;

namespace Karm::Gfx {

export struct Color {
    u8 red, green, blue, alpha;

    always_inline static constexpr Color fromHex(u32 hex) {
        return {
            static_cast<u8>((hex >> 16) & 0xFF),
            static_cast<u8>((hex >> 8) & 0xFF),
            static_cast<u8>(hex & 0xFF),
            static_cast<u8>(0xFF),
        };
    }

    always_inline static constexpr Color fromPacked(u32 hex) {
        return {
            static_cast<u8>((hex >> 24) & 0xFF),
            static_cast<u8>((hex >> 16) & 0xFF),
            static_cast<u8>((hex >> 8) & 0xFF),
            static_cast<u8>((hex >> 0) & 0xFF),
        };
    }

    always_inline constexpr u32 packed() const {
        return (static_cast<u32>(red) << 24) |
               (static_cast<u32>(green) << 16) |
               (static_cast<u32>(blue) << 8) |
               (static_cast<u32>(alpha) << 0);
    }

    always_inline static constexpr Color fromRgb(u8 red, u8 green, u8 blue) {
        return {red, green, blue, 255};
    }

    always_inline static constexpr Color fromRgba(u8 red, u8 green, u8 blue, u8 alpha) {
        return {red, green, blue, alpha};
    }

    always_inline static constexpr Color fromFloats(Math::Vec4f v) {
        return {
            clampTo<u8>(v.x * 255),
            clampTo<u8>(v.y * 255),
            clampTo<u8>(v.z * 255),
            clampTo<u8>(v.w * 255),
        };
    }

    always_inline constexpr Color()
        : red(0), green(0), blue(0), alpha(0) {}

    always_inline constexpr Color(u8 red, u8 green, u8 blue, u8 alpha = 255)
        : red(red), green(green), blue(blue), alpha(alpha) {}

    always_inline constexpr Color(Math::Vec4u v)
        : red(v.x), green(v.y), blue(v.z), alpha(v.w) {}

    always_inline constexpr Color blendOver(Color const background) const {
        if (alpha == 0xff) {
            return *this;
        } else if (alpha == 0) {
            return background;
        } else if (background.alpha == 255u) {
            return {
                static_cast<u8>((background.red * 255u * (255u - alpha) + 255u * alpha * red) / 65025),
                static_cast<u8>((background.green * 255u * (255u - alpha) + 255u * alpha * green) / 65025),
                static_cast<u8>((background.blue * 255u * (255u - alpha) + 255u * alpha * blue) / 65025),
                static_cast<u8>(255),
            };
        } else {
            u16 d = 255u * (background.alpha + alpha) - background.alpha * alpha;

            return {
                static_cast<u8>((background.red * background.alpha * (255u - alpha) + 255u * alpha * red) / d),
                static_cast<u8>((background.green * background.alpha * (255u - alpha) + 255u * alpha * green) / d),
                static_cast<u8>((background.blue * background.alpha * (255u - alpha) + 255u * alpha * blue) / d),
                static_cast<u8>(d / 255u),
            };
        }
    }

    always_inline constexpr bool transparent() const {
        return alpha == 0;
    }

    always_inline constexpr Color premultiply() const {
        f64 a = alpha / 255.0f;
        return {
            static_cast<u8>(Math::round(red * a)),
            static_cast<u8>(Math::round(green * a)),
            static_cast<u8>(Math::round(blue * a)),
            static_cast<u8>(alpha),
        };
    }

    always_inline constexpr Color unpremultiply() const {
        f64 a = alpha / 255.0f;
        return {
            static_cast<u8>(Math::round(red / a)),
            static_cast<u8>(Math::round(green / a)),
            static_cast<u8>(Math::round(blue / a)),
            static_cast<u8>(alpha),
        };
    }

    always_inline constexpr Color lerpWith(Color const other, f64 const t) const {
        return {
            static_cast<u8>(red + (other.red - red) * t),
            static_cast<u8>(green + (other.green - green) * t),
            static_cast<u8>(blue + (other.blue - blue) * t),
            static_cast<u8>(alpha + (other.alpha - alpha) * t),
        };
    }

    always_inline constexpr Color withOpacity(f64 const opacity) const {
        return {
            static_cast<u8>(red),
            static_cast<u8>(green),
            static_cast<u8>(blue),
            static_cast<u8>(alpha * opacity),
        };
    }

    always_inline constexpr Color withAlpha(u8 const alpha) const {
        return {
            static_cast<u8>(red),
            static_cast<u8>(green),
            static_cast<u8>(blue),
            alpha,
        };
    }

    always_inline constexpr operator Math::Vec4u() const {
        return {
            static_cast<u32>(red),
            static_cast<u32>(green),
            static_cast<u32>(blue),
            static_cast<u32>(alpha),
        };
    }

    always_inline constexpr f64 luminance() const {
        auto r = red / 255.0;
        auto g = green / 255.0;
        auto b = blue / 255.0;
        return Math::sqrt(0.299 * r * r + 0.587 * g * g + 0.114 * b * b);
    }

    always_inline constexpr Color sample(Math::Vec2f) const {
        return *this;
    }

    always_inline constexpr Math::Vec4f vec4() const {
        return {
            red / 255.,
            green / 255.,
            blue / 255.,
            alpha / 255.,
        };
    }

    void repr(Io::Emit& e) const {
        e("(color #{:02x}{:02x}{:02x}{:02x})", red, green, blue, alpha);
    }

    auto operator<=>(Color const& other) const = default;
    bool operator==(Color const& other) const = default;
};

struct HueValueChroma {
    f64 hue;
    f64 value;
    f64 chroma;
};

static HueValueChroma _rgbToHueValueChroma(Color color) {
    f64 r = color.red / 255.0;
    f64 g = color.green / 255.0;
    f64 b = color.blue / 255.0;

    f64 rgbMax = Karm::max(r, g, b);
    f64 rgbMin = Karm::min(r, g, b);

    f64 delta = rgbMax - rgbMin;

    f64 hue = 0.0;
    if (delta != 0.0) {
        if (rgbMax == r) {
            hue = (g - b) / delta;
        } else if (rgbMax == g) {
            hue = 2.0 + (b - r) / delta;
        } else if (rgbMax == b) {
            hue = 4.0 + (r - g) / delta;
        }
    }

    hue *= 60.0;
    if (hue < 0.0) {
        hue += 360.0;
    }

    return {hue, rgbMax, delta};
}

static Color _chromaHueMinCompToRgb(f64 c, f64 h, f64 m) {
    f64 x = c * (1.0 - Math::abs(Math::fmod(h / 60.0, 2.0) - 1.0));

    f64 r = 0.0;
    f64 g = 0.0;
    f64 b = 0.0;

    if (h < 60.0) {
        r = c;
        g = x;
    } else if (h < 120.0) {
        r = x;
        g = c;
    } else if (h < 180.0) {
        g = c;
        b = x;
    } else if (h < 240.0) {
        g = x;
        b = c;
    } else if (h < 300.0) {
        r = x;
        b = c;
    } else {
        r = c;
        b = x;
    }

    return {
        static_cast<u8>(Math::round((r + m) * 255.0)),
        static_cast<u8>(Math::round((g + m) * 255.0)),
        static_cast<u8>(Math::round((b + m) * 255.0)),
    };
}

export struct Hsv {
    f64 hue, saturation, value;

    Hsv withHue(f64 hue) const {
        return {hue, saturation, value};
    }

    Hsv withSaturation(f64 saturation) const {
        return {hue, saturation, value};
    }

    Hsv withValue(f64 value) const {
        return {hue, saturation, value};
    }

    auto operator<=>(Hsv const& other) const = default;

    bool operator==(Hsv const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(hsv {} {} {})", hue, saturation, value);
    }
};

export Hsv rgbToHsv(Color color) {
    auto [hue, value, chroma] = _rgbToHueValueChroma(color);

    f64 saturation = value == 0.0f ? 0.0f : chroma / value;

    return {hue, saturation, value};
}

export Color hsvToRgb(Hsv hsv) {
    f64 h = hsv.hue;
    f64 s = hsv.saturation;
    f64 v = hsv.value;

    f64 c = v * s;
    f64 minComp = v - c;

    return _chromaHueMinCompToRgb(c, h, minComp).withOpacity(1);
}

export struct Hsl {
    f64 hue, saturation, lightness;

    Hsl(f64 hue, f64 saturation, f64 lightness)
        : hue(Math::fmod(hue, 360.0)),
          saturation(clamp01(saturation)),
          lightness(clamp01(lightness)) {}

    Hsl withHue(f64 hue) const {
        return {hue, saturation, lightness};
    }

    Hsl withSaturation(f64 saturation) const {
        return {hue, saturation, lightness};
    }

    Hsl withLightness(f64 lightness) const {
        return {hue, saturation, lightness};
    }

    always_inline Hsl lerpWith(Hsl const other, f64 const t) const {
        return {
            Math::fmod(hue + (other.hue - hue) * t, 360.0),
            saturation + (other.saturation - saturation) * t,
            lightness + (other.lightness - lightness) * t,
        };
    }

    auto operator<=>(Hsl const& other) const = default;

    bool operator==(Hsl const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(hsl {} {} {})", hue, saturation, lightness);
    }
};

export Hsl rgbToHsl(Color color) {
    auto [hue, value, chroma] = _rgbToHueValueChroma(color);

    f64 lightness = value - chroma / 2.0f;
    f64 saturation =
        lightness == 0.0f or lightness == 1.0f
            ? 0.0f
            : (value - lightness) / Karm::min(lightness, 1.0f - lightness);

    return {hue, saturation, lightness};
}

export Color hslToRgb(Hsl hsl) {
    f64 h = hsl.hue;
    f64 s = hsl.saturation;
    f64 l = hsl.lightness;

    f64 c = (1.0f - Math::abs(2.0 * l - 1.0)) * s;
    f64 minComp = l - c / 2.0;

    return _chromaHueMinCompToRgb(c, h, minComp);
}

export struct YCbCr {
    f32 y, cb, cr;

    always_inline f32 operator[](usize i) const {
        switch (i) {
        case 0:
            return y;
        case 1:
            return cb;
        case 2:
            return cr;
        default:
            return 0;
        }
    }

    always_inline auto operator<=>(YCbCr const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(ycbcr {} {} {})", y, cb, cr);
    }
};

export YCbCr rgbToYCbCr(Color color) {
    YCbCr yCbCr;
    yCbCr.y = 0.299 * color.red + 0.587 * color.green + 0.114 * color.blue;
    yCbCr.cb = 128 - 0.168736 * color.red - 0.331264 * color.green + 0.5 * color.blue;
    yCbCr.cr = 128 + 0.5 * color.red - 0.418688 * color.green - 0.081312 * color.blue;
    return yCbCr;
}

export Color yCbCrToRgb(YCbCr yCbCr) {
    float r = yCbCr.y + 1.402f * yCbCr.cr + 128;
    float g = yCbCr.y - 0.344f * yCbCr.cb - 0.714f * yCbCr.cr + 128;
    float b = yCbCr.y + 1.772f * yCbCr.cb + 128;

    r = clamp(r, 0.0f, 255.0f);
    g = clamp(g, 0.0f, 255.0f);
    b = clamp(b, 0.0f, 255.0f);
    return Gfx::Color::fromRgba(r, g, b, 255);
}

// MARK: sRGB-related functions ------------------------------------------------

// This software or document includes material copied from or derived from
// CSS Color Module Level 4, https://drafts.csswg.org/css-color-4/.
// Copyright © 2026 World Wide Web Consortium.
// https://www.w3.org/copyright/software-license-2023/

// https://drafts.csswg.org/css-color-4/#color-conversion-code
// https://drafts.csswg.org/css-color-4/#color-difference-OK

// NOTE: The matrices are written in row-major order as in the specification, Math::Mat3f is column-major so they
//       are transposed.

export struct Srgb {
    f64 r, g, b;

    bool operator==(Srgb const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(srgb {} {} {})", r, g, b);
    }
};

export struct LinearSrgb {
    f64 r, g, b;

    bool operator==(LinearSrgb const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(linear-srgb {} {} {})", r, g, b);
    }
};

export struct Xyz {
    f64 x, y, z;

    bool operator==(Xyz const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(xyz {} {} {})", x, y, z);
    }
};

export LinearSrgb srgbToLinear(Srgb rgb) {
    // https://en.wikipedia.org/wiki/SRGB
    // Extended transfer function:
    // for negative values, linear portion is extended on reflection of axis,
    // then reflected power function is used.
    auto map = [](f64 val) {
        f64 sign = val < 0 ? -1 : 1;
        f64 abs = Math::abs(val);

        if (abs <= 0.04045) {
            return val / 12.92;
        }

        return sign * (Math::pow((abs + 0.055) / 1.055, 2.4));
    };
    return {map(rgb.r), map(rgb.g), map(rgb.b)};
}

export Srgb linearToSrgb(LinearSrgb rgb) {
    // https://en.wikipedia.org/wiki/SRGB
    // Extended transfer function:
    // For negative values, linear portion extends on reflection
    // of axis, then uses reflected pow below that
    auto map = [](f64 val) {
        f64 sign = val < 0 ? -1 : 1;
        f64 abs = Math::abs(val);

        if (abs > 0.0031308) {
            return sign * (1.055 * Math::pow(abs, 1 / 2.4) - 0.055);
        }

        return 12.92 * val;
    };
    return {map(rgb.r), map(rgb.g), map(rgb.b)};
}

export Xyz linearSrgbToXyz(LinearSrgb rgb) {
    // clang-format off
    static Math::Mat3f const LINEAR_SRGB_TO_XYZ = Math::Mat3f{
        506752.0 / 1228815,  87881.0 / 245763,   12673.0 /   70218,
         87098.0 /  409605, 175762.0 / 245763,   12673.0 /  175545,
          7918.0 /  409605,  87881.0 / 737289, 1001167.0 / 1053270,
    }.transposed();
    // clang-format on

    auto xyz = LINEAR_SRGB_TO_XYZ * Math::Vec3f{rgb.r, rgb.g, rgb.b};
    return {xyz.x, xyz.y, xyz.z};
}

export LinearSrgb xyzToLinearSrgb(Xyz xyz) {
    // clang-format off
    static Math::Mat3f const XYZ_TO_LINEAR_SRGB = Math::Mat3f{
          12831.0 /   3959,    -329.0 /    214, -1974.0 /   3959,
        -851781.0 / 878810, 1648619.0 / 878810, 36519.0 / 878810,
            705.0 /  12673,   -2585.0 /  12673,   705.0 /    667,
    }.transposed();
    // clang-format on

    auto rgb = XYZ_TO_LINEAR_SRGB * Math::Vec3f{xyz.x, xyz.y, xyz.z};
    return {rgb.r, rgb.g, rgb.b};
}

// MARK: OKLab and OKLCH -------------------------------------------------------

// https://bottosson.github.io/posts/oklab/

// XYZ <-> LMS matrices recalculated for consistent reference white
// see https://github.com/w3c/csswg-drafts/issues/6642#issuecomment-943521484
// recalculated for 64bit precision
// see https://github.com/color-js/color.js/pull/357

export struct Oklab {
    f64 l, a, b;

    bool operator==(Oklab const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(oklab {} {} {})", l, a, b);
    }
};

export struct Oklch {
    f64 l, c;
    Opt<f64> h;

    bool operator==(Oklch const& other) const = default;

    void repr(Io::Emit& e) const {
        e("(oklch {} {} {})", l, c, h);
    }
};

export Oklab xyzToOklab(Xyz xyz) {
    // clang-format off
    static Math::Mat3f const XYZ_TO_LMS = Math::Mat3f{
        0.8190224379967030, 0.3619062600528904, -0.1288737815209879,
        0.0329836539323885, 0.9292868615863434,  0.0361446663506424,
        0.0481771893596242, 0.2642395317527308,  0.6335478284694309,
    }.transposed();
    static Math::Mat3f const LMS_TO_OKLAB = Math::Mat3f{
        0.2104542683093140,  0.7936177747023054, -0.0040720430116193,
        1.9779985324311684, -2.4285922420485799,  0.4505937096174110,
        0.0259040424655478,  0.7827717124575296, -0.8086757549230774,
    }.transposed();
    // clang-format on

    auto lms = XYZ_TO_LMS * Math::Vec3f{xyz.x, xyz.y, xyz.z};
    auto oklab = LMS_TO_OKLAB * Math::Vec3f{Math::cbrt(lms.x), Math::cbrt(lms.y), Math::cbrt(lms.z)};
    return {oklab.x, oklab.y, oklab.z};
}

export Xyz oklabToXyz(Oklab oklab) {
    // clang-format off
    static Math::Mat3f const LMS_TO_XYZ = Math::Mat3f{
         1.2268798758459243, -0.5578149944602171,  0.2813910456659647,
        -0.0405757452148008,  1.1122868032803170, -0.0717110580655164,
        -0.0763729366746601, -0.4214933324022432,  1.5869240198367816,
    }.transposed();
    static Math::Mat3f const OKLAB_TO_LMS = Math::Mat3f{
        1.0000000000000000,  0.3963377773761749,  0.2158037573099136,
        1.0000000000000000, -0.1055613458156586, -0.0638541728258133,
        1.0000000000000000, -0.0894841775298119, -1.2914855480194092,
    }.transposed();
    // clang-format on

    auto lmsNl = OKLAB_TO_LMS * Math::Vec3f{oklab.l, oklab.a, oklab.b};
    auto xyz = LMS_TO_XYZ * Math::Vec3f{Math::pow(lmsNl.x, 3.0), Math::pow(lmsNl.y, 3.0), Math::pow(lmsNl.z, 3.0)};
    return {xyz.x, xyz.y, xyz.z};
}

export Oklch oklabToOklch(Oklab oklab) {
    static constexpr f64 EPSILON = 0.000004;
    f64 hue = Math::atan2(oklab.b, oklab.a) * 180 / Math::PI;
    f64 chroma = Math::sqrt(Math::pow(oklab.a, 2.0) + Math::pow(oklab.b, 2.0));
    if (hue < 0) {
        hue = hue + 360;
    }
    if (chroma <= EPSILON) {
        // NOTE: NONE is used instead of NaN.
        return {oklab.l, chroma, NONE};
    }
    return {oklab.l, chroma, Some(hue)};
}

export Oklab oklchToOklab(Oklch oklch) {
    // https://drafts.csswg.org/css-color-4/#missing
    // For all other purposes, a missing component behaves as a zero value
    f64 hue = oklch.h.unwrapOr(0);
    return {
        oklch.l,
        oklch.c * Math::cos(hue * Math::PI / 180),
        oklch.c * Math::sin(hue * Math::PI / 180),
    };
}

export Srgb oklabToSrgb(Oklab oklab) {
    return linearToSrgb(xyzToLinearSrgb(oklabToXyz(oklab)));
}

export Srgb oklchToSrgb(Oklch oklch) {
    return oklabToSrgb(oklchToOklab(oklch));
}

export Oklab srgbToOklab(Srgb srgb) {
    return xyzToOklab(linearSrgbToXyz(srgbToLinear(srgb)));
}

export Oklch srgbToOklch(Srgb srgb) {
    return oklabToOklch(srgbToOklab(srgb));
}

export f64 deltaEOk(Oklab reference, Oklab sample) {
    auto [l1, a1, b1] = reference;
    auto [l2, a2, b2] = sample;
    f64 deltaL = l1 - l2;
    f64 deltaA = a1 - a2;
    f64 deltaB = b1 - b2;
    return Math::sqrt(Math::pow(deltaL, 2.0) + Math::pow(deltaA, 2.0) + Math::pow(deltaB, 2.0));
}

} // namespace Karm::Gfx
