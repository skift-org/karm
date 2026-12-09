export module Karm.Sys:_embed;

import Karm.Core;
import Karm.Ref;
import Karm.Sys.Base;

import :addr;
import :types;

namespace Karm::Sys {

export struct Fd;
export struct _Connected;
export struct Process;
export struct Sched;
export struct SysInfo;
export struct MemInfo;
export struct Cpu;
export struct UserInfo;
export struct Command;

} // namespace Karm::Sys

namespace Karm::Sys::_Embed {

// MARK: Fd --------------------------------------------------------------------

export Res<Rc<Fd>> deserializeFd(Serde::Deserializer&);

// MARK: File I/O --------------------------------------------------------------

export Res<Rc<Fd>> openFile(Ref::Url const& url, Flags<OpenOption> options);

export Res<Pair<Rc<Fd>, Rc<Fd>>> createPipe();

export Res<Rc<Fd>> createIn();

export Res<Rc<Fd>> createOut();

export Res<Rc<Fd>> createErr();

export Res<Stat> stat(Ref::Url const& url);

export Res<> rename(Ref::Url const& from, Ref::Url const& to);

export Res<> touch(Ref::Url const& url, Opt<SystemTime> const& time);

export Res<> remove(Ref::Url const& url, Flags<RemoveOption> options);

// MARK: Dir -------------------------------------------------------------------

export Vec<Ref::Url> dataDirs();

export Vec<Ref::Url> configDirs();

export Ref::Url stateDir();

export Ref::Url cacheDir();

export Ref::Url runtimeDir();

export Res<Vec<DirEntry>> readDir(Ref::Url const& url);

export Res<> createDir(Ref::Url const& url);

export Res<Vec<DirEntry>> readDirOrCreate(Ref::Url const& url);

// MARK: Sockets ---------------------------------------------------------------

export Res<Rc<Fd>> listenUdp(SocketAddr addr);

export Res<Rc<Fd>> connectTcp(SocketAddr addr);

export Res<Rc<Fd>> listenTcp(SocketAddr addr);

export Res<_Connected> connectIpc(Ref::Url url);

export Res<Rc<Fd>> listenIpc(Ref::Url url);

// MARK: Ids -------------------------------------------------------------------

export Res<Box<u8[]>> machineId();

export Res<Box<u8[]>> bootId();

export Res<Box<u8[]>> containerId();

// MARK: Time ------------------------------------------------------------------

export SystemTime now();

export Instant instant();

export Duration upTime();

export UtcTime bootTime();

// MARK: Memory Management -----------------------------------------------------

export Res<MmapResult> memMap(MmapProps const& options);

export Res<MmapResult> memMap(MmapProps const& options, Rc<Fd> fd);

export Res<> memUnmap(void const* buf, usize len);

export Res<> memFlush(void* flush, usize len);

export usize pageSize();

// MARK: System Information ----------------------------------------------------

export Res<> populate(SysInfo&);

export Res<> populate(MemInfo&);

export Res<> populate(Vec<Cpu>&);

export Res<> populate(UserInfo&);

export Res<> populate(Vec<UserInfo>&);

// MARK: Process Management ----------------------------------------------------

export ProcessId currentProcessId();

export Res<Rc<Process>> openProcess(ProcessId id);

export Res<Vec<Rc<Process>>> listProcess();

export Res<Rc<Process>> spawn(Command const&);

export Res<Tuple<Rc<Process>, Rc<Fd>>> spawnPty(Command const&);

export Res<> sleep(Duration);

export Res<> sleepUntil(Instant);

export Res<> exit(i32);

// MARK: Thread Management -----------------------------------------------------

export ThreadId currentThreadId();

// MARK: Addr ------------------------------------------------------------------

export Async::Task<Vec<Ip>> ipLookupAsync(Str host);

// MARK: Asynchronous I/O ------------------------------------------------------

export Sched& globalSched();

// MARK: Bundle ----------------------------------------------------------------

export Res<Vec<String>> installedBundles();

export Res<String> currentBundle();

} // namespace Karm::Sys::_Embed
