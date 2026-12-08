module;

#include <karm/macros>

export module Karm.Cli:command;

import Karm.Core;
import Karm.Debug;
import Karm.Sys;
import Karm.Ref;
import Karm.Cli.Esc;

using namespace Karm::Literals;
using namespace Karm::Re::Literals;
using namespace Karm::Fmt::Literals;

namespace Karm::Cli {

// MARK: Tokenizer -------------------------------------------------------------

export struct Token {
    enum struct Kind {
        OPERAND,
        OPTION,
        FLAG,
        EXTRA,

        _LEN,
    };

    using enum Kind;

    Kind kind;
    Rune flag = 0;
    Str value = "";

    Token(Str value)
        : Token(OPERAND, value) {}

    Token(Kind kind, Str value)
        : kind(kind), value(value) {}

    Token(Kind kind)
        : kind(kind) {}

    Token(Rune flag)
        : kind(FLAG), flag(flag) {}

    bool operator==(Token const& other) const = default;

    void repr(Io::Emit& e) const {
        if (kind == FLAG)
            e("(token {} {:#c})", kind, flag);
        else
            e("(token {} {:#})", kind, value);
    }
};

export void tokenize(Str arg, Vec<Token>& out) {
    if (arg == "--"s) {
        out.pushBack(Token::EXTRA);
    } else if (arg == "-"s) {
        out.pushBack("-"s);
    } else if (startWith(arg, "--"s) == Match::PARTIAL) {
        out.emplaceBack(Token::OPTION, next(arg, 2));
    } else if (startWith(arg, "-"s) == Match::PARTIAL) {
        Str flags = next(arg, 1);
        for (auto r : iterRunes(flags))
            out.emplaceBack(r);
    } else {
        out.pushBack(arg);
    }
}

export void tokenize(Slice<Str> args, Vec<Token>& out) {
    for (auto& arg : args)
        tokenize(arg, out);
}

export void tokenize(int argc, char** argv, Vec<Token>& out) {
    for (int i = 0; i < argc; ++i)
        tokenize(Str::fromNullterminated(argv[i]), out);
}

// MARK: Values ----------------------------------------------------------------

export template <typename T>
struct ValueParser;

template <typename T>
concept ValueParsable = requires() {
    ValueParser<T>::parse;
};

export template <>
struct ValueParser<bool> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("true|false"s);
    }

    static Res<bool> parse(Karm::Cursor<Token>&) {
        return Ok(true);
    }
};

export template <Meta::Enum T>
struct ValueParser<T> {
    static Res<> usage(Io::TextWriter& w) {
        auto items = enumItems<T>();
        bool first = false;
        for (auto& i : items) {
            if (not first)
                try$(w.writeStr("|"s));
            try$(w.writeStr(i.name));
            first = true;
        }
        return Ok();
    }

    static Res<T> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::invalidInput("expected enum value");

        auto res = try$(valueOfCi<T>(c->value).okOr(Error::invalidInput("expected enum value")));
        c.next();
        return Ok(res);
    }
};

export template <>
struct ValueParser<isize> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("integer"s);
    }

    static Res<isize> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("missing value");

        auto res = try$(Io::atoi(c->value).okOr(Error::other("expected integer")));
        c.next();
        return Ok(res);
    }
};

export template <>
struct ValueParser<DataSize> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("size"s);
    }

    static Res<DataSize> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("missing value");

        Io::SScan scan = c.next().value;

        auto result = Io::atoi(scan);
        if (not result)
            return Error::other("expected integer");

        auto s = scan.remStr();
        auto val = result.expect();

        if (s == "TiB" or s == "T")
            return Ok(DataSize::fromTiB(val));

        if (s == "GiB" or s == "G")
            return Ok(DataSize::fromGiB(val));

        if (s == "MiB" or s == "M")
            return Ok(DataSize::fromMiB(val));

        if (s == "KiB" or s == "K")
            return Ok(DataSize::fromKiB(val));

        if (s == "B" or s == "")
            return Ok(DataSize(val));

        return Error::invalidInput("unknown unit");
    }
};

export template <>
struct ValueParser<Str> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("string"s);
    }

    static Res<Str> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected string");

        return Ok(c.next().value);
    }
};

export template <>
struct ValueParser<Ref::Uuid> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("mime"s);
    }

    static Res<Ref::Uuid> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected mime");

        auto res = try$(Ref::Uuid::parse(c->value));
        c.next();
        return Ok(std::move(res));
    }
};

export template <>
struct ValueParser<Ref::Mime> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("mime"s);
    }

    static Res<Ref::Mime> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected mime");

        return Ok(Ref::Mime{c.next().value});
    }
};

export template <>
struct ValueParser<Ref::Uti> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("uti"s);
    }

    static Res<Ref::Uti> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected uti");

        return Ok(Ref::Uti::fromUtiOrMime(c.next().value));
    }
};

export template <>
struct ValueParser<Ref::Path> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("path"s);
    }

    static Res<Ref::Path> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected path");

        return Ok(Ref::Path::parse(c.next().value));
    }
};

export template <>
struct ValueParser<Ref::Url> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("url"s);
    }

    static Res<Ref::Url> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected url");
        return Ok(Ref::parseUrlOrPath(c.next().value, Sys::globalEnv().cwd()));
    }
};

export template <ValueParsable T>
struct ValueParser<Vec<T>> {
    static Res<> usage(Io::TextWriter& w) {
        ValueParser<T>::usage(w);
        return w.writeStr("..."s);
    }

    static Res<Vec<T>> parse(Karm::Cursor<Token>& c) {
        Vec<T> values;
        while (not c.ended() and c->kind == Token::OPERAND)
            values.pushBack(try$(ValueParser<T>::parse(c)));
        return Ok(values);
    }
};

export template <ValueParsable T>
struct ValueParser<Opt<T>> {
    static Res<> usage(Io::TextWriter& w) {
        return ValueParser<T>::usage(w);
    }

    static Res<Opt<T>> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Ok(NONE);
        return Ok(Some(try$(ValueParser<T>::parse(c))));
    }
};

export template <ValueParsable... Ts>
struct ValueParser<Union<Ts...>> {
    static Res<> usage(Io::TextWriter& w) {
        bool first = true;
        return Meta::all<Ts...>([&w, &first]<typename T>() -> Res<> {
            if (not first)
                try$(w.writeStr(" | "s));
            else
                first = false;
            try$(ValueParser<T>::usage(w));
            return Ok();
        });
    }

    static Res<Union<Ts...>> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("expected union");

        return Meta::any<Ts...>([&c]<typename T>() -> Res<Union<Ts...>> {
            return ValueParser<T>::parse(c);
        });
    }
};

// MARK: Options ---------------------------------------------------------------

export enum struct OptionKind {
    OPTION,
    OPERAND,
    EXTRA,
};

export struct _OptionImpl {
    OptionKind kind;
    Opt<Rune> shortName;
    String longName;
    String description;

    _OptionImpl(
        OptionKind kind,
        Opt<Rune> shortName,
        String longName,
        String description
    ) : kind(kind),
        shortName(shortName),
        longName(std::move(longName)),
        description(std::move(description)) {}

    virtual ~_OptionImpl() = default;

    virtual Res<> parse(Karm::Cursor<Token>& c) = 0;

    virtual Res<> usage(Io::TextWriter& w) {
        if (kind == OptionKind::OPTION) {
            try$(w.writeRune('['));
            if (shortName)
                try$(format(w, "-{:c},", shortName.expect()));
            try$(format(w, "--{}", longName));
            try$(w.writeRune(']'));
        } else if (kind == OptionKind::OPERAND) {
            try$(format(w, "<{}>", longName));
        } else if (kind == OptionKind::EXTRA) {
            try$(format(w, "[-- {}...]", longName));
        }

        return Ok();
    }
};

export template <typename T>
struct OptionImpl : _OptionImpl {
    T value;

    OptionImpl(
        OptionKind kind,
        Opt<Rune> shortName,
        String longName,
        String description,
        T defaultValue
    ) : _OptionImpl(kind, shortName, std::move(longName), std::move(description)),
        value(std::move(defaultValue)) {}

    Res<> parse(Karm::Cursor<Token>& c) override {
        value = try$(ValueParser<T>::parse(c));
        return Ok();
    }
};

export template <typename T>
struct Option {
    Rc<OptionImpl<T>> _impl;

    Option(Rc<OptionImpl<T>> impl)
        : _impl(std::move(impl)) {}

    T const& value() const {
        return _impl->value;
    }

    operator T const&() const {
        return _impl->value;
    }

    operator Rc<_OptionImpl>() {
        return _impl;
    }
};

export using Flag = Option<bool>;

export Flag flag(Opt<Rune> shortName, String longName, String description) {
    return makeRc<OptionImpl<bool>>(OptionKind::OPTION, shortName, longName, description, false);
}

export template <typename T>
Option<T> option(Opt<Rune> shortName, String longName, String description, T defaultValue = {}) {
    return makeRc<OptionImpl<T>>(OptionKind::OPTION, shortName, longName, description, defaultValue);
}

export template <typename T>
Option<T> operand(String longName, String description, T defaultValue = {}) {
    return makeRc<OptionImpl<T>>(OptionKind::OPERAND, NONE, longName, description, defaultValue);
}

export Option<Vec<Str>> extra(String description) {
    return makeRc<OptionImpl<Vec<Str>>>(OptionKind::EXTRA, NONE, ""s, description, Vec<Str>{});
}

// MARK: Debug & Feature Flags -------------------------------------------------

struct DebugFlagDescriptor {
    Str name;
    bool enabled;
};

export template <>
struct ValueParser<DebugFlagDescriptor> {
    static Res<> usage(Io::TextWriter& w) {
        return w.writeStr("<name>[=on|off]"s);
    }

    static Res<DebugFlagDescriptor> parse(Karm::Cursor<Token>& c) {
        if (c.ended() or c->kind != Token::OPERAND)
            return Error::other("missing value");

        Io::SScan scan = c->value;

        DebugFlagDescriptor res;
        res.name = scan.token(Re::oneOrMore(Re::alnum() | '-'_re | '_'_re | '*'_re));
        res.enabled = true;

        if (scan.skip('=')) {
            if (scan.skip("on"))
                res.enabled = true;
            else if (scan.skip("off"))
                res.enabled = false;
            else
                return Error::invalidInput("expected on or off");
        }

        c.next();
        return Ok(res);
    }
};

static Res<bool> handleDescriptors(Debug::FlagType type, Slice<DebugFlagDescriptor> flags) {
    if (flags.len() == 1) {
        if (flags[0].name == "list") {
            Sys::println(type == Debug::DEBUG ? "Debug:" : "Features:");
            for (auto flag = Debug::flags(); flag; flag = flag->next)
                if (flag->type == type)
                    Sys::println(" ({}) {}: {}", flag->enabled ? "✓" : " ", flag->name, flag->description);
            return Ok(true);
        }
    }

    for (auto [name, enabled] : flags)
        try$(Debug::toggleFlag(type, name, enabled));

    return Ok(false);
}

// MARK: Command ---------------------------------------------------------------

static constexpr Cli::Style TTY_TITLE = {.foreground = Cli::WHITE, .bold = true};
static constexpr Cli::Style TTY_OPTION = {.foreground = Cli::WHITE};

export struct Section {
    String title;
    Vec<Rc<_OptionImpl>> options = {};
    String prolog = ""s;
    String epilog = ""s;
};

export struct Command : Meta::Pinned {
    String _longName;
    String _description = ""s;
    Vec<Section> _sections;

    Vec<Rc<Command>> _commands;
    Command* _parent = nullptr;

    Option<bool> _help = flag(Some('h'), "help"s, "Show this help message and exit."s);
    Option<bool> _usage = flag(Some('u'), "usage"s, "Show usage message and exit."s);
    Option<bool> _version = flag(Some('v'), "version"s, "Show version information and exit."s);
    Option<Vec<DebugFlagDescriptor>> _debug = option<Vec<DebugFlagDescriptor>>(
        NONE,
        "debug"s,
        "Toggle or list debug flags by name or wildcard (e.g. karm-*=on or list)"s,
        Vec<DebugFlagDescriptor>{}
    );

    Option<Vec<DebugFlagDescriptor>> _features = option<Vec<DebugFlagDescriptor>>(
        NONE,
        "feature"s,
        "Toggle or list features by name or wildcard (e.g. karm-*=on or list)"s,
        Vec<DebugFlagDescriptor>{}
    );

    bool _partial = false;
    bool _invoked = false;

    Command(
        String longName,
        String description = ""s,
        Vec<Section> sections = {},
        bool partial = false
    )
        : _longName(std::move(longName)),
          _description(std::move(description)),
          _sections(std::move(sections)),
          _partial(partial) {

        if (_partial)
            return;

        _sections.pushFront({
            .title = "Common Options"s,
            .options = {
                _help,
                _usage,
                _version,
            },
        });

        _sections.pushBack({
            .title = "Developer Options"s,
            .options = {
                _debug,
                _features,
            },
        });
    }

    Command& subCommand(
        String longName,
        String description = ""s,
        Vec<Section> sections = {}
    ) {
        auto cmd = makeRc<Command>(
            longName,
            description,
            sections
        );
        cmd->_parent = this;
        _commands.pushBack(cmd);
        return *last(_commands);
    }

    Res<> usage(Io::TextWriter& w) {
        auto printLongName = [](this auto& self, Command& cmd, Io::TextWriter& w) -> Res<> {
            if (cmd._parent)
                try$(self(*cmd._parent, w));
            try$(format(w, "{} ", cmd._longName));
            return Ok();
        };

        try$(printLongName(*this, w));

        for (auto& sec : _sections)
            for (auto& opt : sec.options) {
                if (opt->kind != OptionKind::OPERAND)
                    continue;
                try$(opt->usage(w));
                try$(w.writeRune(' '));
            }

        try$(format(w, "[options...] "));

        for (auto& sec : _sections)
            for (auto& opt : sec.options) {
                if (opt->kind != OptionKind::EXTRA)
                    continue;
                try$(opt->usage(w));
            }

        if (Karm::any(_commands))
            try$(format(w, "<command> [args...]"));

        return Ok();
    }

    Res<> _showUsage(Io::TextWriter& w) {
        try$(format(w, "Usage: "));
        try$(usage(w));
        try$(w.writeRune('\n'));

        return Ok();
    }

    Res<> _showHelp(Io::TextWriter& w) {
        try$(format(w, "{}:\n", "Usage"s | TTY_TITLE));
        try$(usage(w));
        try$(w.writeStr("\n\n"s));

        try$(format(w, "{}:\n{}\n\n", "Description"s | TTY_TITLE, _description));

        for (auto& sec : _sections) {
            if (any(sec.options) or sec.prolog or sec.epilog) {
                if (sec.title)
                    try$(Io::format(w, "{}:\n"s, Io::toTitleCase(sec.title) | TTY_TITLE));

                if (sec.prolog)
                    try$(format(w, "{}\n", sec.prolog));

                if (sec.options) {
                    for (auto& opt : sec.options) {
                        if (opt->kind != OptionKind::OPTION)
                            continue;

                        try$(w.writeStr("  "s));
                        if (opt->shortName)
                            try$(format(w, "{}, ", "-{:c}"_f(opt->shortName.expect()) | TTY_OPTION));

                        try$(format(w, "{}: {}\n", "--{}"_f(opt->longName) | TTY_OPTION, opt->description));
                    }
                }

                if (sec.epilog)
                    try$(format(w, "\n{}\n", sec.epilog));
                try$(w.writeRune('\n'));
            }
        }

        if (Karm::any(_commands)) {
            try$(format(w, "{}:\n"s, "Subcommands"s | TTY_TITLE));
            for (auto& cmd : _commands) {
                try$(format(w, "  {}: {}\n", cmd->_longName | TTY_OPTION, cmd->_description));
            }
            try$(w.writeRune('\n'));
        }

        return Ok();
    }

    Res<bool> _parseOption(Karm::Cursor<Token>& c) {
        bool found = false;

        for (auto& sec : _sections) {
            for (auto& opt : sec.options) {
                if (c.ended())
                    break;

                if (opt->kind != OptionKind::OPTION)
                    continue;

                bool shortNameMatch = opt->shortName and c->flag == opt->shortName.expect();
                bool longNameMatch = c->value == opt->longName;

                if (not(shortNameMatch or longNameMatch))
                    continue;

                c.next();
                try$(opt->parse(c));
                found = true;
            }
        }

        return Ok(found);
    }

    Res<> _parseParams(Karm::Cursor<Token>& c) {
        for (auto& sec : _sections) {
            for (auto& opt : sec.options) {
                while (try$(_parseOption(c)))
                    ;

                if (c.ended())
                    break;

                if (opt->kind != OptionKind::OPERAND)
                    continue;

                try$(opt->parse(c));
            }
        }

        return Ok();
    }

    Res<> exec(Sys::Env& env) {
        Vec<Token> tokens;
        for (usize i = 0; i < env.argsLen(); ++i)
            tokenize(env[i], tokens);
        Karm::Cursor<Token> c = tokens;
        return exec(c);
    }

    Res<> exec(Slice<Str> args) {
        Vec<Token> tokens;
        tokenize(args, tokens);
        Karm::Cursor<Token> c = tokens;
        return exec(c);
    }

    Res<> exec(Karm::Cursor<Token>& c) {
        try$(_parseParams(c));

        if (_partial) {
            _invoked = true;
            return Ok();
        }

        if (_help.value()) {
            try$(_showHelp(Sys::out()));
            return Ok();
        }

        if (_usage.value()) {
            try$(_showUsage(Sys::out()));
            return Ok();
        }

        if (_version.value()) {
            try$(format(Sys::out(), "{} {}\n", _longName, stringify$(__ck_version_value) ""s));
            return Ok();
        }

        if (try$(handleDescriptors(Debug::DEBUG, _debug.value())))
            return Ok();

        if (try$(handleDescriptors(Debug::FEATURE, _features.value())))
            return Ok();

        _invoked = true;

        if (Karm::any(_commands) and c.ended()) {
            try$(_showUsage(Sys::out()));
            return Error::invalidInput("expected subcommand");
        }

        if (not c.ended()) {
            if (c->kind != Token::OPERAND)
                return Error::invalidInput("expected subcommand");

            if (not Karm::any(_commands))
                return Error::invalidInput("unexpected subcommand");

            auto value = c->value;
            c.next();

            for (auto& cmd : _commands) {
                if (value != cmd->_longName)
                    continue;
                return cmd->exec(c);
            }

            return Error::invalidInput("unknown subcommand");
        }
        return Ok();
    }

    operator bool() const {
        return _invoked;
    }
};

} // namespace Karm::Cli
