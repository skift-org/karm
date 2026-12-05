#include <karm/entry>

import Karm.Cpp;

using namespace Karm;
using namespace Karm::Ref::Literals;

Async::Task<> entryPointAsync(Sys::Env&, Async::CancellationToken) {
    auto text = co_try$(Sys::readAllText("file:/home/smnx/Projects/skift/karm/src/utilities/cpp-pproc/main.cpp"_url));
    Io::SScan s{text};
    while (not s.ended()) {
        auto token = Cpp::ppLex(s);
        Sys::println("{}", token);
    }
    co_return Ok();
}
