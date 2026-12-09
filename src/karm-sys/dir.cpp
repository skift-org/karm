module;

#include <karm/macros>

export module Karm.Sys:dir;

import Karm.Sys.Base;
import Karm.Core;
import Karm.Ref;

import :stat;

using namespace Karm::Ref::Literals;

namespace Karm::Sys {

export Vec<Ref::Url> dataDirs() {
    return _Embed::dataDirs();
}

export Ref::Url dataDir() {
    return dataDirs()[0];
}

export Vec<Ref::Url> configDirs() {
    return _Embed::configDirs();
}

export Ref::Url configDir() {
    return configDirs()[0];
}

export Ref::Url stateDir() {
    return _Embed::stateDir();
}

export Ref::Url cacheDir() {
    return _Embed::cacheDir();
}

export Ref::Url runtimeDir() {
    return _Embed::runtimeDir();
}

export Ref::Url homeDir() {
    return "location://home"_url;
}

export Ref::Url desktopDir() {
    return "location://deskop"_url;
}

export Ref::Url documentsDir() {
    return "location://documents"_url;
}

export Ref::Url downloadsDir() {
    return "location://downloads"_url;
}

export Ref::Url musicsDir() {
    return "location://musics"_url;
}

export Ref::Url picturesDir() {
    return "location://pictures"_url;
}

export Ref::Url projectsDir() {
    return "location://projects"_url;
}

export Ref::Url publicDir() {
    return "location://public"_url;
}

export Ref::Url templatesDir() {
    return "location://templates"_url;
}

export Ref::Url videosDir() {
    return "location://videos"_url;
}

export struct Dir {
    Vec<DirEntry> _entries;
    Ref::Url _url;

    static Res<Dir> open(Ref::Url url) {
        auto entries = try$(_Embed::readDir(url));
        sort(entries, [](auto const& lhs, auto const& rhs) {
            return lhs.name <=> rhs.name;
        });
        return Ok(Dir{entries, url});
    }

    static Res<> create(Ref::Url url) {
        return _Embed::createDir(url);
    }

    static Res<Dir> openOrCreate(Ref::Url url) {
        auto entries = try$(_Embed::readDirOrCreate(url));
        sort(entries, [](auto const& lhs, auto const& rhs) {
            return lhs.name <=> rhs.name;
        });
        return Ok(Dir{entries, url});
    }

    auto const& entries() const { return _entries; }

    auto const& url() const { return _url; }
};

} // namespace Karm::Sys
