#include <karm/entry>

import Karm.Core;
import Karm.Icu;

using namespace Karm;

struct TextCell {
    Rune rune = '\0';
    Icu::Script script = Icu::Script::COMMON;
    Icu::GraphemeBoundary graphemeBoundary = Icu::GraphemeBoundary::NO;
    Icu::LineBoundary lineBoundary = Icu::LineBoundary::ALLOWED;

    void repr(Io::Emit& e) const {
        e("\n(cell '{:#c}' {:#08x} script:{} graphemeBoundary:{} lineBoundary:{})", rune, rune, script, graphemeBoundary, lineBoundary);
    }
};

Async::Task<> entryPointAsync(Sys::Env&, Async::CancellationToken) {
    Str text =
        // "Grandma Zoë said “תודה רבה” 3 times and “شكرًا” twice to the café baker, shared 鯛焼き with her neighbor प्रिया, and the whole family 👨‍👩‍👧 waved 👋🏽 goodbye 🇯🇵.";
        "123 Hello (Ελληνικά abc) «Русский» 日本「カタカナ」です שלום (עולם) a\u0308 😀 नमस्ते। ok";

    Vec<TextCell> cells;
    Icu::GraphemeSegmenter segmenter = {};
    Icu::LineTailoring tailoring{.words = Icu::WordBreaking::NORMAL};
    Icu::LineSegmenter lineSegmenter = {tailoring};
    Icu::ScriptSegmenter scriptSegmenter;

    for (auto rune : iterRunes(text)) {
        cells.pushBack({
            rune,
            scriptSegmenter.advance(rune),
            segmenter.advance(rune),
            lineSegmenter.advance(rune).current,
        });
    }

    Sys::println("result: {}", cells);
    co_return Ok();
}
