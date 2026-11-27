export module Karm.Gfx:font;

import Karm.Core;
import Karm.Math;
import Karm.Logger;
import Karm.Ref;

using namespace Karm::Literals;

namespace Karm::Gfx {

export struct Canvas;

export enum struct GlyphAttr : u8 {
    COLORED = 1 << 0,
};

export struct Glyph {
    u16 index;
    u16 font;

    static Glyph const TOFU;

    void hash(Meta::Derive<Hasher> auto& h) const {
        Karm::hash(h, index);
        Karm::hash(h, font);
    }

    bool operator==(Glyph const& other) const = default;

    auto operator<=>(Glyph const& other) const = default;
};

constexpr Glyph Glyph::TOFU{0, 0};

// MARK: Run -------------------------------------------------------------------

export struct RunItem {
    Glyph glyph;
    f64 advance;
    usize runeIndex;
};

export struct Run {
    Vec<RunItem> items;
};

// MARK: FontStyle -------------------------------------------------------------

export enum struct FontStyle {
    NORMAL,
    OBLIQUE,
    ITALIC,

    NO_MATCH,
    _LEN,
};

// MARK: Fonteight -------------------------------------------------------------

export struct FontWeight : Distinct<u16, struct _FontWeightTag> {
    using Distinct::Distinct;

    static FontWeight const THIN;
    static FontWeight const EXTRA_LIGHT;
    static FontWeight const LIGHT;
    static FontWeight const REGULAR;
    static FontWeight const MEDIUM;
    static FontWeight const SEMI_BOLD;
    static FontWeight const BOLD;
    static FontWeight const EXTRA_BOLD;
    static FontWeight const BLACK;

    static FontWeight const NO_MATCH;

    void repr(Io::Emit& e) const {
        if (value() <= 100)
            e("THIN");
        else if (value() <= 200)
            e("EXTRA_LIGHT");
        else if (value() <= 300)
            e("LIGHT");
        else if (value() <= 400)
            e("REGULAR");
        else if (value() <= 500)
            e("MEDIUM");
        else if (value() <= 600)
            e("SEMI_BOLD");
        else if (value() <= 700)
            e("BOLD");
        else if (value() <= 800)
            e("EXTRA_BOLD");
        else if (value() <= 900)
            e("BLACK");
        else if (value() == NO_MATCH.value())
            e("NO_MATCH");
        else
            e("UNKNOWN");
    }

    u16 delta(FontWeight other) {
        if (other > *this)
            return (other - *this).value();
        return (*this - other).value();
    }

    FontWeight lighter() const {
        if (value() < 100)
            return FontWeight{value()};
        if (value() < 350)
            return THIN;
        if (value() < 550)
            return THIN;
        if (value() < 750)
            return REGULAR;
        if (value() < 900)
            return BOLD;
        return BOLD;
    }

    FontWeight bolder() const {
        if (value() < 100)
            return REGULAR;
        if (value() < 350)
            return REGULAR;
        if (value() < 550)
            return BOLD;
        if (value() < 750)
            return BLACK;
        if (value() < 900)
            return BLACK;
        return FontWeight{value()};
    }

    FontWeight operator+(FontWeight const& other) const {
        return FontWeight(value() + other.value());
    }

    FontWeight operator-(FontWeight const& other) const {
        return FontWeight(value() - other.value());
    }
};

constexpr FontWeight FontWeight::THIN{100};
constexpr FontWeight FontWeight::EXTRA_LIGHT{200};
constexpr FontWeight FontWeight::LIGHT{300};
constexpr FontWeight FontWeight::REGULAR{400};
constexpr FontWeight FontWeight::MEDIUM{500};
constexpr FontWeight FontWeight::SEMI_BOLD{600};
constexpr FontWeight FontWeight::BOLD{700};
constexpr FontWeight FontWeight::EXTRA_BOLD{800};
constexpr FontWeight FontWeight::BLACK{900};

constexpr FontWeight FontWeight::NO_MATCH{Limits<u16>::MAX};

// MARK: FontStretch -----------------------------------------------------------

export struct FontStretch : Distinct<u16, struct _FontStretchTag> {
    using Distinct::Distinct;

    static FontStretch const ULTRA_CONDENSED;
    static FontStretch const EXTRA_CONDENSED;
    static FontStretch const CONDENSED;
    static FontStretch const SEMI_CONDENSED;
    static FontStretch const NORMAL;
    static FontStretch const SEMI_EXPANDED;
    static FontStretch const EXPANDED;
    static FontStretch const EXTRA_EXPANDED;
    static FontStretch const ULTRA_EXPANDED;

    static FontStretch const NO_MATCH;

    static FontStretch fromPercent(f64 f) {
        return FontStretch{static_cast<u16>(f * 10)};
    }

    void repr(Io::Emit& e) const {
        if (value() <= 100)
            e("ULTRA_CONDENSED");
        else if (value() <= 200)
            e("EXTRA_CONDENSED");
        else if (value() <= 300)
            e("CONDENSED");
        else if (value() <= 400)
            e("SEMI_CONDENSED");
        else if (value() <= 500)
            e("NORMAL");
        else if (value() <= 600)
            e("SEMI_EXPANDED");
        else if (value() <= 700)
            e("EXPANDED");
        else if (value() <= 800)
            e("EXTRA_EXPANDED");
        else if (value() <= 900)
            e("ULTRA_EXPANDED");
        else if (value() == NO_MATCH.value())
            e("NO_MATCH");
        else
            e("UNKNOWN");
    }

    u16 delta(FontStretch other) {
        if (other > *this) {
            return (other - *this).value();
        } else {
            return (*this - other).value();
        }
    }
};

constexpr FontStretch FontStretch::ULTRA_CONDENSED{500};
constexpr FontStretch FontStretch::EXTRA_CONDENSED{625};
constexpr FontStretch FontStretch::CONDENSED{750};
constexpr FontStretch FontStretch::SEMI_CONDENSED{875};
constexpr FontStretch FontStretch::NORMAL{1000};
constexpr FontStretch FontStretch::SEMI_EXPANDED{1125};
constexpr FontStretch FontStretch::EXPANDED{1250};
constexpr FontStretch FontStretch::EXTRA_EXPANDED{1500};
constexpr FontStretch FontStretch::ULTRA_EXPANDED{2000};

constexpr FontStretch FontStretch::NO_MATCH{Limits<u16>::MAX};

// MARK: Monospace -------------------------------------------------------------

export enum struct Monospace {
    NO,
    YES,

    _LEN,
};

// MARK: Family ----------------------------------------------------------------

export enum struct GenericFamily {
    SERIF,
    SANS_SERIF,
    MONOSPACE,
    CURSIVE,
    FANTASY,

    SYSTEM,
    EMOJI,
    MATH,
    FANGSONG,

    _LEN,
};

// MARK: FontAttrs -------------------------------------------------------------

export struct FontAttrs {
    Symbol family = ""_sym;
    FontWeight weight = FontWeight::REGULAR;
    FontStretch stretch = FontStretch::NORMAL;
    FontStyle style = FontStyle::NORMAL;
    Monospace monospace = Monospace::NO;

    void repr(Io::Emit& e) const {
        e.ln("family: {:#}", family);
        e.ln("weight: {}", weight);
        e.ln("stretch: {}", stretch);
        e.ln("style: {}", style);
        e.ln("monospace: {}", monospace);
    }

    bool normal() const {
        return weight == FontWeight::REGULAR and
               stretch == FontStretch::NORMAL and
               style == FontStyle::NORMAL and
               monospace == Monospace::NO;
    }

    void hash(Meta::Derive<Hasher> auto& h) const {
        Karm::hash(h, family);
        Karm::hash(h, weight);
        Karm::hash(h, stretch);
        Karm::hash(h, style);
        Karm::hash(h, monospace);
    }

    bool operator==(FontAttrs const&) const = default;

    auto operator<=>(FontAttrs const& other) const {
        // NOTE: Comparison order is important
        auto ordr = family <=> other.family;
        if (ordr != 0)
            return ordr;

        ordr = style <=> other.style;
        if (ordr != 0)
            return ordr;

        ordr = stretch <=> other.stretch;
        if (ordr != 0)
            return ordr;

        return weight <=> other.weight;
    }
};

// MARK: Font Metrics ----------------------------------------------------------

/**
   _____       _             _                          <- ascend
  / ____|     | |           | |                         <- captop/cap height
 | |  __ _   _| |_ ___ _ __ | |__   ___ _ __ __ _
 | | |_ | | | | __/ _ \ '_ \| '_ \ / _ \ '__/ _` |
 | |__| | |_| | ||  __/ | | | |_) |  __/ | | (_| |
  \_____|\__,_|\__\___|_| |_|_.__/ \___|_|  \__, |      <- baseline (origin)
                                             __/ |
                                            |___/       <- descend
 | ---- |                                               ...advance

                                                        <- line gap
*/
export struct FontMetrics {
    f64 ascend;
    f64 captop;
    f64 descend;
    f64 linegap;
    f64 advance;
    f64 xHeight;

    f64 lineheight() {
        return ascend + descend + linegap;
    }

    // MARK: Baselines ---------------------------------------------------------
    // Theses are relative to the origin (0, 0) of the font metrics.

    f64 xMiddleBaseline() {
        return (ascend + descend) / 2;
    }

    f64 alphabeticBaseline() {
        return ascend;
    }

    // MARK: Transformations ---------------------------------------------------

    FontMetrics combine(FontMetrics other) {
        return {
            .ascend = max(ascend, other.ascend),
            .captop = max(captop, other.captop),
            .descend = max(descend, other.descend),
            .linegap = max(linegap, other.linegap),
            .advance = max(advance, other.advance),
            .xHeight = max(xHeight, other.xHeight),
        };
    }

    FontMetrics scale(f64 factor) {
        return {
            .ascend = ascend * factor,
            .captop = captop * factor,
            .descend = descend * factor,
            .linegap = linegap * factor,
            .advance = advance * factor,
            .xHeight = xHeight * factor,
        };
    }
};

export struct FontMeasure {
    Math::Rectf capbound;
    Math::Rectf linebound;
    Math::Vec2f baseline;
};

export struct FontSubset {
    Ref::Uti format;
    Vec<u8> data = {};
    Vec<Glyph> glyphs = {};
};

export struct Fontface {
    static Rc<Fontface> fallback();

    virtual ~Fontface() = default;

    mutable Opt<f64> _zeroAdvance = NONE;

    f64 zeroAdvance() const {
        if (not _zeroAdvance)
            _zeroAdvance = Some(advance(glyph('0')));
        return *_zeroAdvance;
    }

    virtual FontMetrics metrics() const = 0;

    virtual FontAttrs attrs() const = 0;

    virtual Run shape(Slice<Rune> runes) const = 0;

    virtual Glyph glyph(Rune rune) const = 0;

    virtual f64 advance(Glyph glyph) const = 0;

    virtual f64 kern(Glyph prev, Glyph curr) const = 0;

    virtual void glyphContour(Canvas& g, Glyph glyph) const = 0;

    virtual Flags<GlyphAttr> glyphAttr(Glyph) const { return NONE; }

    virtual void paintGlyph(Canvas& g, Glyph glyph) const;

    virtual Res<FontSubset> subset(Slice<Glyph>) const {
        return Error::notImplemented("font subsetting not supported");
    }
};

export struct FontAdjust {
    f64 ascent = 1;
    f64 descent = 1;
    f64 linegap = 1;
    f64 sizeAdjust = 1;

    FontAdjust combine(FontAdjust other) const {
        return {
            .ascent = ascent * other.ascent,
            .descent = descent * other.descent,
            .linegap = linegap * other.linegap,
            .sizeAdjust = sizeAdjust * other.sizeAdjust,
        };
    }
};

// MARK: FontFamily ------------------------------------------------------------

export struct FontFamily : Fontface {
    struct Member {
        FontAdjust adjust;
        Rc<Fontface> face;
        Opt<Ranges<Range<Rune>>> ranges;
    };

    FontAdjust _adjust;
    Vec<Member> _members;
    mutable Opt<FontMetrics> _cachedMetrics;

    FontFamily(Vec<Member> members) : _members(std::move(members)) {}

    FontMetrics metrics() const override {
        if (_cachedMetrics.has())
            return _cachedMetrics.expect();

        FontMetrics metrics = {};

        for (auto& member : _members) {
            auto m = metrics.combine(member.face->metrics());
            auto& a = member.adjust;

            m.ascend *= a.ascent * _adjust.ascent;
            m.descend *= a.descent * _adjust.descent;
            m.linegap *= a.linegap * _adjust.linegap;

            metrics = metrics.combine(m);
        }

        // ex and cap units come from the first available font, not the tallest fallback.
        if (any(_members)) {
            auto primary = first(_members).face->metrics();
            metrics.xHeight = primary.xHeight;
            metrics.captop = primary.captop;
        }

        _cachedMetrics.emplace(metrics);
        return metrics;
    }

    FontAttrs attrs() const override {
        FontAttrs attrs;

        StringBuilder familyName;
        for (auto& member : _members) {
            if (familyName.len())
                familyName.append(" | "s);
            familyName.append(member.face->attrs().family.str());
        }

        attrs.family = Symbol::from(familyName.take());

        return attrs;
    }

    Glyph glyph(Rune rune) const override {
        Glyph res = Glyph::TOFU;

        for (usize i = 0; i < _members.len(); i++) {
            auto& member = _members[i];
            if (member.ranges and not member.ranges->contains({rune, 1})) {
                continue;
            }

            res = member.face->glyph(rune);
            if (res != Glyph::TOFU) {
                res.font = i;
                break;
            }
        }

        if (res == Glyph::TOFU)
            logWarn("failed to find glyph for rune: {:x}", rune);

        return res;
    }

    f64 advance(Glyph glyph) const override {
        auto& member = _members[glyph.font];
        auto a = member.face->advance(glyph);
        return a * member.adjust.sizeAdjust * _adjust.sizeAdjust;
    }

    f64 kern(Glyph prev, Glyph curr) const override {
        if (prev.font != curr.font)
            return 0;

        auto& member = _members[prev.font];
        auto k = member.face->kern(prev, curr);
        return k * member.adjust.sizeAdjust * _adjust.sizeAdjust;
    }

    void glyphContour(Canvas& g, Glyph glyph) const override;

    Flags<GlyphAttr> glyphAttr(Glyph glyph) const override;

    void paintGlyph(Canvas& g, Glyph glyph) const override;
};

// MARK: Font ------------------------------------------------------------------

export struct Font {
    Rc<Fontface> fontface;
    f64 fontsize;
    f64 lineheight = 1.2;

    static Font fallback();

    FontMetrics metrics() const {
        auto m = fontface->metrics();

        m.advance *= fontsize;
        m.ascend *= fontsize;
        m.captop *= fontsize;
        m.xHeight *= fontsize;
        m.descend *= fontsize;
        m.linegap *= fontsize;

        // Spread linegap evenly between lines
        m.linegap += (lineheight - 1) * (m.ascend + m.descend);

        return m;
    }

    Run shape(Slice<Rune> runes) const {
        auto run = fontface->shape(runes);
        for (auto& i : run.items)
            i.advance *= fontsize;
        return run;
    }

    Glyph glyph(Rune rune) const {
        return fontface->glyph(rune);
    }

    f64 advance(Glyph glyph) const {
        return fontface->advance(glyph) * fontsize;
    }

    f64 kern(Glyph prev, Glyph curr) const {
        return fontface->kern(prev, curr) * fontsize;
    }

    FontMeasure measure(Glyph glyph) const {
        auto m = metrics();
        auto adv = advance(glyph);

        return {
            .capbound = {adv, m.captop + m.descend},
            .linebound = {adv, m.ascend + m.descend + m.linegap},
            .baseline = {0, m.ascend},
        };
    }

    void glyphContour(Canvas& g, Glyph glyph) const;

    // Metrics

    f64 fontSize() const {
        return fontsize;
    }

    f64 xHeight() const {
        return metrics().xHeight;
    }

    f64 capHeight() const {
        return metrics().captop;
    }

    f64 zeroAdvance() const {
        return fontface->zeroAdvance() * fontsize;
    }

    f64 lineHeight() const {
        return metrics().lineheight();
    }
};

} // namespace Karm::Gfx
