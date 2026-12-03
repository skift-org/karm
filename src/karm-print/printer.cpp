export module Karm.Print:printer;

import Karm.Pdf;
import Karm.Gfx;
import Karm.A11y;

import :paper;

namespace Karm::Print {

export struct Printer {
    virtual ~Printer() = default;

    virtual Gfx::Canvas& beginPage(Math::Vec2f size) = 0;

    virtual void attachA11y(A11y::Tree const&) {}
};

} // namespace Karm::Print
