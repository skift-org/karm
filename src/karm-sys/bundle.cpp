module;

#include <karm/macros>

export module Karm.Sys:bundle;

import Karm.Ref;

import :_embed;

using namespace Karm::Literals;

namespace Karm::Sys {

export struct Bundle {
    String id;

    static Res<Bundle> current() {
        auto id = try$(_Embed::currentBundle());
        return Ok(Bundle{id});
    }

    static Res<Vec<Bundle>> installed() {
        Vec<Bundle> bundles;
        auto ids = try$(_Embed::installedBundles());
        for (auto& id : ids) {
            bundles.pushBack({id});
        }
        return Ok(bundles);
    }

    Ref::Url privateDir() const {
        Ref::Url url;
        url.scheme = "bundle"_sym;
        url.host = Symbol::from(id);
        return url;
    }

    Ref::Url publicDir() const {
        return privateDir() / "public";
    }
};

} // namespace Karm::Sys
