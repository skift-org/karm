#include <karm/entry>

import Karm.Crypto;

using namespace Karm;

Async::Task<> entryPointAsync(Sys::Env&, Async::CancellationToken) {
    Sys::println("machineId: {:#}", Crypto::hexEncode(Sys::machineId()));
    Sys::println("bootId: {:#}", Crypto::hexEncode(Sys::bootId()));
    Sys::println("containerId: {:#}", Crypto::hexEncode(Sys::containerId()));
    Sys::println("bootTime: {}", Sys::bootTime());
    Sys::println("upTime: {}", Sys::upTime());
    Sys::println("processId: {}", Sys::Process::currentId().value());
    Sys::println("threadId: {}", Sys::Thread::currentId().value());

    co_return Ok();
}
