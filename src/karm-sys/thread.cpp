module;

#include <karm/macros>

export module Karm.Sys:thread;

import Karm.Core;
import Karm.Sys.Base;

import :_embed;

namespace Karm::Sys {

export struct ThreadStat {
    enum struct Option : u16 {
        ALL = 0xffff,
    };

    ~ThreadStat() = default;

    virtual Res<> refresh(Flags<Option> what) {
        (void)what;
        return Error::notImplemented();
    }
};

export struct Thread {
    static void exit(void* res);

    static Res<Rc<Thread>> open(ThreadId);

    static Rc<Thread> current();

    static ThreadId currentId() {
        return _Embed::currentThreadId();
    }

    static Res<Rc<Thread>> spawn() {
        return Error::notImplemented();
    }

    ~Thread() = default;

    virtual Res<Rc<ThreadStat>> stat(Flags<ThreadStat::Option> what) = 0;

    virtual Res<void*> join() {
        return Error::notImplemented();
    }
};

} // namespace Karm::Sys
