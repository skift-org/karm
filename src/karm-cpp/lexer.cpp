export module Karm.Cpp:lexer;

import Karm.Core;
import Karm.Icu;

using namespace Karm::Re::Literals;

namespace Karm::Cpp {

struct Token {
    enum struct Kind {
        // pptokens
        // https://eel.is/c++draft/lex.pptoken
        HEADER_NAME,
        PP_NUMBER,
        ANYTHING_ELSE,
        COMMENT,
        WHITESPACE,

        // tokens
        // https://eel.is/c++draft/lex.token
        IDENTIFIER,
        KEYWORD,
        LITERAL,
        OPERATOR_OR_PUNCTUATOR,

        _LEN,
    };

    using enum Kind;

    Kind kind;
    Str text;
    Io::LocSpan loc;

    void repr(Io::Emit& e) const {
        e("(token {} {:#} {})", kind, text, loc);
    }
};

// FIXME: Figure out what the spec mean by whitespace
static constexpr auto RE_WHITESPACE = Re::oneOrMore(Re::space());

// https://eel.is/c++draft/lex.comment
static constexpr auto RE_COMMENT =
    "/*"_re & Re::untilAndConsume("*/"_re | Re::eof()) |
    "//"_re & Re::untilAndConsume("\n"_re | Re::eof());

// https://eel.is/c++draft/lex.header
static constexpr auto RE_H_CHAR_SEQUENCE =
    Re::zeroOrMore(Re::negate('\n'_re | '>'_re));

static constexpr auto RE_Q_CHAR_SEQUENCE =
    Re::zeroOrMore(Re::negate('\n'_re | '"'_re));

static constexpr auto RE_HEADER_NAME =
    ('<'_re & RE_H_CHAR_SEQUENCE & '>'_re) |
    ('"'_re & RE_Q_CHAR_SEQUENCE & '"'_re);

// https://eel.is/c++draft/lex.pptoken#nt:import-keyword
static constexpr auto RE_IMPORT_KEYWORD = "import"_re;

// https://eel.is/c++draft/lex.pptoken#nt:module-keyword
static constexpr auto RE_MODULE_KEYWORD = "module"_re;

// https://eel.is/c++draft/lex.pptoken#nt:export-keyword
static constexpr auto RE_EXPORT_KEYWORD = "export"_re;

// https://eel.is/c++draft/lex.name#nt:identifier
static constexpr auto RE_IDENTIFIER =
    Re::icuProperty(&Icu::Properties::idStart) &
    Re::zeroOrMore(Re::icuProperty(&Icu::Properties::idContinue));

// https://eel.is/c++draft/lex.ppnumber#nt:pp-number
static constexpr auto RE_SIGN = '+'_re | '-'_re;

// https://eel.is/c++draft/lex.operators
static constexpr auto RE_OPERTAOR =
#define OPERATOR(OP) OP ""_re |
#include "defs/operators.inc"

#undef OPERATOR
    Re::nothing();

static constexpr auto RE_PP_NUMBER =
    Re::either(Re::digit(), '.'_re & Re::digit()) &
    Re::zeroOrMore(
        Re::icuProperty(&Icu::Properties::idContinue) |
        ('\''_re & Re::digit()) |
        ('\''_re & (Re::alnum() | '_'_re)) |
        ('e'_re & RE_SIGN) |
        ('E'_re & RE_SIGN) |
        ('p'_re & RE_SIGN) |
        ('P'_re & RE_SIGN) |
        '.'_re
    );

export Token ppLex(Io::SScan& s) {
    auto start = s.loc();
    if (auto t = s.token(RE_WHITESPACE)) {
        return {Token::WHITESPACE, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_COMMENT)) {
        return {Token::COMMENT, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_HEADER_NAME)) {
        return {Token::HEADER_NAME, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_IMPORT_KEYWORD)) {
        return {Token::KEYWORD, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_MODULE_KEYWORD)) {
        return {Token::KEYWORD, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_EXPORT_KEYWORD)) {
        return {Token::KEYWORD, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_IDENTIFIER)) {
        return {Token::IDENTIFIER, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_PP_NUMBER)) {
        return {Token::PP_NUMBER, t, Io::LocSpan{start, s.loc()}};
    } else if (auto t = s.token(RE_OPERTAOR)) {
        return {Token::OPERATOR_OR_PUNCTUATOR, t, Io::LocSpan{start, s.loc()}};
    } else {
        return {Token::ANYTHING_ELSE, s.token(Re::any()), Io::LocSpan{start, s.loc()}};
    }
}

} // namespace Karm::Cpp
