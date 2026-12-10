export module Karm.Icu:script;

import Karm.Core;

import :ucd;

namespace Karm::Icu {

export struct ScriptSegmenter {
    struct ParentStackEntry {
        Rune rune;
        Script script;
    };

    Script _previousScript;
    Vec<ParentStackEntry> _parentStack;

    ScriptSegmenter(Script script = Script::LATIN)
        : _previousScript(script) {}

    Script advance(Rune r) {
        auto props = Properties::of(r);
        auto currentScript = props.script();

        if (currentScript == Script::INHERITED)
            currentScript = _previousScript;

        if (currentScript == Script::COMMON) {
            auto pairedBracketType = props.bidiPairedBracketType();
            if (pairedBracketType == BidiPairedBracketType::OPEN) {
                currentScript = _previousScript;
                _parentStack.pushBack({r, currentScript});
            } else if (pairedBracketType == BidiPairedBracketType::CLOSE) {
                auto pair = props.bidiPairedBracket();
                Opt<usize> matchingIndex;
                for (auto& [entry, i] : iter(_parentStack) | Index())
                    if (entry.rune == pair)
                        matchingIndex = Some(i);

                if (auto const& [mi] = matchingIndex) {
                    currentScript = _parentStack[mi].script;
                    _parentStack.resize(mi);
                }
            } else {
                currentScript = _previousScript;
            }
        }

        _previousScript = currentScript;
        return currentScript;
    }
};

} // namespace Karm::Icu