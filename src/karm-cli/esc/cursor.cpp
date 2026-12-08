export module Karm.Cli.Esc:cursor;

import Karm.Core;

namespace Karm::Cli {

export struct Cursor {
    enum Type {
        SAVE,
        RESTORE,

        UP,
        DOWN,
        FORWARD,
        BACKWARD,
        NEXTLINE,
        PREVLINE,
        HORIZONTAL,
        POSITION,
        HIDE,
        SHOW,

        CLEAR_DISPLAY,
        CLEAR_DISPLAY_AFTER,
        CLEAR_DISPLAY_BEFORE,
        CLEAR_LINE,
        CLEAR_LINE_AFTER,
        CLEAR_LINE_BEFORE,
    };

    Type _type;
    int _row = 0;
    int _col = 0;

    static Cursor save() {
        return {SAVE};
    }

    static Cursor restore() {
        return {RESTORE};
    }

    static Cursor up(int count) {
        return {UP, count};
    }

    static Cursor down(int count) {
        return {DOWN, count};
    }

    static Cursor forward(int count) {
        return {FORWARD, 0, count};
    }

    static Cursor backward(int count) {
        return {BACKWARD, 0, count};
    }

    static Cursor nextline(int count) {
        return {NEXTLINE, count};
    }

    static Cursor prevline(int count) {
        return {PREVLINE, count};
    }

    static Cursor horizontal(int count) {
        return {HORIZONTAL, 0, count};
    }

    static Cursor position(int row, int col) {
        return {POSITION, row, col};
    }

    static Cursor hide() {
        return {HIDE};
    }

    static Cursor show() {
        return {SHOW};
    }

    static Cursor clearDisplay() {
        return {CLEAR_DISPLAY};
    }

    static Cursor clearDisplayAfter() {
        return {CLEAR_DISPLAY_AFTER};
    }

    static Cursor clearDisplayBefore() {
        return {CLEAR_DISPLAY_BEFORE};
    }

    static Cursor clearLine() {
        return {CLEAR_LINE};
    }

    static Cursor clearLineAfter() {
        return {CLEAR_LINE_AFTER};
    }

    static Cursor clearLineBefore() {
        return {CLEAR_LINE_BEFORE};
    }

    void repr([[maybe_unused]] Io::Emit& e) const {
#ifdef __ck_sys_terminal_ansi__
        switch (_type) {
        case SAVE:
            e("\x1b[s");
            break;

        case RESTORE:
            e("\x1b[u");
            break;

        case UP:
            e("\x1b[{}A", _row);
            break;

        case DOWN:
            e("\x1b[{}B", _row);
            break;

        case FORWARD:
            e("\x1b[{}C", _col);
            break;

        case BACKWARD:
            e("\x1b[{}D", _col);
            break;

        case NEXTLINE:
            e("\x1b[{}E", _row);
            break;

        case PREVLINE:
            e("\x1b[{}F", _row);
            break;

        case HORIZONTAL:
            e("\x1b[{}G", _col);
            break;

        case POSITION:
            e("\x1b[{};{}H", _row, _col);
            break;

        case HIDE:
            e("\x1b[?25l");
            break;

        case SHOW:
            e("\x1b[?25h");
            break;

        case CLEAR_DISPLAY:
            e("\x1b[2J");
            break;

        case CLEAR_DISPLAY_AFTER:
            e("\x1b[J");
            break;

        case CLEAR_DISPLAY_BEFORE:
            e("\x1b[1J");
            break;

        case CLEAR_LINE:
            e("\x1b[2K");
            break;

        case CLEAR_LINE_AFTER:
            e("\x1b[K");
            break;

        case CLEAR_LINE_BEFORE:
            e("\x1b[1K");
            break;

        default:
            panic("Invalid cursor move type");
        }
#endif
    }
};

} // namespace Karm::Cli
