export module Karm.Sys.Base;

import Karm.Core;
import Karm.Ref;

namespace Karm::Sys {

export using Ticks = Distinct<usize, struct _TicksTag>;

export enum struct Type {
    DIR,
    FILE,
    OTHER,

    _LEN
};

export struct Stat {
    Type type;
    usize size;
    SystemTime accessTime;
    SystemTime modifyTime;
    SystemTime changeTime;

    bool operator==(Type other) const {
        return type == other;
    }
};

export struct DirEntry {
    String name;
    Type type;

    bool hidden() const {
        return name[0] == '.';
    }

    Ref::Uti uti() const {
        if (type == Type::DIR)
            return Ref::Uti::PUBLIC_DIRECTORY;
        else if (type == Type::FILE)
            return Ref::Uti::fromSuffix(Ref::Path::parse(name).suffix());
        else
            return Ref::Uti::PUBLIC_ITEM;
    }

    bool operator==(DirEntry const&) const = default;

    void repr(Io::Emit& e) const {
        e("(dir-entry name:{} type:{})", name, type);
    }
};

export using ProcessId = Distinct<i64, struct _ProcessIdTag>;

export using ThreadId = Distinct<i64, struct _ThreadIdTag>;

} // namespace Karm::Sys