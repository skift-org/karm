export module Karm.I18n:locale;

import Karm.Core;

using namespace Karm::Literals;

namespace Karm::I18n {

// https://www.rfc-editor.org/info/rfc5646/
export struct LangTag {
    String _str;
};

// https://www.rfc-editor.org/rfc/rfc4647#section-3.3.2
export struct LangRange {
    String _str;

    Str str() const {
        return _str;
    }

    bool match(LangTag lang) const {
        auto tag = iterSplit(lang._str, '-') | Collect<Vec<Str>>();
        auto ranges = iterSplit(_str, '-') | Collect<Vec<Str>>();

        if (not tag or not ranges)
            return false;

        if (ranges[0] != "*"s and not eqCi(ranges[0], tag[0]))
            return false;

        usize i = 1, j = 1;
        while (i < ranges.len()) {
            if (ranges[i] == "*"s) {
                i++;
            } else if (j >= tag.len()) {
                return false;
            } else if (eqCi(ranges[i], tag[j])) {
                i++;
                j++;
            } else if (tag[j].len() == 1) {
                return false;
            } else {
                j++;
            }
        }

        return true;
    }

    bool operator==(LangRange const&) const = default;

    void repr(Io::Emit& e) const {
        e("{}", _str);
    }
};

} // namespace Karm::I18n
