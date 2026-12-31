#include "ir/vm.hpp"
#include "ir/msvc_rtti.hpp"
#include <algorithm>
#include <bit>
#include <climits>
#include <ranges>
#include <sstream>

namespace cf::ir {
namespace {
struct ImmediateExit {
  uint32_t status;
};
struct RequestedExit {
  uint32_t status;
  bool quick;
};

// The virtual C runtime has no CFIR bodies. Keep signatures for address
// formation and the same indirect argument checks used for guest code.
// Types here describe the LP64 VM ABI, including the fixed variadic prefix.
const Function *runtime_function(const string &name) {
  static const Function functions[] = {
      {"memcpy", Ptr, {Ptr, Ptr, U64}},
      {"memmove", Ptr, {Ptr, Ptr, U64}},
      {"__cf_exchange_bytes", Void, {Ptr, Ptr, U64}},
      {"memset", Ptr, {Ptr, I32, U64}},
      {"memcmp", I32, {Ptr, Ptr, U64}},
      {"strcmp", I32, {Ptr, Ptr}},
      {"strncmp", I32, {Ptr, Ptr, U64}},
      {"strlen", U64, {Ptr}},
      {"strcoll", I32, {Ptr, Ptr}},
      {"strxfrm", U64, {Ptr, Ptr, U64}},
      {"strerror", Ptr, {I32}},
      {"getenv", Ptr, {Ptr}},
      {"abort", Void},
      {"signal", Ptr, {I32, Ptr}},
      {"raise", I32, {I32}},
      {"_Exit", Void, {I32}},
      {"exit", Void, {I32}},
      {"quick_exit", Void, {I32}},
      {"atexit", I32, {Ptr}},
      {"at_quick_exit", I32, {Ptr}},
      {"malloc", Ptr, {U64}},
      {"calloc", Ptr, {U64, U64}},
      {"realloc", Ptr, {Ptr, U64}},
      {"free", Void, {Ptr}},
      {"srand", Void, {U32}},
      {"rand", I32},
      {"clock", I64},
      {"mktime", I64, {Ptr}},
      {"fopen", Ptr, {Ptr, Ptr}},
      {"freopen", Ptr, {Ptr, Ptr, Ptr}},
      {"tmpfile", Ptr},
      {"tmpnam", Ptr, {Ptr}},
      {"perror", Void, {Ptr}},
      {"remove", I32, {Ptr}},
      {"rename", I32, {Ptr, Ptr}},
      {"stat", I32, {Ptr, Ptr}},
      {"lstat", I32, {Ptr, Ptr}},
      {"statvfs", I32, {Ptr, Ptr}},
      {"mkdir", I32, {Ptr, U32}},
      {"link", I32, {Ptr, Ptr}},
      {"symlink", I32, {Ptr, Ptr}},
      {"readlink", I64, {Ptr, Ptr, U64}},
      {"realpath", Ptr, {Ptr, Ptr}},
      {"getcwd", Ptr, {Ptr, U64}},
      {"chdir", I32, {Ptr}},
      {"opendir", Ptr, {Ptr}},
      {"readdir", Ptr, {Ptr}},
      {"closedir", I32, {Ptr}},
      {"chmod", I32, {Ptr, U32}},
      {"fchmodat", I32, {I32, Ptr, U32, I32}},
      {"utimensat", I32, {I32, Ptr, Ptr, I32}},
      {"truncate", I32, {Ptr, I64}},
      {"setbuf", Void, {Ptr, Ptr}},
      {"setvbuf", I32, {Ptr, Ptr, I32, U64}},
      {"fclose", I32, {Ptr}},
      {"fflush", I32, {Ptr}},
      {"feof", I32, {Ptr}},
      {"ferror", I32, {Ptr}},
      {"clearerr", Void, {Ptr}},
      {"ftell", I64, {Ptr}},
      {"rewind", Void, {Ptr}},
      {"fseek", I32, {Ptr, I64, I32}},
      {"fgetpos", I32, {Ptr, Ptr}},
      {"fsetpos", I32, {Ptr, Ptr}},
      {"fread", U64, {Ptr, U64, U64, Ptr}},
      {"fwrite", U64, {Ptr, U64, U64, Ptr}},
      {"puts", I32, {Ptr}},
      {"putchar", I32, {I32}},
      {"getchar", I32},
      {"fgetc", I32, {Ptr}},
      {"getc", I32, {Ptr}},
      {"ungetc", I32, {I32, Ptr}},
      {"fputc", I32, {I32, Ptr}},
      {"putc", I32, {I32, Ptr}},
      {"fputs", I32, {Ptr, Ptr}},
      {"fgets", Ptr, {Ptr, I32, Ptr}},
      {.name = "printf", .result = I32, .params = {Ptr}, .variadic = true},
      {.name = "fprintf",
       .result = I32,
       .params = {Ptr, Ptr},
       .variadic = true},
      {.name = "sprintf",
       .result = I32,
       .params = {Ptr, Ptr},
       .variadic = true},
      {.name = "snprintf",
       .result = I32,
       .params = {Ptr, U64, Ptr},
       .variadic = true},
      {.name = "scanf", .result = I32, .params = {Ptr}, .variadic = true},
      {.name = "fscanf", .result = I32, .params = {Ptr, Ptr}, .variadic = true},
      {.name = "sscanf", .result = I32, .params = {Ptr, Ptr}, .variadic = true},
      {"vprintf", I32, {Ptr, Ptr}},
      {"vfprintf", I32, {Ptr, Ptr, Ptr}},
      {"vsprintf", I32, {Ptr, Ptr, Ptr}},
      {"vsnprintf", I32, {Ptr, U64, Ptr, Ptr}},
      {"vscanf", I32, {Ptr, Ptr}},
      {"vfscanf", I32, {Ptr, Ptr, Ptr}},
      {"vsscanf", I32, {Ptr, Ptr, Ptr}},
  };
  auto it = std::ranges::find(functions, name, &Function::name);
  return it == std::end(functions) ? nullptr : it;
}
} // namespace
string VM::pack(uint64_t v, int n) {
  string bytes;
  for (int i = 0; i < n; ++i)
    bytes += char(v >> (i * 8));
  return bytes;
}
uint64_t VM::unpack(Value p, int size) {
  uint64_t value = 0;
  auto bytes = read_bytes(p, size);
  for (int i = size - 1; i >= 0; --i)
    value = (value << 8) | uint8_t(bytes[i]);
  return value;
}
Json vm_image(const Module &m, string entry) {
  m.verify();
  if (m.target.arch != Target::VM)
    fail("VM image requires --target=vm");
  return {{"format", "cfcpp.vm/1"},
          {"model", "lp64-le-checked"},
          {"entry", std::move(entry)},
          {"module", m.json()}};
}
Module load_image(const Json &j, string &entry) {
  if (j.at("format").str() != "cfcpp.vm/1")
    return Module::parse(j);
  if (j.at("model").str() != "lp64-le-checked")
    fail("unsupported VM profile");
  if (entry.empty())
    entry = j.at("entry").str();
  auto m = Module::parse(j.at("module"));
  if (m.target.arch != Target::VM)
    fail("native IR in VM image");
  return m;
}
VM::Region::BitState VM::Region::bit_state(size_t at) const {
  switch (initialized[at]) {
  case Initialized:
    return {0xff, 0};
  case Uninitialized:
  case Erroneous:
    if (auto it = partial.find(at); it != partial.end())
      return it->second;
    return {0, uint8_t(initialized[at] == Erroneous ? 0 : 0xff)};
  default:
    return {0, 0xff};
  }
}
void VM::Region::write_bits(size_t at, uint8_t mask, ByteState state) {
  if (!mask || (initialized[at] == Initialized && state == Initialized))
    return;
  auto bits = bit_state(at);
  bits.known = byte_state::update(bits.known, mask, state, Initialized);
  bits.indeterminate =
      byte_state::update(bits.indeterminate, mask, state, Uninitialized);
  initialized[at] = byte_state::observe(bits.known, bits.indeterminate, 0xff);
  if (byte_state::mixed(bits.known, bits.indeterminate))
    partial[at] = bits;
  else
    partial.erase(at);
}
void VM::Region::forget(size_t at, size_t size) {
  if (!size)
    return;
  partial.erase(partial.lower_bound(at), partial.lower_bound(at + size));
  auto first = pointers.lower_bound(at > 7 ? at - 7 : 0);
  pointers.erase(first, pointers.lower_bound(at + size));
}
void VM::Region::begin_object(size_t at, size_t n, string_view type) {
  if (!n)
    return;
  active.erase(active.upper_bound(at), active.lower_bound(at + n));
  auto &objects = active[at];
  // Replacing an object ends any still recorded subobjects of that object.
  auto previous = std::ranges::find_if(objects, [&](const auto &item) {
    return item.size < n || (item.size == n && item.type == type);
  });
  objects.erase(previous, objects.end());
  objects.push_back({n, type});
}
bool VM::Region::end_object(size_t at, size_t n, string_view type) {
  auto entry = active.find(at);
  if (entry == active.end())
    return false;
  auto &objects = entry->second;
  auto match = std::ranges::find_if(objects, [&](const auto &item) {
    return item.size == n && item.type == type;
  });
  if (match == objects.end())
    return false;
  objects.erase(match, objects.end());
  if (objects.empty())
    active.erase(entry);
  active.erase(active.upper_bound(at), active.lower_bound(at + n));
  return true;
}
size_t VM::library_caller(const Thread &thread) const {
  // Stop at a callback written by the user, even if another library
  // wrapper appears further up the stack.
  const auto &trace = thread.trace;
  auto library = [&](size_t i) { return fns.at(trace[i].second)->library; };
  size_t frames = trace.size();
  if (!frames || !trace.back().first || !library(frames - 1))
    return 0;
  while (frames > 1 && library(frames - 2) && trace[frames - 2].first)
    --frames;
  return frames;
}

const Loc &VM::observation_location() const {
  if (auto caller = library_caller(*current))
    return current->trace[caller - 1].first;
  return loc;
}

[[noreturn]] void VM::error(string s, string code) const {
  // Anchor a failure inside the target library at its user call and
  // keep the failing instruction as a note.
  auto &trace = current->trace;
  bool precondition = code == "E.vm.ub.precondition";
  bool deadlock = code == "E.vm.deadlock";
  bool checked = deadlock || code.starts_with("E.vm.ub.") ||
                 code.starts_with("E.vm.erroneous.") ||
                 code == "E.vm.terminate" || code == "E.vm.breakpoint" ||
                 code == "E.vm.contract";
  auto at_call = checked ? library_caller(*current) : 0;
  size_t frames = at_call ? at_call : trace.size();
  Error ex(at_call ? trace[frames - 1].first : loc, std::move(s),
           strict ? "E.constexpr" : std::move(code));
  if (at_call) {
    ex.notes.emplace_back(
        loc, precondition ? "precondition checked here"
                          : "failing operation in the standard library");
    for (size_t i = trace.size(); i > frames && ex.notes.size() < 8; --i)
      ex.notes.emplace_back(trace[i - 1].first,
                            "called from within the library");
    --frames;
  }
  if (deadlock)
    for (auto &[id, thread] : threads) {
      if (&thread == current || thread.finished || !thread.blocked_at ||
          (!thread.wait_address && !thread.waiting_for))
        continue;
      if (ex.notes.size() >= 12)
        break;
      auto why = thread.waiting_for
                     ? " is joining thread " + to_string(thread.waiting_for)
                     : string(" is waiting for notification");
      auto caller = library_caller(thread);
      const auto &where =
          caller ? thread.trace[caller - 1].first : thread.blocked_at;
      ex.notes.emplace_back(where, "thread " + to_string(id) + why);
    }
  for (size_t i = frames; i && ex.notes.size() < 16; --i) {
    auto &[where, function] = trace[i - 1];
    if (where)
      ex.notes.emplace_back(where, "in call to '" + function + "'");
  }
  throw ex;
}
[[noreturn]] void VM::ub(string reason, string message) const {
  error(std::move(message), "E.vm.ub." + reason);
}
VM::Value VM::alloc(size_t n, Storage storage, bool init, bool writable,
                    size_t alignment) {
  if (file_bytes + used > memory_limit ||
      n > memory_limit - used - file_bytes || memory.size() >= 1000000)
    error("evaluation memory limit exceeded", "E.vm.limit");
  uint64_t a = std::max<size_t>(16, alignment);
  uint64_t p = align_up(next, a);
  next = p + align_up(n, 16) + 16;
  used += n;
  auto initial = mod.dialect.year >= 26 && storage == Automatic ? Erroneous
                                                                : Uninitialized;
  memory.emplace(p, Region{string(n, '\0'),
                           string(n, init ? Initialized : initial), writable,
                           storage, initial});
  return {p, {p, p, p + n}};
}
void VM::release(uint64_t p) {
  auto it = memory.find(p);
  if (it == memory.end())
    ub("lifetime", "storage lifetime already ended");
  service_access(p, it->second.bytes.size(), true, LifetimeEffect::End);
  used -= it->second.bytes.size();
  if (!continuations.empty())
    continuations.erase(continuations.lower_bound(p),
                        continuations.lower_bound(p + it->second.bytes.size()));
  memory.erase(it);
}
VM::Value VM::pointer(uint64_t p) const {
  if (indirect.contains(p))
    return {p, {p, p, p}};
  auto it = memory.upper_bound(p);
  if (it != memory.begin()) {
    --it;
    auto start = it->first, end = start + it->second.bytes.size();
    if (p <= end)
      return {p, {start, start, end}};
  }
  return p;
}
// [expr.add] The hypothetical element after a single base may be
// beyond the allocation. Validate its origin for arithmetic without
// authorizing any access at that address.
void VM::check_position(Value p) {
  if (p.origin.past_base(p.bits))
    p.bits = p.origin.lo;
  resolve(p, 0);
}
std::pair<VM::Region *, size_t> VM::resolve(Value p, size_t n, bool writing,
                                            size_t alignment, bool storage_only,
                                            int bit_end, int bit_begin) {
  if (!p.bits)
    ub("null", "null pointer access");
  if (!checked && !p.origin.owner)
    p = pointer(p.bits);
  if (!p.origin.owner)
    ub("provenance", "pointer has no associated object");
  if (p.origin.allocation)
    check_allocation(p.origin.allocation);
  auto it = memory.find(p.origin.owner);
  if (it == memory.end())
    ub("lifetime", "access outside object lifetime");
  auto &r = it->second;
  size_t off = p.bits - it->first;
  if (p.bits < p.origin.lo || p.bits > p.origin.hi ||
      n > p.origin.hi - p.bits || off > r.bytes.size() ||
      n > r.bytes.size() - off)
    ub("bounds", "out-of-bounds access");
  if (!storage_only && n)
    check_incarnation(r, p, n);
  if (!storage_only && n &&
      string_view(r.initialized).substr(off, n).find_first_of(inactive_bytes) !=
          string_view::npos)
    ub("lifetime", "access to storage outside an object's lifetime");
  if (!storage_only && n && p.origin.path)
    check_members(r, p, n, writing, bit_end);
  if (checked && p.bits % alignment)
    ub("alignment", "misaligned object access");
  // [dcl.type.cv] A bit-field write can share a storage unit with
  // immutable bits. Limit the check to the bits this operation touches.
  bool excluded = r.constant_destruction && !r.mutable_bits.empty() &&
                  (!storage_only || writing);
  if (excluded ||
      (!r.writable && (writing || (strict && r.storage == Static)))) {
    if (r.mutable_bits.empty()) {
      if (writing)
        ub("const", "modification of a read-only object");
    } else {
      size_t end = bit_end ? size_t(bit_end) : n * 8;
      for (size_t i = bit_begin / 8; i < (end + 7) / 8; ++i) {
        unsigned accessed = 255;
        if (i == size_t(bit_begin / 8))
          accessed &= 255U << (bit_begin % 8);
        if (i == end / 8)
          accessed &= (1U << (end % 8)) - 1;
        unsigned allowed = uint8_t(r.mutable_bits[off + i]);
        if (excluded && (accessed & allowed))
          error("access to a mutable subobject during constant destruction");
        if (!r.writable && writing && (accessed & ~allowed))
          ub("const", "modification of a read-only subobject");
        if (strict && r.storage == Static && (accessed & allowed))
          error("access to a mutable static subobject in constant evaluation");
      }
    }
  }
  // [expr.const] Forming an address or moving within an array does not
  // read its value. A later load or store still checks the static object.
  if (strict && n && r.storage == Static && r.writable)
    error("access to mutable static storage in constant evaluation");
  return {&r, off};
}
[[noreturn]] void VM::uninitialized(char state) {
  if (state == Erroneous)
    error("read of erroneous bytes from uninitialized automatic storage",
          "E.vm.erroneous.uninitialized");
  ub("uninitialized", "read of an uninitialized object");
}
VM::Value VM::bit_access(Value p, Type type, int shift, int width,
                         std::optional<Value> write, bool vol, bool transfer) {
  auto n = size(type);
  auto [r, o] = resolve(p, n, write.has_value(), p.alignment(n), false,
                        shift + width, shift);
  if (write && !vol)
    r->last_write = generation;
  if (write && !r->pointers.empty()) {
    // A sub-byte write also invalidates a saved pointer representation.
    auto first = o + shift / 8;
    auto end = o + (shift + width + 7) / 8;
    r->pointers.erase(r->pointers.lower_bound(first > 7 ? first - 7 : 0),
                      r->pointers.lower_bound(end));
  }
  uint64_t mask = UINT64_MAX >> (64 - width);
  uint64_t result = 0;
  ByteState state = Initialized;
  for (int i = 0; i < n; ++i) {
    uint8_t part = uint8_t((mask << shift) >> (8 * i));
    if (!part)
      continue;
    auto at = o + i;
    auto old = uint8_t(r->bytes[at]);
    if (write) {
      auto bits = uint8_t((write->bits << shift) >> (8 * i));
      r->bytes[at] = char(byte_state::deposit(old, bits, part));
      r->write_bits(at, part, write->state);
    } else {
      auto bits = r->bit_state(at);
      state = byte_state::observe(bits.known, bits.indeterminate, part, state);
      result |= uint64_t(old & part) << (8 * i);
    }
  }
  if (state != Initialized && (!transfer || (strict && state == Uninitialized)))
    uninitialized(state);
  result >>= shift;
  if (sign(type) && (result & (uint64_t{1} << (width - 1))))
    result |= ~mask;
  Value field{result};
  field.state = state;
  return field;
}
string VM::read_bytes(Value p, size_t n) {
  auto [r, o] = resolve(p, n);
  auto state = string_view(r->initialized).substr(o, n);
  if (state.contains(Uninitialized))
    uninitialized(Uninitialized);
  if (state.contains(Erroneous))
    uninitialized(Erroneous);
  service_access(p.bits, n, false);
  return r->bytes.substr(o, n);
}
void VM::check_terminator(Value p, string_view bytes) const {
  if (!p.origin.terminator)
    return;
  auto first = p.origin.hi - p.origin.terminator;
  auto skip = first > p.bits ? first - p.bits : 0;
  if (skip < bytes.size() &&
      bytes.find_first_not_of('\0', skip) != string_view::npos)
    ub("precondition", "nonzero write to a basic_string terminator");
}
void VM::put(Value p, string_view bytes, Provenance origin, bool vol) {
  auto [r, o] = resolve(p, bytes.size(), true);
  check_terminator(p, bytes);
  service_access(p.bits, bytes.size(), true);
  if (!vol && !bytes.empty())
    r->last_write = generation;
  r->bytes.replace(o, bytes.size(), bytes);
  r->initialized.replace(o, bytes.size(), bytes.size(), '\1');
  r->forget(o, bytes.size());
  if (origin.owner && bytes.size() == 8)
    r->pointers[o] = origin;
}
string VM::read(uint64_t p, size_t n) { return read_bytes(pointer(p), n); }
void VM::write(uint64_t p, string_view bytes) { put(pointer(p), bytes, {}); }
uint64_t VM::bind_function(const Function &function) {
  auto p = 0x4000000000000000ull + 16 * indirect.size();
  indirect[p] = &function;
  addresses[function.name] = p;
  return p;
}
const Function *VM::function_at(uint64_t p) const {
  auto entry = indirect.find(p);
  return entry == indirect.end() ? nullptr : entry->second;
}
uint64_t VM::address(const string &sym) {
  if (current->id != 1)
    if (auto it = current->locals.find(sym); it != current->locals.end())
      return it->second;
  auto it = addresses.find(sym);
  if (it != addresses.end())
    return it->second;
  if (!strict && mod.target.windows_x64() && mod.target.abi == Target::MSVC &&
      sym == msvc::type_info_table)
    return microsoft_type_table();
  if (auto f = runtime_function(sym))
    return bind_function(*f);
  error("unresolved symbol '" + sym + "'", "E.vm.unresolved");
}
std::pair<string, int64_t> VM::symbol_at(uint64_t addr, uint64_t owner) const {
  if (!owner)
    owner = pointer(addr).origin.owner;
  if (owner)
    for (auto &[name, base] : addresses)
      if (base == owner)
        return {name, int64_t(addr - owner)};
  return {};
}
uint64_t VM::publish(const Data &d) {
  if (!strict || !d.readonly || d.thread_storage || d.name.empty())
    error("invalid constant data definition");
  if (auto it = addresses.find(d.name); it != addresses.end())
    return it->second;
  // Keep union names and path components stable as new data is
  // produced during evaluation. The executing module stays immutable.
  auto &image = published.emplace_back(d);
  auto base = template_data(image);
  addresses[image.name] = base;
  relocate(image, base);
  return base;
}
void VM::publish(Function f) {
  if (!strict || f.name.empty())
    error("invalid constant function definition");
  if (fns.contains(f.name))
    return;
  auto &stored = published_functions.emplace_back(std::move(f));
  fns[stored.name] = &stored;
  bind_function(stored);
}
VM::VM(const Module &m, bool constexpr_mode, uint64_t memory_bytes,
       const GuestServices &services)
    : mod(m), services(services), strict(constexpr_mode),
      checked(strict || m.target.arch == Target::VM),
      memory_limit(memory_bytes) {
  current = &threads[1];
  if (m.target.arch == Target::X64 || m.target.arch == Target::VM)
    current->environment = 0x1f80;
  for (auto &f : m.functions) {
    fns[f.name] = &f;
    bind_function(f);
    if (!strict && !observes_environment)
      observes_environment = std::ranges::any_of(f.code, [](const Inst &x) {
        return x.op == FenvGet || x.op == FenvSet;
      });
  }
#ifdef __EMSCRIPTEN__
  if (observes_environment)
    fail({}, "floating-point environment requires a native provider",
         "E.worker.fenv");
#endif
  for (auto &d : m.data)
    addresses[d.name] = template_data(d);
  for (auto &d : m.data)
    relocate(d, address(d.name));
}
uint64_t VM::template_data(const Data &d) {
  auto p = alloc(d.bytes.size(), Static, !d.unknown_binding, !d.readonly,
                 size_t(d.align))
               .bits;
  auto &region = memory.at(p);
  region.bytes = d.bytes;
  region.mutable_bits = d.mutable_bits;
  region.unknown_binding = d.unknown_binding;
  region.unknown_bound = d.unknown_bound;
  for (size_t i = 0; i < d.inactive.size(); ++i)
    if (d.inactive[i])
      region.initialized[i] = d.inactive[i] == 1 ? Inactive : InactiveMember;
  for (auto &member : d.active)
    region.unions[{member.offset, member.type}] = {member.extent, member.index};
  return p;
}
void VM::relocate(const Data &d, uint64_t base) {
  for (auto &fix : d.fixups) {
    auto &r = memory.at(base);
    auto p = pointer(address(fix.symbol));
    if (fix.rva) {
      // Native IR replay uses a flat image at base zero. Function
      // handles and out-of-range addresses cannot be truncated to RVAs.
      auto value = p.bits + fix.addend;
      if (value > 0xffffffffu)
        error("image-relative relocation exceeds 32 bits");
      r.bytes.replace(fix.offset, 4, pack(value, 4));
      continue;
    }
    r.bytes.replace(fix.offset, 8, pack(p.bits + fix.addend, 8));
    if (fix.hi >= 0) {
      if (uint64_t(fix.hi) > p.origin.hi - p.bits)
        error("invalid subobject in constant pointer relocation");
      p.origin.lo = p.bits + fix.lo;
      p.origin.hi = p.bits + fix.hi;
    }
    for (auto &state : fix.path) {
      if (size_t(state.offset) + state.extent >
          pointer(p.bits).origin.hi - p.bits)
        error("invalid union in constant pointer relocation");
      p.origin.path = intern({p.origin.path, size_t(state.offset), state.type,
                              state.extent, state.index, state.subobject});
    }
    p.origin.packing = uint8_t(fix.packing);
    p.origin.base_stride = fix.base_stride;
    p.origin.subobject = fix.base_stride != 0;
    if (!fix.erased_type.empty())
      p.origin.erased_type = &*stored_types.emplace(fix.erased_type).first;
    r.pointers[fix.offset] = p.origin;
  }
}
uint64_t VM::run(const string &name, const vector<uint64_t> &args) try {
  vector<Value> params;
  for (auto v : args)
    params.emplace_back(v);
  if (!strict && args.empty() && name == "main" && fns.contains(name) &&
      fns.at(name)->params == vector<Type>{I32, Ptr}) {
    if (program_arguments.empty())
      program_arguments.emplace_back("cfcpp-vm");
    auto count = program_arguments.size();
    // [basic.start.main] permits mutation of the strings. Allocate each
    // separately so pointer arithmetic cannot run into its neighbor.
    auto argv = alloc(8 * (count + 1), Static, true);
    auto slot = argv;
    for (auto &text : program_arguments) {
      auto arg = alloc(text.size() + 1, Static, true);
      put(arg, text, {});
      put(slot, pack(arg.bits, 8), arg.origin);
      slot.bits += 8;
    }
    params.emplace_back(count);
    params.push_back(argv);
  }
  uint64_t status;
  bool quick = false;
  try {
    if (!strict)
      for (auto &f : mod.functions)
        if (f.startup == 1)
          invoke(f.name, {});
    auto result = invoke(name, params);
    if (result.state != Initialized)
      uninitialized(result.state);
    status = result.bits;
    result_owner = result.origin.owner;
    result_packing = result.origin.packing;
  } catch (const RequestedExit &stop) {
    // exit and quick_exit abandon the active frames without unwinding.
    // Their storage remains accessible to the registered callbacks.
    status = stop.status;
    quick = stop.quick;
  }
  if (!strict) {
    if (!quick && fns.contains("__cf_tls_fini"))
      invoke("__cf_tls_fini", {Value{0}});
    auto &handlers = quick ? quick_exit_handlers : exit_handlers;
    while (!handlers.empty()) {
      auto callback = handlers.back();
      handlers.pop_back();
      invoke(callback->name, {});
    }
    if (!quick)
      for (auto it = mod.functions.rbegin(); it != mod.functions.rend(); ++it)
        if (it->startup == -1)
          invoke(it->name, {});
  }
  if (strict)
    check_allocations();
  return status;
} catch (const ImmediateExit &stop) {
  // _Exit leaves automatic and static objects untouched.
  return stop.status;
} catch (const RequestedExit &) {
  ub("termination", "recursive program termination");
}
void VM::check_allocations() const {
  for (auto &[p, r] : memory)
    if (r.storage >= Heap)
      error("allocation was not released in constant evaluation");
}
// The synthesized initializer constructs the result in a caller-owned
// region. Pointers must survive this evaluation. Export symbol + offset
// relocations, never the addresses chosen by the interpreter.
string VM::materialize(const string &initializer, Data &dest, string type,
                       size_t stride) {
  if (!strict)
    error("constant evaluator required");
  materialized = {};
  auto out = alloc(dest.bytes.size(), Automatic);
  out.type = Ptr;
  // This argument has no Alloc instruction of its own. Give the result
  // the same identity as a local object before its constructor starts.
  // The symbol only becomes a static object after successful export.
  if (!type.empty()) {
    auto &r = memory.at(out.bits);
    auto &id = *stored_types.emplace(std::move(type)).first;
    if (stride) {
      r.array_element = id;
      r.stride = stride;
    } else {
      begin_complete(r, out, dest.bytes.size(), id, false,
                     LifetimeTrace::Action::Construct);
    }
  }
  invoke(initializer, {out});
  check_allocations();
  auto mask = export_object(out, dest);
  materialized = out;
  return mask;
}
void VM::destroy_materialized(const string &destructor, string mutable_bits) {
  if (!strict || !materialized.bits)
    error("constant destruction requires a materialized object");
  auto out = materialized;
  materialized = {};
  auto &r = memory.at(out.bits);
  if (!mutable_bits.empty() && mutable_bits.size() != r.bytes.size())
    error("invalid mutable subobject mask");
  r.constant_destruction = true;
  r.mutable_bits = std::move(mutable_bits);
  invoke(destructor, {out});
  check_allocations();
}
uint64_t VM::local_address(uint64_t id) const {
  for (auto &frame : current->calls | std::views::reverse)
    for (auto &[key, p] : frame.bindings)
      if (key == id)
        return memory.contains(p.origin.owner) ? p.bits : 0;
  return 0;
}
std::optional<string> VM::snapshot(uint64_t address, Data &dest) {
  if (!strict)
    error("constant evaluator required");
  auto temp = alloc(dest.bytes.size(), Automatic);
  copy(temp, pointer(address), dest.bytes.size(), true);
  // Export can reject constituent pointers to temporary or thread storage.
  // A failed read or allocation above still invalidates the evaluation.
  try {
    auto mask = export_object(temp, dest);
    release(temp.bits);
    return mask;
  } catch (const Error &) {
    release(temp.bits);
    return {};
  }
}
string VM::export_object(Value out, Data &dest) {
  auto &r = memory.at(out.bits);
  dest.bytes = r.bytes;
  // Inactive bytes (e.g. a union's previous larger member) cannot
  // distinguish two template parameter objects with the same value.
  string mask(dest.bytes.size(), '\0');
  for (size_t i = 0; i < dest.bytes.size(); ++i) {
    mask[i] = char(r.bit_state(i).known);
    dest.bytes[i] &= mask[i];
  }
  dest.inactive.clear();
  if (mod.dialect.year >= 26 && (r.initialized.contains(Inactive) ||
                                 r.initialized.contains(InactiveMember))) {
    dest.inactive.reserve(dest.bytes.size());
    for (auto byte : r.initialized)
      dest.inactive.push_back(byte == InactiveMember ? 2
                                                     : char(byte == Inactive));
  }
  dest.fixups.clear();
  dest.active.clear();
  for (auto &[key, member] : r.unions)
    dest.active.push_back(
        {int(key.first), string(key.second), member.extent, member.index});
  for (auto &[off, provenance] : r.pointers) {
    uint64_t bits = 0;
    for (int i = 7; i >= 0; --i)
      bits = (bits << 8) | uint8_t(r.bytes[off + i]);
    auto owner = provenance.owner;
    string name;
    if (owner == out.bits)
      name = dest.name;
    else
      for (auto &[symbol, addr] : addresses)
        if (addr == owner) {
          name = symbol;
          break;
        }
    if (name.empty() || bits < provenance.lo ||
        (bits > provenance.hi && !provenance.past_base(bits)))
      error("constant initializer refers to expired or transient storage");
    if ((owner == out.bits && dest.thread_storage) ||
        std::ranges::any_of(mod.data, [&](const Data &d) {
          return d.thread_storage && d.name == name;
        }))
      error("constant initializer refers to thread storage");
    if (auto it = memory.find(owner);
        it != memory.end() && it->second.unknown_binding)
      error("constant initializer refers to an unknown reference binding");
    auto bounds = pointer(owner).origin;
    Fixup fix{int(off), name, int64_t(bits - owner)};
    fix.packing = provenance.packing;
    fix.base_stride = provenance.base_stride;
    if (provenance.lo != bounds.lo || provenance.hi != bounds.hi ||
        provenance.base_stride) {
      fix.lo = provenance.lo - owner;
      fix.hi = provenance.hi - owner;
    }
    for (auto id = provenance.path; id; id = paths[id].parent) {
      auto &node = paths[id];
      fix.path.push_back({int(node.at), string(node.type), node.extent,
                          node.index, node.subobject});
    }
    std::ranges::reverse(fix.path);
    if (provenance.erased_type)
      fix.erased_type = *provenance.erased_type;
    dest.fixups.push_back(std::move(fix));
    dest.bytes.replace(off, 8, 8, '\0');
  }
  return mask;
}
VM::Value VM::builtin(const string &name, const vector<Value> &args,
                      const vector<string> &types) {
  if (!strict && mod.target.windows_x64() && mod.target.abi == Target::MSVC) {
    if (name == "__RTDynamicCast")
      return microsoft_cast(args);
    if (name == msvc::type_info_delete && args.size() == 2) {
      // Type descriptors in this image live for the entire program.
      if (args[1].bits & 1)
        ub("invalid-free", "deleting a static type descriptor");
      return args.front();
    }
  }
  if (strict && constant_call && name.starts_with("__cf_meta_")) {
    if (name == "__cf_meta_bind" && args.size() == 2) {
      auto &bindings = current->calls.back().bindings;
      for (auto &[id, p] : bindings)
        if (id == args.front().bits) {
          p = args.back();
          return 0;
        }
      bindings.emplace_back(args.front().bits, args.back());
      return 0;
    }
    vector<uint64_t> bits;
    for (auto &arg : args)
      bits.push_back(arg.bits);
    string erased_type;
    auto result = constant_call(name, bits, loc, erased_type);
    if (!name.starts_with("__cf_meta_ptr_"))
      return result;
    auto p = pointer(result);
    if (!erased_type.empty())
      p.origin.erased_type =
          &*stored_types.emplace(std::move(erased_type)).first;
    return p;
  }
  if (name == "__cf_string_data" && args.size() == 3) {
    auto p = args[0];
    auto count = args[1].bits, width = args[2].bits;
    resolve(p, 0);
    if ((width != 1 && width != 2 && width != 4) ||
        count >= (p.origin.hi - p.bits) / width)
      ub("bounds", "string data and terminator exceed allocated storage");
    p.origin.lo = p.bits;
    p.origin.hi = p.bits + (count + 1) * width;
    p.origin.base_stride = 0;
    p.origin.terminator = uint8_t(width);
    return p;
  }
  if (name == "__cf_indeterminate" && (args.size() == 1 || args.size() == 3)) {
    if (args.size() == 3) {
      auto it = indirect.find(args[1].bits);
      if (it == indirect.end() ||
          !std::ranges::binary_search(it->second->indeterminate_params,
                                      int(args[2].bits)))
        return 0;
    }
    auto [region, offset] = resolve(args.front(), 0);
    if (offset || region->storage != Automatic)
      error("invalid indeterminate storage");
    if (region->initial == Erroneous) {
      region->initial = Uninitialized;
      std::ranges::replace(region->initialized, char(Erroneous),
                           char(Uninitialized));
      for (auto &[at, bits] : region->partial)
        bits.indeterminate = uint8_t(~bits.known);
    }
    return 0;
  }
  if (strict && name == "__cf_constexpr_byte" && args.size() == 1) {
    // A representation copy or a compiler spill has no source-level
    // lvalue-to-rvalue conversion, even when the value is indeterminate.
    auto [r, at] = resolve(args.front(), 1);
    Value value{uint8_t(r->bytes[at])};
    value.state = ByteState(r->initialized[at]);
    return value;
  }
  if (strict &&
      (name == "__cf_bind_reference" || name == "__cf_base_pointer") &&
      args.size() == 1) {
    auto p = args.front();
    if (!p.bits && name == "__cf_base_pointer")
      return 0;
    // Empty bases have no accessible bytes. Their single-object stride
    // still distinguishes the subobject from the position after it.
    resolve(p, 0);
    if (p.bits == p.origin.hi && !p.origin.empty_base())
      ub("bounds", "past-the-end pointer does not designate an object");
    return 0;
  }
  if (strict && name == "__cf_unknown_binding" && args.size() == 1) {
    auto [region, at] = resolve(args.front(), 0);
    if (at || region->storage != Automatic || region->writable)
      error("invalid constant evaluation binding");
    region->unknown_binding = true;
    return 0;
  }
  if (strict && name == "__cf_unknown_bound" && args.size() == 1) {
    auto [region, at] = resolve(args.front(), 0);
    if (at || region->storage != Automatic || region->writable)
      error("invalid constant evaluation binding");
    region->unknown_binding = true;
    region->unknown_bound = true;
    return 0;
  }
  if (strict && name == "__cf_enclosing_local" && args.size() == 1) {
    auto [region, at] = resolve(args.front(), 0);
    if (at || region->storage != Automatic || region->writable)
      error("invalid constant evaluation binding");
    region->enclosing_local = true;
    return 0;
  }
  if (strict && name == "__cf_local_binding" && args.size() == 1) {
    auto region = resolve(args.front(), 0).first;
    if (region->storage != Automatic || region->unknown_binding)
      error("not a constexpr-referenceable automatic object");
    return 0;
  }
  if (strict && name == "__cf_constexpr_error" && args.size() == 1)
    fail(loc, cstring(args.front(), 1024), "E.constexpr");
  if (strict && name == "__cf_constexpr_uncaught" && args.size() == 1)
    error("uncaught exception of type '" + cstring(args.front(), 1024) + "'");
  if (strict && name == "__cf_reinterpret_cast")
    fail(loc, "reinterpret_cast is not a constant expression", "E.constexpr");
  if (!strict && name == "__cf_operator_allocate" && args.size() == 2) {
    auto size = args[0].bits, alignment = args[1].bits;
    if (alignment && !std::has_single_bit(alignment))
      ub("precondition", "invalid alignment for operator new");
    auto padding = alignment > 16 ? alignment - 1 : 0;
    if (size > INT64_MAX || next > UINT64_MAX - padding ||
        UINT64_MAX - (next + padding) < align_up(size, 16) + 16)
      return 0;
    if (padding)
      next = align_up(next, alignment);
    auto p = alloc(size, ScalarNew);
    memory.at(p.bits).new_alignment = alignment;
    return p;
  }
  if (!strict && ((name == "__cf_operator_array" && args.size() == 2) ||
                  (name == "__cf_operator_check" && args.size() == 4))) {
    auto p = args.front();
    if (!p.bits)
      return 0;
    auto found = memory.find(p.bits);
    // A replacement function can return storage from its own arena.
    if (found == memory.end() || (found->second.storage != ScalarNew &&
                                  found->second.storage != ArrayNew))
      return 0;
    auto &region = found->second;
    if (name == "__cf_operator_array") {
      // The default array overload delegates to its scalar counterpart.
      // Keep the public allocation kind until that delegation is reversed.
      bool allocating = args[1].bits;
      if (region.storage != (allocating ? ScalarNew : ArrayNew))
        ub("deallocation", "array deallocation does not match the allocation");
      region.storage = allocating ? ArrayNew : ScalarNew;
    } else {
      if (args[3].bits && args[1].bits != region.bytes.size())
        ub("deallocation", "sized delete differs from allocation size");
      if (args[2].bits != region.new_alignment)
        ub("deallocation", "delete alignment differs from allocation");
    }
    return 0;
  }
  if (!strict && name.starts_with("__cf_pmr_"))
    return memory_resource(name, args);
  if (!strict && name == "__cf_coro_attach" && args.size() == 2) {
    auto frame = args.front();
    auto size = args[1].bits;
    auto [region, off] = resolve(frame, size, true, 8, true);
    auto limit = frame.bits + size;
    auto next_frame = coroutine_frames.lower_bound(frame.bits);
    if ((next_frame != coroutine_frames.end() && next_frame->first < limit) ||
        (next_frame != coroutine_frames.begin() &&
         std::prev(next_frame)->second.limit > frame.bits))
      ub("lifetime", "overlapping active coroutine frames");
    coroutine_frames.emplace_hint(next_frame, frame.bits,
                                  CoroutineFrame{limit});
    // A rebound allocator supplies uninitialized storage. Begin the frame
    // lifetime without touching an adjacent allocator or any other metadata.
    region->begin_object(off, size, "coroutine frame");
    region->forget(off, size);
    region->initialized.replace(off, size, size, Uninitialized);
    return 0;
  }
  if (!strict && ((name == "__cf_coro_detach" && args.size() == 1) ||
                  (name == "__cf_coro_slot" && args.size() == 3))) {
    auto frame = args.front();
    auto it = coroutine_frames.find(frame.bits);
    if (it == coroutine_frames.end() || !memory.contains(frame.origin.owner))
      ub("lifetime", "invalid or expired coroutine frame");
    auto &objects = it->second.objects;
    if (args.size() == 3) {
      auto &slot = objects[args[1].bits];
      if (slot && memory.contains(slot))
        release(slot);
      auto p = alloc(args[2].bits, Automatic);
      slot = p.bits;
      return p;
    }
    for (auto [_, address] : objects)
      if (memory.contains(address))
        release(address);
    auto size = it->second.limit - frame.bits;
    auto [region, off] = resolve(frame, size, true, 8, true);
    if (!region->end_object(off, size, "coroutine frame"))
      ub("lifetime", "coroutine frame lifetime ended before destruction");
    region->forget(off, size);
    region->initialized.replace(off, size, size, Inactive);
    coroutine_frames.erase(it);
    return 0;
  }
  if (name == "__cf_eh_state" && args.empty()) {
    auto &exception_state = current->exception_state;
    if (!exception_state.bits)
      exception_state = alloc(32, Automatic, true);
    return exception_state;
  }
  if (name == "__cf_terminate")
    error("std::terminate called", "E.vm.terminate");
  if (name == "__cf_contract_terminate")
    error("contract violation", "E.vm.contract");
  if (name == "__cf_allocate" && args.size() == 1) {
    auto p = alloc(args.front().bits, Allocator);
    auto &mask = memory.at(p.bits).initialized;
    std::ranges::fill(mask, Inactive);
    return p;
  }
  // Typed lifetime intrinsics encode the unqualified type in the call
  // symbol. The string view refers to immutable module-owned IR. Accept
  // earlier images whose intrinsics have no type suffix as well.
  auto separator = name.find('$');
  auto operation = string_view(name).substr(0, separator);
  auto object_type = separator == string::npos
                         ? string_view{}
                         : string_view(name).substr(separator + 1);
  if (operation == "__cf_eh_allocate" &&
      (args.size() == 1 || (strict && args.size() == 2))) {
    if (strict && mod.dialect.year < 26)
      error("throw-expression in constant evaluation before C++26");
    auto frame = alloc(args.front().bits, ScalarNew, true);
    if (args.size() == 2) {
      // The exception object follows the header in the same allocation.
      // Only the payload belongs to the object reached by a catch clause.
      auto offset = args[1].bits;
      if (offset >= args.front().bits || object_type.empty())
        error("invalid exception object layout");
      auto object = frame;
      object.bits += offset;
      begin_complete(memory.at(frame.bits), object, args.front().bits - offset,
                     object_type, false, LifetimeTrace::Action::Construct);
    }
    return frame;
  }
  if (!strict && operation == "__cf_adjust_base" && args.size() == 3) {
    // A constant pointer initializer can retain the range of a single
    // base. An adjustment to its enclosing object is not array arithmetic.
    // The displacement and extent come from the cast or the vtable, not
    // from the pointer. Keep lifetime, union and allocation identities.
    auto p = args[0];
    if (!p.bits)
      return p;
    if (!checked && !p.origin.owner)
      p = pointer(p.bits);
    auto region = resolve(p, 1, false, 1, true).first;
    auto top = p.bits + args[1].bits;
    auto size = args[2].bits;
    // During construction a virtual base may be outside the extent
    // of the current class. Its link still lies in the complete object.
    if (top >= p.origin.lo && top < p.origin.hi &&
        (size <= p.origin.hi - top ||
         (p.origin.hi - p.origin.owner == region->bytes.size() &&
          p.origin.lo == p.origin.owner))) {
      p.bits = top;
      return p;
    }
    if (top < p.origin.owner || top > p.bits || p.bits - top >= size ||
        size > region->bytes.size() - (top - p.origin.owner))
      ub("bounds", "base adjustment leaves the enclosing object");
    p.bits = p.origin.lo = top;
    p.origin.hi = top + size;
    p.origin.base_stride = 0;
    p.origin.subobject = true;
    return p;
  }
  // [class.cdtor] In an outer object the shared base can precede
  // the arm whose constructor is running. In either direction first
  // validate the vfptr or vbptr and the signed displacement, then
  // locate the requested subobject in the same active object graph.
  bool dynamic_top =
      strict && operation == "__cf_dynamic_top" && args.size() == 3;
  if (dynamic_top || (operation == "__cf_virtual_base" && args.size() == 2)) {
    auto p = args[0];
    if (!checked && !p.origin.owner)
      p = pointer(p.bits);
    auto [region, at] = resolve(p, 8, false, 1, true);
    auto start = at + args[1].bits;
    if (start > region->bytes.size())
      ub("bounds", "virtual base adjustment leaves the enclosing object");
    p.origin.lo = p.origin.owner;
    p.origin.hi = p.origin.owner + region->bytes.size();
    p.origin.base_stride = 0;
    p.bits = p.origin.owner + start;
    if (dynamic_top) {
      if (auto result = downcast(p, hex_bytes(cstring(args[2])), 0))
        return *result;
      error("virtual table does not designate the enclosing dynamic object");
    }
    if (strict && !object_type.empty()) {
      if (auto result = downcast(p, object_type, 0, true))
        return *result;
      error(
          "virtual base adjustment does not designate the requested subobject");
    }
    return p;
  }
  if (operation == "__cf_upcast" &&
      ((strict && args.size() == 2) || args.size() == 3)) {
    auto p = args[0];
    if (p.bits) {
      if (args.size() == 3 &&
          (args[2].bits <= args[1].bits || args[2].bits > INT_MAX))
        error("invalid embedded base stride");
      // [expr.add] A base is a single subobject even when the derived
      // object is an array element. Keep its union and lifetime identity.
      // [conv.ptr] Adjusting to a non-virtual base forms an address and
      // does not read the object or any mutable members within it.
      if (!checked && !p.origin.owner)
        p = pointer(p.bits);
      auto [region, offset] = resolve(p, 0, false, 1, true);
      if (args[1].bits > p.origin.hi - p.bits ||
          args[1].bits > region->bytes.size() - offset)
        ub("bounds", "base subobject extends past its enclosing object");
      p.origin.lo = p.bits;
      p.origin.hi = p.bits + args[1].bits;
      p.origin.base_stride = args.size() == 3 ? int(args[2].bits) : 0;
      p.origin.subobject = true;
    }
    return p;
  }
  if (strict && operation == "__cf_dynamic_target" && args.size() == 1) {
    if (!args[0].bits)
      return args[0];
    if (auto result = downcast(args[0], object_type, 0, true))
      return *result;
    error("dynamic adjustment does not designate the requested subobject");
  }
  if (strict && operation == "__cf_downcast" && args.size() == 3) {
    auto p = args[0];
    if (!p.bits && args[2].bits)
      return p;
    if (auto result = downcast(p, object_type, args[1].bits))
      return *result;
    error("static downcast does not designate a base subobject of the "
          "requested type");
  }
  if (strict && operation == "__cf_erase_type" &&
      (args.size() == 1 || args.size() == 2)) {
    auto p = args.front();
    // A handler can discover the statically thrown pointee type only
    // from the descriptor provided by another translation unit.
    string dynamic_type;
    if (args.size() == 2) {
      dynamic_type = cstring(args[1]);
      object_type = dynamic_type;
    }
    // Do not lose the actual bound when a pointer to an array of unknown
    // bound is subsequently converted to void*.
    if (p.bits && !matches_erased_type(p, object_type))
      p.origin.erased_type = &*stored_types.emplace(object_type).first;
    return p;
  }
  if (strict && operation == "__cf_from_void" && args.size() == 1) {
    auto p = args.front();
    if (mod.dialect.year < 26)
      error("conversion from void pointer in constant evaluation before C++26");
    if (p.bits && !matches_erased_type(p, object_type))
      error("void pointer does not point to an object of similar type");
    if (p.origin.erased_type && *p.origin.erased_type == object_type)
      p.origin.erased_type = nullptr;
    return p;
  }
  if (operation == "__cf_launder" && args.size() == 3) {
    auto p = launder(args[0], args[1].bits, args[2].bits, object_type);
    if (lifetime)
      lifetime->observe(
          observation_location(), steps, p.origin.owner, object_type,
          {LifetimeTrace::Action::Launder, args[0].origin.incarnation,
           p.origin.incarnation, p.bits - p.origin.owner, args[1].bits});
    return p;
  }
  if (operation == "__cf_array_object" && args.size() == 3) {
    auto p = args[0];
    auto [region, off] = resolve(p, args[1].bits, false, 1, true);
    if (!off && !p.origin.path && !p.origin.subobject &&
        args[1].bits == region->bytes.size() && !region->stride) {
      region->array_element = object_type;
      region->stride = args[2].bits;
    }
    return 0;
  }
  if (!strict && operation == "__cf_start_lifetime_as" &&
      (args.size() == 6 || args.size() == 8)) {
    auto p = args[0];
    auto count = args[1].bits, stride = args[2].bits, alignment = args[3].bits;
    if (!stride || !std::has_single_bit(alignment))
      error("invalid explicit object layout");
    if (count > UINT64_MAX / stride)
      ub("precondition", "array byte count exceeds size_t");
    if (!count) {
      if (p.bits && p.bits % alignment)
        ub("alignment", "misaligned empty array address");
      return p;
    }
    auto bytes = count * stride;
    auto [r, off] = resolve(p, bytes, true, alignment, true);
    // [obj.lifetime] No load, store or initialization takes place. Keep
    // known bytes, bit masks and pointer provenance across the transition.
    service_access(p.bits, bytes, true, LifetimeEffect::Begin);
    forget_members(*r, p, bytes);
    bool array = args.size() == 8 ? args[6].bits : count > 1 || !args[4].bits;
    if (!array && args.size() == 8) {
      begin_complete(*r, p, bytes, object_type, args[7].bits,
                     LifetimeTrace::Action::Start);
    } else if (!off && bytes == r->bytes.size() && array) {
      r->array_element = object_type;
      r->stride = stride;
    }
    r->begin_object(off, bytes, object_type);
    for (auto i = off; i < off + bytes; ++i) {
      char &state = r->initialized[i];
      if (!args[4].bits)
        state =
            (state == Initialized || state == Retained) ? Retained : Inactive;
      else if (state == Retained)
        state = Initialized;
      else if (state >= Inactive)
        state = r->initial;
      if (args[5].bits && state == Initialized && uint8_t(r->bytes[i]) > 1)
        ub("representation", "invalid bool representation at lifetime start");
    }
    p.origin.lo = p.bits;
    p.origin.hi = p.bits + bytes;
    p.origin.base_stride = 0;
    return p;
  }
  if (((operation == "__cf_within_lifetime" ||
        operation == "__cf_within_void") &&
       args.size() == 2) ||
      (operation == "__cf_within_derived" && args.size() == 3)) {
    auto p = args[0];
    if (!within_lifetime(p, args[1].bits))
      return 0;
    if (operation == "__cf_within_void")
      return matches_erased_type(p, object_type);
    if (operation == "__cf_within_derived")
      return downcast(p, object_type, args[2].bits).has_value();
    return 1;
  }
  if (operation == "__cf_start_lifetime" && args.size() == 4) {
    auto p = args[0];
    auto n = args[1].bits, align = args[2].bits;
    bool array = args[3].bits;
    if (!n || !std::has_single_bit(align))
      error("invalid explicit lifetime layout");
    auto [r, off] = resolve(p, n, false, align, true);
    // [obj.lifetime] Repeating the operation on a live object is a
    // no-op, even when none of its array elements have been constructed.
    bool member = false;
    if (p.origin.path) {
      auto &path = paths[p.origin.path];
      member = !path.subobject && path.at == off &&
               n == p.origin.hi - p.origin.lo &&
               (array || !mod.unions.at(string(path.type))
                              .fields.at(path.index)
                              .element_size);
      if (member) {
        auto active = r->unions.find({off, path.type});
        if (active != r->unions.end() && active->second.index == path.index)
          return 0;
      }
    }
    if (!member &&
        string_view(r->initialized)
                .substr(off, n)
                .find_first_not_of(inactive_bytes) != string_view::npos)
      return 0;
    resolve(p, n, true, align, true);
    if (member)
      activate(p, 1, true);
    service_access(p.bits, n, true, LifetimeEffect::Begin);
    forget_members(*r, p, n);
    r->begin_object(off, n, object_type);
    r->forget(off, n);
    r->initialized.replace(off, n, n, array ? Inactive : InactiveMember);
    return 0;
  }
  if (!strict && operation == "__cf_allocator_start" && args.size() == 4) {
    auto p = args[0];
    auto count = args[1].bits, stride = args[2].bits, alignment = args[3].bits;
    if (!stride || !std::has_single_bit(alignment) ||
        count > UINT64_MAX / stride)
      error("invalid allocator element layout");
    auto bytes = count * stride;
    auto [region, offset] = resolve(p, bytes, true, alignment, true);
    auto &blocks = region->allocator_blocks;
    if (blocks.contains(offset))
      ub("lifetime", "overlapping active allocator storage");
    service_access(p.bits, bytes, true, LifetimeEffect::Begin);
    blocks.emplace(offset, Region::NewObject{count, object_type, true});
    region->forget(offset, bytes);
    region->initialized.replace(offset, bytes, bytes, Inactive);
    p.origin.lo = p.bits;
    p.origin.hi = p.bits + bytes;
    p.origin.base_stride = 0;
    return p;
  }
  if (!strict && operation == "__cf_allocator_end" && args.size() == 3) {
    auto p = args[0];
    auto owner = memory.find(p.origin.owner);
    if (owner == memory.end())
      ub("deallocation", "allocator storage already released");
    auto &region = owner->second;
    auto offset = p.bits - owner->first;
    auto it = region.allocator_blocks.find(offset);
    if (it == region.allocator_blocks.end() || it->second.type != object_type ||
        it->second.size != args[1].bits)
      ub("deallocation", "allocator address, type or count mismatch");
    auto stride = args[2].bits;
    if (!stride || it->second.size > (region.bytes.size() - offset) / stride)
      error("invalid allocator element layout");
    auto size = it->second.size * stride;
    service_access(p.bits, size, true, LifetimeEffect::End);
    region.allocator_blocks.erase(it);
    region.initialized.replace(offset, size, size, Inactive);
    return 0;
  }
  if (strict && operation == "__cf_nonconstant_allocation")
    error("non-replaceable allocation in a constant expression");
  if (operation == "__cf_new_object" &&
      (args.size() == 4 || args.size() == 6)) {
    auto p = args[0];
    auto size = args[1].bits, alignment = args[2].bits;
    if (!std::has_single_bit(alignment))
      error("invalid allocation alignment");
    auto [region, offset] = resolve(p, size, true, alignment, true);
    service_access(p.bits, size, true, LifetimeEffect::Begin);
    region->new_objects[offset].push_back(
        {size, object_type, bool(args[3].bits)});
    forget_members(*region, p, size);
    if (args.size() == 6) {
      if (!args[3].bits)
        begin_complete(*region, p, size, object_type, args[4].bits,
                       LifetimeTrace::Action::New);
      else if (!offset && size == region->bytes.size()) {
        region->array_element = object_type;
        region->stride = args[5].bits;
      }
    }
    region->begin_object(offset, size, object_type);
    region->forget(offset, size);
    region->initialized.replace(offset, size, size, Uninitialized);
    return p;
  }
  if ((operation == "__cf_delete_object" && args.size() == 3) ||
      (operation == "__cf_abort_new" && args.size() == 2)) {
    auto p = args[0];
    auto owner = memory.find(p.origin.owner);
    if (owner == memory.end())
      ub("deallocation", "missing or already released dynamic object");
    auto &region = owner->second;
    auto offset = p.bits - owner->first;
    auto it = region.new_objects.find(offset);
    if (it == region.new_objects.end())
      ub("deallocation", "pointer does not designate a dynamic object");
    auto object = it->second.back();
    if (operation == "__cf_delete_object") {
      check_incarnation(region, p, object.size);
      if (object.array != bool(args[1].bits))
        ub("deallocation", "array and scalar new/delete mismatch");
      if (!args[2].bits && object_type != object.type)
        ub("deallocation", "type differs from the dynamically allocated type");
    } else {
      service_access(p.bits, object.size, true, LifetimeEffect::End);
      region.end_object(offset, object.size, object.type);
      region.initialized.replace(offset, object.size, object.size, Inactive);
    }
    it->second.pop_back();
    if (it->second.empty())
      region.new_objects.erase(it);
    return object.size;
  }
  if (operation == "__cf_retire" && args.size() == 2) {
    auto size = args[1].bits;
    auto [region, offset] = resolve(args[0], size, false, 1, true);
    service_access(args[0].bits, size, true, LifetimeEffect::End);
    region->initialized.replace(offset, size, size, Inactive);
    region->forget(offset, size);
    return 0;
  }
  if ((operation == "__cf_construct_at" || operation == "__cf_placement") &&
      (args.size() == 3 || args.size() == 4 || args.size() == 6)) {
    if (strict && mod.dialect.year < 26 && operation == "__cf_placement")
      error("placement new in constant evaluation requires C++26");
    auto p = args[0];
    auto n = args[1].bits, align = args[2].bits;
    if (!align || (align & (align - 1)) || align > 4096)
      error("invalid object alignment");
    auto [r, off] = resolve(p, n, true, align, true);
    // A non-allocating scalar new-expression may occupy storage from
    // a direct call to the corresponding global allocation function.
    if (operation == "__cf_placement" && args.size() >= 4 && !args[3].bits &&
        off == 0 && r->storage == ScalarNew && !p.origin.allocation &&
        r->allocator_blocks.empty() && n == r->bytes.size() &&
        !r->new_objects.contains(off))
      r->new_objects[off].push_back({n, object_type, false});
    if (p.origin.path && !paths[p.origin.path].subobject)
      activate(p, 1, true);
    service_access(p.bits, n, true, LifetimeEffect::Begin);
    forget_members(*r, p, n);
    if (args.size() == 6) {
      if (!args[3].bits)
        begin_complete(*r, p, n, object_type, args[4].bits,
                       operation == "__cf_placement"
                           ? LifetimeTrace::Action::Placement
                           : LifetimeTrace::Action::Construct);
      else if (!off && n == r->bytes.size()) {
        r->array_element = object_type;
        r->stride = args[5].bits;
      }
    }
    r->begin_object(off, n, object_type);
    r->forget(off, n);
    r->initialized.replace(off, n, n, r->initial);
    return p;
  }
  if (operation == "__cf_object_begin" && args.size() == 2) {
    auto n = args[1].bits;
    auto [r, off] = resolve(args[0], n, false, 1, true);
    service_access(args[0].bits, n, true, LifetimeEffect::Begin);
    r->begin_object(off, n, object_type);
    return 0;
  }
  if (operation == "__cf_object_end" && args.size() == 2) {
    auto n = args[1].bits;
    auto [r, off] = resolve(args[0], n, false, 1, true);
    check_incarnation(*r, args[0], n);
    if (!r->end_object(off, n, object_type))
      resolve(args[0], n);
    service_access(args[0].bits, n, true, LifetimeEffect::End);
    auto p = args[0];
    auto object = r->complete_at(off);
    while (object && p.origin.incarnation &&
           object->incarnation != p.origin.incarnation)
      object = r->complete_at(off, object->incarnation);
    if (object && off == object->start && off + n == object->end &&
        object->type == object_type && !p.origin.path && !p.origin.subobject) {
      object->live = false;
      if (lifetime)
        lifetime->observe(
            observation_location(), steps, p.origin.owner, object_type,
            {LifetimeTrace::Action::Destroy, 0, object->incarnation, off, n});
    }
    if (p.origin.path) {
      check_members(*r, p, n, false);
      auto &member = paths[p.origin.path];
      if (!member.subobject && member.at == off &&
          n == p.origin.hi - p.origin.lo &&
          !mod.unions.at(string(member.type))
               .fields.at(member.index)
               .element_size)
        r->unions.erase({off, member.type});
    }
    forget_members(*r, p, n);
    if (strict || mod.dialect.year < 23) {
      r->initialized.replace(off, n, n, Inactive);
      r->forget(off, n);
    } else {
      for (auto i = off; i < off + n; ++i) {
        char &state = r->initialized[i];
        state =
            (state == Initialized || state == Retained) ? Retained : Inactive;
      }
    }
    return 0;
  }
  if ((name == "__cf_array_size" && args.size() == 2) ||
      (name == "__cf_deallocate" && args.size() == 3)) {
    auto p = args[0];
    auto stride = args.back().bits;
    auto expected = name == "__cf_deallocate" ? Allocator : ArrayNew;
    if (p.bits != p.origin.owner || !memory.contains(p.bits) ||
        memory.at(p.bits).storage != expected || !stride ||
        memory.at(p.bits).bytes.size() % stride)
      ub("deallocation", "invalid array storage or element size");
    auto count = memory.at(p.bits).bytes.size() / stride;
    if (expected == ArrayNew)
      return count;
    if (count != args[1].bits)
      ub("deallocation", "deallocate count differs from allocated size");
    release(p.bits);
    return 0;
  }
  if (!strict) {
    if (name == "_Exit" && args.size() == 1)
      throw ImmediateExit{uint32_t(args.front().bits)};
    if ((name == "exit" || name == "quick_exit") && args.size() == 1)
      throw RequestedExit{uint32_t(args.front().bits), name == "quick_exit"};
    if ((name == "atexit" || name == "at_quick_exit") && args.size() == 1) {
      auto &arg = args.front();
      auto fn = function_at(arg.bits);
      if (!fn || (checked && arg.origin.owner != arg.bits))
        ub("function-pointer", "invalid termination handler address");
      if (fn->result != Void || fn->variadic || !fn->params.empty())
        ub("call-type", "incompatible termination handler");
      if (exit_handlers.size() + quick_exit_handlers.size() >= memory_limit / 8)
        return 1;
      auto &handlers = name == "atexit" ? exit_handlers : quick_exit_handlers;
      handlers.push_back(fn);
      return 0;
    }
    if (name == "signal" && args.size() == 2)
      return install_handler(int(args[0].bits), args[1]);
    if (auto result = thread_call(name, args))
      return *result;
    if (auto result = time_call(name, args))
      return *result;
    if (name == "getenv" && args.size() == 1) {
      // The guest has an empty environment. Validate the name without
      // forwarding it to the process hosting the virtual machine.
      cstring(args[0]);
      return 0;
    }
    if (name == "getentropy" && args.size() == 2) {
      auto size = args[1].bits;
      if (size > 256)
        return uint32_t(-1);
      string bytes(size, 0);
      if (!services.entropy(bytes))
        return uint32_t(-1);
      put(args[0], bytes, {});
      return 0;
    }
    if (name == "srand" && args.size() == 1) {
      rand_state = uint32_t(args[0].bits);
      return 0;
    }
    if (name == "rand" && args.empty()) {
      rand_state = rand_state * 1103515245u + 12345u;
      return rand_state >> 1;
    }
    if (auto result = file_call(name, args))
      return *result;
    if (auto result = stream_call(name, args, {types}))
      return *result;
    if (args.size() == 1 && name == "strlen")
      return cstring(args[0]).size();
    if (args.size() == 1 && name == "strerror") {
      // The virtual target starts in the C locale. Use guest-owned static
      // storage so the returned pointer never aliases a host address.
      auto &error_buffer = current->error_buffer;
      if (!error_buffer.bits)
        error_buffer = alloc(96, Static, true, false);
      auto code = int32_t(args[0].bits);
      static const std::unordered_map<int, string> descriptions = {
          {0, "Success"},
          {1, "Operation not permitted"},
          {2, "No such file or directory"},
          {5, "Input/output error"},
          {9, "Bad file descriptor"},
          {12, "Cannot allocate memory"},
          {13, "Permission denied"},
          {17, "File exists"},
          {22, "Invalid argument"},
          {28, "No space left on device"},
          {33, "Numerical argument out of domain"},
          {34, "Numerical result out of range"}};
      auto it = descriptions.find(code);
      string message =
          it != descriptions.end() ? it->second : "Error " + to_string(code);
      message.push_back(0);
      memory.at(error_buffer.bits).bytes.replace(0, message.size(), message);
      return error_buffer;
    }
    if (args.size() == 2 && (name == "strcmp" || name == "strcoll"))
      return cstring(args[0]).compare(cstring(args[1]));
    if (args.size() == 2 && name == "calloc") {
      if (args[0].bits && args[1].bits > memory_limit / args[0].bits)
        return 0;
      return alloc(args[0].bits * args[1].bits, Heap, true);
    }
    if (args.size() == 2 && name == "realloc") {
      auto p = args[0];
      auto fresh = alloc(args[1].bits, Heap);
      if (p.bits) {
        if (p.origin.owner != p.bits || !memory.contains(p.bits) ||
            memory.at(p.bits).storage != Heap)
          ub("deallocation", "invalid realloc argument");
        copy(fresh, p,
             std::min<size_t>(args[1].bits, memory.at(p.bits).bytes.size()));
        release(p.bits);
      }
      return fresh;
    }
    if (args.size() == 3) {
      auto a = args[0], b = args[1];
      auto n = args[2].bits;
      if (name == "__cf_exchange_bytes") {
        // Swap complete representations, including padding, provenance and
        // active union members, without interpreting any byte as a value.
        if (a.bits == b.bits || !n)
          return 0;
        if (a.origin.owner == b.origin.owner &&
            std::max(a.bits, b.bits) - std::min(a.bits, b.bits) < n)
          ub("overlap", "overlapping exchange ranges");
        auto work = alloc(n, Automatic);
        copy(work, a, n, true);
        copy(a, b, n, true);
        copy(b, work, n, true);
        release(work.bits);
        return 0;
      }
      if (name == "memcpy" || name == "memmove") {
        if (name == "memcpy" && a.origin.owner == b.origin.owner &&
            std::max(a.bits, b.bits) - std::min(a.bits, b.bits) < n)
          ub("overlap", "overlapping memcpy ranges");
        copy(a, b, n, false, name);
        return a;
      }
      if (name == "memset") {
        resolve(a, n, true);
        put(a, string(n, char(b.bits)), {});
        return a;
      }
      if (name == "memcmp")
        return read_bytes(a, n).compare(read_bytes(b, n));
      if (name == "strncmp") {
        if (!n) {
          resolve(a, 0);
          resolve(b, 0);
        }
        return cstring(a, n).compare(cstring(b, n));
      }
      if (name == "strxfrm") {
        auto text = cstring(b);
        auto size = text.size();
        if (n) {
          text.push_back(0);
          if (a.origin.owner == b.origin.owner &&
              (a.bits >= b.bits
                   ? a.bits - b.bits < text.size()
                   : b.bits - a.bits < std::min<uint64_t>(n, text.size())))
            ub("overlap", "overlapping strxfrm ranges");
          put(a, string_view(text).substr(0, n), {});
        }
        return size;
      }
    }
  }
  if (args.size() == 1) {
    Value v = args[0];
    auto allocate_implicit = [&](Storage storage) -> Value {
      auto ptr = alloc(v.bits, storage);
      if (ptr.bits && choices && choices->options.objects() && !strict &&
          v.bits > 0) {
        if (v.bits > CreationSet::max_allocation_bytes)
          ++choices->creations.oversize;
        else {
          auto mask = choices->select_objects(
              "allocation:" + name,
              {1, 0, 1, "byte", true, CreationSet::Kind::Allocation},
              unsigned(current->id), unsigned(steps), observation_location());
          if (!mask)
            memory.at(ptr.bits).initialized.assign(v.bits, Inactive);
        }
      }
      return ptr;
    };
    if (name == "malloc" && !strict)
      return allocate_implicit(Heap);
    if (name == "__cf_new")
      return allocate_implicit(ScalarNew);
    if (name == "__cf_new_array")
      return allocate_implicit(ArrayNew);
    if ((name == "free" && !strict) || name == "__cf_delete" ||
        (!strict && name == "__cf_operator_release") ||
        name == "__cf_delete_array") {
      if (v.bits) {
        Storage expected = name == "free"                ? Heap
                           : name == "__cf_delete_array" ? ArrayNew
                                                         : ScalarNew;
        if (v.bits != v.origin.owner || !memory.contains(v.bits) ||
            memory.at(v.bits).storage != expected)
          ub("deallocation", "invalid, mismatched, or repeated deallocation");
        release(v.bits);
      }
      return 0;
    }
  }
  error("call to unavailable function '" + name + "'", "E.vm.unresolved");
}
// A checked cursor refers to a guest allocation, never to the address
// of a host parameter. Its provenance selects the live invocation and
// its byte offset selects the next promoted argument in that invocation.
VM::Value VM::cursor(Value list) {
  if (checked && !active_lists.contains(list.bits))
    ub("va-list", "inactive va_list");
  auto [region, off] = resolve(list, 8, false, 8);
  Value position = unpack(list, 8);
  if (auto it = region->pointers.find(off); it != region->pointers.end())
    position.origin = it->second;
  if (!sequences.contains(position.origin.owner) ||
      position.bits < position.origin.owner ||
      position.bits > position.origin.hi || position.bits % 8)
    ub("va-list", "invalid or expired va_list cursor");
  return position;
}

VM::Value VM::next_argument(Value list, Type requested, string_view spelling,
                            bool string_input) {
  auto position = cursor(list);
  const auto &sequence = sequences.at(position.origin.owner);
  size_t index = (position.bits - position.origin.owner) / 8;
  if (index >= sequence.actual->size() - sequence.first)
    ub("va-exhausted", "va_arg has no remaining argument");
  Value result = sequence.actual->at(sequence.first + index);
  auto actual = result.type;
  string_view source;
  if (index < sequence.types->size())
    source = sequence.types->at(index);
  if (requested != Void) {
    // [cstdarg.syn] and C 7.16.1.1 permit the corresponding signed or
    // unsigned type for values representable in both. A pointer to void
    // and a pointer to a character type are also interchangeable here.
    auto unsigned_base = [](string_view type) {
      if (type.starts_with("unsigned "))
        type.remove_prefix(9);
      return type;
    };
    auto character = [](string_view t) {
      return t == "char*" || t == "signed char*" || t == "unsigned char*";
    };
    bool named = !spelling.empty() && !source.empty();
    bool same = actual == requested && (!named || source == spelling);
    bool paired =
        actual != Ptr && requested != Ptr && !floating(actual) &&
        !floating(requested) && size(actual) == size(requested) &&
        sign(actual) != sign(requested) &&
        (!named || unsigned_base(source) == unsigned_base(spelling)) &&
        !(result.bits >> (8 * size(actual) - 1));
    bool pointers = actual == Ptr && requested == Ptr &&
                    ((source == "void*" && character(spelling)) ||
                     (spelling == "void*" && character(source)));
    // A library string conversion accepts a read-only view of either
    // a mutable array or a literal. Keep ordinary va_arg checks exact.
    bool text = string_input && actual == Ptr &&
                ((source == "char*" && spelling == "char const*") ||
                 (source == "wchar_t*" && spelling == "wchar_t const*"));
    if (!same && !paired && !pointers && !text)
      ub("va-type", "va_arg requested '" +
                        string(named ? spelling : ir::name(requested)) +
                        "' for an argument of type '" +
                        string(named ? source : ir::name(actual)) + "'");
  }
  put(list, pack(position.bits + 8, 8), position.origin);
  return result;
}

int VM::abort_signal() const {
  return mod.target.os == Target::Windows ? 22 : 6;
}
bool VM::valid_signal(int number) const {
  return number == 2 || number == 4 || number == abort_signal() ||
         number == 8 || number == 11 || number == 15;
}
VM::Value VM::install_handler(int number, Value handler) {
  if (!valid_signal(number))
    return UINT64_MAX;
  if (handler.bits > 1) {
    auto it = indirect.find(handler.bits);
    if (it == indirect.end() ||
        (checked && handler.origin.owner != handler.bits))
      ub("function-pointer", "invalid signal handler address");
    auto &fn = *it->second;
    if (fn.result != Void || fn.variadic || fn.params.size() != 1 ||
        fn.params.front() != I32)
      ub("call-type", "incompatible signal handler");
  }
  auto previous = handlers[number];
  handlers[number] = handler;
  return previous;
}
int VM::deliver_signal(int number, bool aborting) {
  if (!valid_signal(number))
    return 1;
  auto handler = handlers[number];
  if (handler.bits == 1 && !aborting)
    return 0;
  if (handler.bits <= 1) {
    if (aborting)
      error("abort called", "E.vm.abort");
    throw ImmediateExit{uint32_t(128 + number)};
  }
  // Dispositions are shared, while a running handler blocks its own
  // signal on the receiving thread. Coalesce repeated pending raises.
  if (mod.target.os != Target::Windows) {
    for (auto &frame : current->calls)
      if (frame.signal == number) {
        if (aborting)
          error("abort called from its handler", "E.vm.abort");
        frame.pending = true;
        return 0;
      }
  } else
    handlers[number] = {};
  auto &function = *indirect.at(handler.bits);
  if (function.code.empty()) {
    builtin(function.name, {Value(number)});
    if (aborting)
      error("abort handler returned", "E.vm.abort");
    return 0;
  }
  enter(*current, function, {Value(number)});
  auto &frame = current->calls.back();
  frame.signal = number;
  frame.aborting = aborting;
  return 0;
}
// The frame pointer is already an operand of each relevant CFIR
// operation. Reference counts and the disposer live inside the exception
// allocation, so an interior store identifies it by its storage owner.
void VM::observe_exception(const Function &f, const Inst &x, const Value &a,
                           const Value &b) {
  auto log = evaluation_calls ? &evaluation_calls->exceptions : lifetime;
  if (!log)
    return;
  auto &site = f.exception_sites.at(x.exception_site - 1);
  using enum ExceptionAction;
  uint64_t owner = a.bits, offset = 0;
  switch (site.action) {
  case DeferredCleanup:
  case Unwind:
    offset = a.bits - a.origin.owner;
    owner = a.origin.owner;
    break;
  case Raise:
  case Rethrow:
  case RethrowPointer:
    owner = a.origin.owner;
    break;
  case Handle:
  case Defer:
  case Propagate:
  case Dispatch:
    owner = b.bits;
    break;
  case Terminate:
    if (x.op == Store)
      owner = b.bits;
    break;
  case Release:
  case Leave:
    break;
  }
  auto &use = site.location ? site.location
              : loc         ? loc
                            : current->trace.back().first;
  log->exception(site.action, use, site.type, f.name,
                 unsigned(current->calls.size()), current->id, steps, owner,
                 offset);
}

void VM::execute_frame() {
  auto &frame = current->calls.back();
  auto &f = *frame.function;
  auto &name = f.name;
  auto &pc = frame.pc;
  auto &args = frame.args;
  auto &values = frame.values;
  auto &slots = frame.slots;
  auto &argument_block = frame.argument_block;
  auto &started_list = frame.started_list;
  auto &types = frame.plan->types;
  auto &labels = frame.plan->labels;
  auto detector = race_detector();
  auto order = [&](const Inst &x, bool success = true) {
    size_t first = atomic_operands(x.op);
    if (x.args.size() == first)
      return MemoryOrder::SeqCst;
    auto raw = values[x.args[first + !success]].bits;
    if (raw > static_cast<unsigned>(MemoryOrder::SeqCst))
      ub("precondition", "invalid atomic memory order");
    return static_cast<MemoryOrder>(raw);
  };
  while (pc < f.code.size()) {
    if (!(steps & 255))
      poll(cancel, strict ? "constexpr" : "vm");
    if (steps >= slice)
      return;
    auto index =
        choices && choices->options.model == AnalysisOptions::Model::Arguments
            ? choices->instruction(f, pc, frame.order)
            : pc;
    ++pc;
    auto &x = f.code[index];
    loc = x.loc;
    if (++steps > limit)
      error("evaluation step limit exceeded", "E.vm.limit");
    if (x.vol && strict)
      error("volatile access in a constant expression");
    int r = x.args.empty() ? 0 : x.args[0],
        s = x.args.size() < 2 ? 0 : x.args[1];
    Value a = values[r], b = values[s], v;
    // A friendly byte can travel through parameter initialization, a
    // result object and a simple assignment. Its numeric bits cannot be
    // observed by arithmetic, promotions, control flow or a host builtin.
    if (x.op != Call && x.op != Indirect && x.op != Ret && x.op != Store &&
        x.op != StoreBits &&
        (a.state != Initialized || b.state != Initialized ||
         x.args.size() > 2)) {
      ByteState state = Initialized;
      for (int id : x.args) {
        auto current_state = values[id].state;
        if (current_state == Uninitialized)
          uninitialized(Uninitialized);
        if (current_state == Erroneous)
          state = Erroneous;
      }
      if (state != Initialized)
        uninitialized(state);
    }
    switch (x.op) {
    case Nop:
    case Label:
      continue;
    case Arg:
      v = args.at(x.imm);
      break;
    case Const:
      v = x.imm;
      break;
    case X86Cpuid:
      error("CPUID requires native execution", "E.vm.target");
    case X86Timestamp:
    case X86Hint:
      error("x86-64 instruction requires native execution", "E.vm.target");
    case FrameAddress:
      if (strict)
        error("frame address in a constant expression");
      // One opaque address per invocation, including across suspension.
      if (!frame.frame_address)
        frame.frame_address = alloc(16, Automatic, false, false).bits;
      v = pointer(frame.frame_address);
      break;
    case Alloc:
      if (slots[x.dst] && memory.contains(slots[x.dst]))
        release(slots[x.dst]);
      v = alloc(x.imm, Automatic, false, true, size_t(x.extra));
      if (!x.symbol.empty()) {
        auto &region = memory.at(v.bits);
        region.complete = {x.symbol, 1, false, true, 0, region.bytes.size()};
        region.last_incarnation = 1;
        v.origin.incarnation = 1;
      }
      slots[x.dst] = v.bits;
      break;
    case End:
      if (a.bits != a.origin.owner || !memory.contains(a.bits) ||
          memory.at(a.bits).storage != Automatic)
        ub("lifetime", "invalid end of object lifetime");
      release(a.bits);
      if (lifetime && x.range_site)
        lifetime->ended(x.range_site, steps);
      continue;
    case Freeze: {
      auto [m, o] = resolve(a, 0);
      if (o != 0)
        error("cannot freeze a partial object");
      // The most derived destructor is allowed to modify the object
      // once its lifetime ends, including dispatch and base links.
      m->writable = x.imm == 1;
      m->mutable_bits.clear();
      if (x.args.size() == 2)
        m->mutable_bits = read_bytes(b, m->bytes.size());

      continue;
    }
    case Bounds:
      resolve(a, 0);
      if (uint64_t(x.imm) > a.origin.hi - a.bits)
        ub("bounds", "subobject extends past its enclosing object");
      v = a;
      if (x.extra == 1 && a.origin.lo == a.bits &&
          a.origin.hi == a.bits + uint64_t(x.imm))
        break;
      v.origin.subobject = true;
      v.origin.lo = a.bits;
      v.origin.hi = a.bits + uint64_t(x.imm);
      v.origin.base_stride = 0;
      if (v.origin.hi != a.origin.hi)
        v.origin.terminator = 0;
      if (a.origin.path && !paths[a.origin.path].subobject) {
        auto path = paths[a.origin.path];
        path.subobject = true;
        v.origin.path = intern(path);
      }
      break;
    case Packed:
      v = a;
      v.origin.packing = uint8_t(a.alignment(x.imm));
      break;
    case UnionField:
      v = project(a, x, x.args.size() == 2 ? b.bits : uint64_t(x.imm));
      break;
    case UnionActivate:
      activate(a, x.imm ? size_t(x.imm) : 1, x.imm == 0);
      continue;
    case Distance: {
      auto same_object = [](const Provenance &x, const Provenance &y) {
        return x.owner == y.owner && x.lo == y.lo && x.hi == y.hi &&
               x.base_stride == y.base_stride && x.path == y.path &&
               x.allocation == y.allocation && x.incarnation == y.incarnation;
      };
      if (!same_object(a.origin, b.origin) ||
          (!a.origin.owner && (a.bits || b.bits)))
        ub("pointer-difference",
           "subtraction of pointers into different objects");
      if (a.origin.owner) {
        check_position(a);
        check_position(b);
      }
      v = a.bits - b.bits;
      break;
    }
    case Guard:
      if (!a.bits) {
        if (x.imm == 1)
          ub("unsequenced", "unsequenced accesses to the same memory location");
        if (x.imm == 2)
          ub("missing-return",
             "flowed off the end of a value-returning function");
        if (x.imm == 3)
          ub("precondition", "standard library precondition violated");
        if (x.imm == 4)
          ub("recursive-init", "recursive initialization of a local static");
        if (x.imm == 5)
          error("bit_cast of this type is not a constant expression");
        if (x.imm == 6)
          ub("null-member", "application of a null pointer to member");
        if (x.imm == 7)
          error("constructing an object with virtual bases requires C++26 in "
                "constant evaluation");
        if (x.imm == 8)
          ub("noreturn", "function declared [[noreturn]] returned normally");
        if (x.imm == 9)
          ub("bit-count",
             "zero argument to a bit count requiring a nonzero operand");
        ub("guard", "failed a semantic check");
      }
      continue;
    case ThreadAddr:
    case Addr:
      if (x.op == Addr && !strict && !addresses.contains(x.symbol)) {
        int id = x.symbol == "stdin" || x.symbol == "__stdinp"     ? 0
                 : x.symbol == "stdout" || x.symbol == "__stdoutp" ? 1
                 : x.symbol == "stderr" || x.symbol == "__stderrp" ? 2
                                                                   : -1;
        if (id >= 0) {
          auto handle = standard_stream(id);
          auto slot = alloc(8, Static);
          put(slot, pack(handle.bits, 8), handle.origin);
          addresses[x.symbol] = slot.bits;
        }
      }
      v = pointer(address(x.symbol));
      v.bits += x.imm;
      if (checked && x.imm)
        resolve(v, 0);
      break;
    case BitCast:
      v = a.bits;
      if (checked && x.type == Bool && (v.bits & 255) > 1)
        ub("representation", "invalid bool representation");
      break;
    case LoadBits:
    case StoreBits: {
      bool write = x.op == StoreBits;
      if (write)
        bit_access(a, types[s], x.extra, int(x.imm), b, x.vol);
      else
        v = bit_access(a, x.type, x.extra, int(x.imm), std::nullopt, x.vol,
                       x.byte_transfer);
      if (detector) {
        if (x.bit_group_bytes)
          detector->access(x, steps, current->id, a.bits - x.bit_group_back,
                           x.bit_group_bytes, write);
        else
          detector->access(x, steps, current->id, a.bits + x.extra / 8,
                           (x.extra % 8 + x.imm + 7) / 8, write);
      }
      if (write)
        continue;
      break;
    }
    case SaveContext:
      save_context(a, x.dst);
      v = 0;
      break;
    case RestoreContext:
      restore_context(a, int(b.bits));
      return;
    case VaStart:
    case VaCopy: {
      if (strict)
        error("variadic argument access in a constant expression");
      if (x.imm && checked)
        ub("va-start", "invalid last named parameter in va_start");
      auto n = mod.target.va_list_size();
      resolve(a, n, true, 8);
      if (checked && active_lists.contains(a.bits))
        ub("va-list", "va_list reinitialized before va_end");
      if (x.op == VaCopy) {
        cursor(b);
        copy(a, b, n, true);
      } else {
        if (!argument_block.bits) {
          size_t count = args.size() - f.params.size();
          argument_block = alloc(8 * count, Automatic);
          sequences.emplace(
              argument_block.bits,
              ArgumentSequence{&args, frame.variadic_types, f.params.size()});
        }
        put(a, pack(argument_block.bits, 8), argument_block.origin);
      }
      active_lists[a.bits] = frame.serial;
      started_list = true;
      continue;
    }
    case VaArg:
      if (strict)
        error("va_arg in a constant expression");
      v = next_argument(a, x.type, x.symbol, x.imm);
      break;
    case VaEnd:
      if (strict)
        error("va_end in a constant expression");
      if (checked && (!active_lists.contains(a.bits) ||
                      active_lists.at(a.bits) != frame.serial))
        ub("va-list",
           "va_end does not match a va_start or va_copy in this function");
      active_lists.erase(a.bits);
      put(a, pack(0, 8), {});
      continue;
    case FenvGet:
    case FenvSet:
      if (strict)
        error("floating-point environment access in a constant expression");
      if (x.op == FenvSet) {
        current->environment = a.bits;
        continue;
      }
      v = current->environment;
      break;
    case AtomicFence: {
      auto requested = order(x);
      if (detector && !x.imm) // A signal fence is local to one thread.
        detector->fence(current->id, requested);
      continue;
    }
    case AtomicCompare:
    case AtomicExchange:
    case AtomicLoad:
    case Load: {
      int n = size(x.type);
      auto [m, o] = resolve(a, n, false, x.op == Load ? a.alignment(n) : n);
      if (x.op == Load || x.op == AtomicLoad) {
        auto requested = x.op == Load ? MemoryOrder::Relaxed : order(x);
        if (detector)
          detector->access(x, steps, current->id, a.bits, n, false, requested);
      }
      if (x.byte_transfer) {
        v.bits = uint8_t(m->bytes[o]);
        v.state = ByteState(m->initialized[o]);
        // [expr.const.core] excludes the lvalue-to-rvalue conversion
        // of an indeterminate object even when [basic.indet] permits
        // propagation. Erroneous bytes can be overwritten before use.
        if (strict && v.state == Uninitialized)
          uninitialized(v.state);
        break;
      }
      auto bytes = read_bytes(a, n);
      for (int i = n - 1; i >= 0; --i)
        v.bits = (v.bits << 8) | uint8_t(bytes[i]);
      if (checked && x.type == Bool && v.bits > 1)
        ub("representation", "invalid bool representation");
      if (n == 8 && m->pointers.contains(o))
        v.origin = m->pointers.at(o);
      if (x.op == AtomicExchange || x.op == AtomicCompare) {
        bool write =
            x.op == AtomicExchange || normalize(v.bits, x.type) == b.bits;
        auto requested = order(x, write);
        if (detector)
          detector->access(x, steps, current->id, a.bits, n, write, requested);
        if (!write)
          break;
        auto desired = values[x.args[x.op == AtomicCompare ? 2 : 1]];
        resolve(a, n, true, n);
        put(a, pack(desired.bits, n), desired.origin, x.vol);
      }
      // Failed compare-exchange retries do not start propagation.
      if (x.exception_site)
        observe_exception(f, x, a, b);
      break;
    }
    case AtomicStore:
    case Store: {
      int n = size(types[s]);
      auto [region, at] =
          resolve(a, n, true, x.op == Store ? a.alignment(n) : n);
      auto requested = x.op == Store ? MemoryOrder::Relaxed : order(x);
      if (detector)
        detector->access(x, steps, current->id, a.bits, n, true, requested);
      put(a, pack(b.bits, n), b.origin, x.vol);
      if (b.state != Initialized)
        region->initialized[at] = b.state;
      if (x.exception_site)
        observe_exception(f, x, a, b);
      continue;
    }
    case Copy:
      copy(a, b, x.imm, true);
      if (detector) {
        detector->access(x, steps, current->id, b.bits, x.imm, false);
        detector->access(x, steps, current->id, a.bits, x.imm, true);
      }
      continue;
    case Fill:
      resolve(a, x.imm, true);
      if (detector)
        detector->access(x, steps, current->id, a.bits, x.imm, true);
      put(a, string(x.imm, char(b.bits)), {});
      continue;
    case AdjustThis: {
      // Native CFIR replay follows the same transfer as the leaf jump.
      // Keep the original vararg descriptors and the caller's result slot.
      auto it = fns.find(x.symbol);
      if (it == fns.end())
        error("undefined thunk target '" + x.symbol + "'");
      auto params = std::move(args);
      params[x.extra].bits += x.imm;
      auto tags = frame.variadic_types;
      int destination = frame.destination;
      leave_frame(false);
      enter(*current, *it->second, std::move(params), destination, tags);
      return;
    }
    case Call:
    case Indirect: {
      if (x.exception_site)
        observe_exception(f, x, a, b);
      vector<Value> params;
      for (size_t k = x.op == Indirect; k < x.args.size(); ++k)
        params.push_back(values[x.args[k]]);
      if (x.op == Indirect) {
        if (!indirect.contains(a.bits) || (checked && a.origin.owner != a.bits))
          ub("function-pointer", "invalid indirect call");
        auto &fn = *indirect.at(a.bits);
        if (checked) {
          if (fn.result != x.type || params.size() < fn.params.size() ||
              x.vector_call != fn.vector_call ||
              (!fn.variadic && params.size() != fn.params.size()) ||
              x.extra != (fn.variadic ? int(fn.params.size()) + 1 : 0))
            ub("call-type", "incompatible function call");
          for (size_t i = 0; i < fn.params.size(); ++i)
            if (fn.params[i] != types[x.args[i + 1]])
              ub("call-type", "incompatible argument in indirect call");
        }
      }
      const auto &callee =
          x.op == Indirect ? indirect.at(a.bits)->name : x.symbol;
      if (auto it = fns.find(callee); it != fns.end()) {
        enter(*current, *it->second, std::move(params), x.dst,
              &x.variadic_types);
        return;
      }
      for (auto &param : params)
        if (param.state != Initialized)
          uninitialized(param.state);
      if (current->calls.size() >= size_t(depth_limit))
        error("evaluation call depth exceeded", "E.vm.limit");
      if (!strict && ((callee == "raise" && params.size() == 1) ||
                      (callee == "abort" && params.empty()))) {
        bool aborting = callee == "abort";
        int number = aborting ? abort_signal() : int(params[0].bits);
        if (int result = deliver_signal(number, aborting); x.dst) {
          values[x.dst] = result;
          values[x.dst].type = I32;
        }
        return;
      }
      if (detector) {
        // A direct symbol or an indirect function name belongs to the IR.
        // Keep the operation name without a lifetime type suffix.
        auto name = string_view(callee).substr(0, callee.find('$'));
        ServiceScope scope(service, {&x, name, current->id});
        v = builtin(callee, params, x.variadic_types);
      } else
        v = builtin(callee, params, x.variadic_types);
      break;
    }
    case Jump:
      pc = labels.at(x.label());
      continue;
    case Branch:
      pc = labels.at(a.bits ? x.label() : x.extra);
      continue;
    case Ret: {
      int destination = frame.destination;
      int pending = frame.pending ? frame.signal : 0;
      if (frame.aborting)
        error("abort handler returned", "E.vm.abort");
      leave_frame(false);
      if (pending) {
        deliver_signal(pending, false);
        return;
      }
      if (current->calls.empty()) {
        if (!current->finalizing)
          current->result = a;
      } else if (destination) {
        a.bits = normalize(a.bits, f.result);
        a.type = f.result;
        current->calls.back().values[destination] = a;
      }
      return;
    }
    case Breakpoint:
      error("execution reached a breakpoint", "E.vm.breakpoint");
    case Trap:
      error("execution reached a trap in '" + name + "'", "E.vm.trap");
    default: {
      if (x.op == Add && x.type == Ptr) {
        v = {a.bits + b.bits, a.origin};
        if (strict && b.bits != 0) {
          auto it = memory.find(a.origin.owner);
          if (it != memory.end() && it->second.unknown_bound)
            error("pointer arithmetic on array of unknown bound");
        }
        if (checked && (a.bits || b.bits))
          check_position(v);
        break;
      }
      Type from = types[r];
      if (strict && comparison(x.op) && from == Ptr && a.bits && b.bits &&
          a.origin.owner != b.origin.owner) {
        auto unknown = [&](const Value &p) {
          auto it = memory.find(p.origin.owner);
          return it != memory.end() && it->second.unknown_binding;
        };
        if (unknown(a) || unknown(b))
          error("comparison depends on an unknown reference binding");
      }
      if (checked && (x.op == Div || x.op == Mod) &&
          (b.bits == 0 ||
           (floating(from) && b.bits == (uint64_t(1) << (8 * size(from) - 1)))))
        ub("division", "division by zero");
      auto result = observes_environment && floating_effect(x.op, from, x.type)
                        ? floating_operation(x.op, from, x.type, a.bits, b.bits)
                        : evaluate(x.op, from, x.type, a.bits, b.bits,
                                   strict || (checked && !floating(from)));
      if (!result) {
        if (x.op == Sqrt)
          ub("domain", "square root of a negative number");
        if (x.op == Shl || x.op == Shr)
          ub("shift", "negative or excessive shift count");
        if (x.op == Cast)
          ub("conversion", "out-of-range floating-to-integral conversion");
        if (x.op == Div || x.op == Mod)
          ub("division", "division by zero or unrepresentable quotient");
        ub("overflow",
           "signed arithmetic overflow in '" + string(ir::name(x.op)) + "'");
      }
      v = *result;
      if (x.op == Cast && size(x.type) == 8 && a.bits == v.bits)
        v.origin = a.origin;
      break;
    }
    }
    if (x.dst) {
      v.bits = normalize(v.bits, x.type);
      v.type = x.type;
      values[x.dst] = v;
      if (lifetime && x.return_read && v.state == Initialized)
        lifetime->return_read(x.loc, steps, int32_t(v.bits));
    }
  }
  error("execution reached the end of '" + name + "'");
}
} // namespace cf::ir
