#include <karm/entry>

import Karm.Cli;
import Karm.App;
import Karm.Core;
import Karm.Sys;

using namespace Karm;

static Str const ART = R"(
        ___
       /\  \
      /::\  \
     /:/\ \  \
    _\:\~\ \  \
   /\ \:\ \ \__\
   \:\ \:\ \/__/
    \:\ \:\__\
     \:\/:/  /
      \::/  /
       \/__/
)";

static Str const BLOCK = "███";

namespace Sysfetch {

auto title(Str text) {
    return Io::format("{}{}", Cli::Cursor::forward(19), text | Cli::Style{.bold = true});
}

Res<> dumpUserInfo() {
    auto userinfo = try$(Sys::userinfo());
    Sys::println("{}: {}", title("User"), userinfo.name);
    Sys::println("{}: {}", title("Home"), userinfo.home);
    Sys::println("{}: {}", title("Shell"), userinfo.shell);
    return Ok();
}

Res<> dumpSysInfo() {
    auto sysinfo = try$(Sys::sysinfo());
    Sys::println("{}: {} {}", title("System"), sysinfo.sysName, sysinfo.sysVersion);
    Sys::println("{}: {} {}", title("Kernel"), sysinfo.kernelName, sysinfo.kernelVersion);
    Sys::println("{}: {}", title("Hostname"), sysinfo.hostname);
    Sys::println("{}: {}", title("Form factor"), App::formFactor == App::FormFactor::DESKTOP ? "🖥️" : "📱");
    return Ok();
}

Res<> dumpMemInfo() {
    auto meminfo = try$(Sys::meminfo());
    Sys::println("{}: {} / {}", title("Memory"), DataSize{meminfo.physicalUsed()}, DataSize{meminfo.physicalTotal});
    Sys::println("{}: {} / {}", title("Swap"), DataSize{meminfo.swapUsed()}, DataSize{meminfo.swapTotal});
    return Ok();
}

Res<> dumpCpusInfo() {
    auto cpusinfo = try$(Sys::Cpu::list());
    for (auto& cpu : cpusinfo)
        Sys::println("{}: {} {} {} MHz", title("CPU"), cpu.name, cpu.brand, cpu.freq);
    return Ok();
}

Res<> testAnsi() {
    Sys::print("{}", Cli::Cursor::forward(19));
    for (auto const c : Cli::DARK_COLORS) {
        Sys::print("{}", BLOCK | Cli::Style{.foreground = c});
    }

    Sys::println("");

    Sys::print("{}", Cli::Cursor::forward(19));
    for (auto const c : Cli::LIGHT_COLORS) {
        Sys::print("{}", BLOCK | Cli::Style{.foreground = c});
    }

    Sys::println("");

    return Ok();
}

Res<> dumpKindness() {
    Sys::println("");
    Sys::print("{}", Cli::Cursor::forward(19));
    Sys::println("🏳️‍🌈{}", wholesome(Sys::now().val()));

    return Ok();
}

} // namespace Sysfetch

Async::Task<> entryPointAsync(Sys::Env&, Async::CancellationToken) {
    Res<> res = Ok();

    Sys::println("{}", ART | Cli::Style{.foreground = Cli::BLUE});
    Sys::print("{}", Cli::Cursor::up(12));

    if (not(res = Sysfetch::dumpUserInfo())) {
        Sys::errln("{}: {}", Sysfetch::title("User"), res.none().msg() | Cli::Style{.foreground = Cli::RED_LIGHT});
    }

    if (not(res = Sysfetch::dumpSysInfo())) {
        Sys::errln("{} {}", Sysfetch::title("System"), res.none().msg() | Cli::Style{.foreground = Cli::RED_LIGHT});
    }

    if (not(res = Sysfetch::dumpMemInfo())) {
        Sys::errln("{}: {}", Sysfetch::title("Memory"), res.none().msg() | Cli::Style{.foreground = Cli::RED_LIGHT});
    }

    if (not(res = Sysfetch::dumpCpusInfo())) {
        Sys::errln("{}: {}", Sysfetch::title("CPUs"), res.none().msg() | Cli::Style{.foreground = Cli::RED_LIGHT});
    }

    if (not(res = Sysfetch::dumpKindness())) {
        Sys::errln("{}: {}", Sysfetch::title("Kindness"), res.none().msg() | Cli::Style{.foreground = Cli::RED_LIGHT});
    }

    Sys::println("");
    res = Sysfetch::testAnsi();
    Sys::println("");

    co_return res;
}
