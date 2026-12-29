#include "ir/msvc_rtti.hpp"
#include "ir/vm.hpp"

namespace cf::ir {
// Native IR replay uses image base zero, as in VM::relocate. Provide the
// CRT-owned type_info table once per image. A type descriptor is itself a
// polymorphic object: typeid(typeid(T)) follows this table's locator.
uint64_t VM::microsoft_type_table() {
  constexpr uint32_t locator = 16, tree = 40, bases = 56, base = 64, type = 96;
  string name = ".?AVtype_info@@";
  auto size = type + 16 + name.size() + 1;
  auto start = alloc(size, Static, true, false, 8).bits;
  if (start + size > 0xffffffffu)
    error("type_info table exceeds the Microsoft image range");
  auto &bytes = memory.at(start).bytes;
  auto word = [&](int offset, uint32_t n) {
    bytes.replace(offset, 4, pack(n, 4));
  };
  auto relative = [&](int offset, uint32_t target) {
    word(offset, uint32_t(start + target));
  };
  auto table = start + 8;
  bytes.replace(0, 8, pack(start + locator, 8));
  static const Function destructor{msvc::type_info_delete, Ptr, {Ptr, U32}};
  bytes.replace(8, 8, pack(bind_function(destructor), 8));
  word(locator, 1);
  relative(locator + 12, type);
  relative(locator + 16, tree);
  relative(locator + 20, locator);
  word(tree + 8, 1);
  relative(tree + 12, bases);
  relative(bases, base);
  relative(base, type);
  word(base + 12, 0xffffffffu);
  word(base + 20, 64);
  relative(base + 24, tree);
  bytes.replace(type, 8, pack(table, 8));
  bytes.replace(type + 16, name.size(), name);
  addresses[msvc::type_info_table] = table;
  return table;
}

// [expr.dynamic.cast] Walk the Microsoft x64 hierarchy emitted by the
// frontend. Work in guest memory throughout. A merged image can have
// multiple descriptors for the same type in separately compiled units.
VM::Value VM::microsoft_cast(const vector<Value> &args) {
  if (args.size() != 5 || args[4].bits)
    error("unsupported Microsoft dynamic cast request", "E.vm.rtti");
  auto receiver = args[0].bits;
  if (!receiver)
    return 0;
  auto load = [&](uint64_t addr, int width) {
    return unpack(pointer(addr), width);
  };
  auto word = [&](uint64_t addr) { return load(addr, 4); };
  auto displacement = [&](uint64_t addr) { return int32_t(word(addr)); };
  auto vfptr = load(receiver, 8);
  auto locator = load(vfptr - 8, 8);
  if (word(locator) != 1 || word(locator + 20) != locator)
    error("invalid Microsoft object locator", "E.vm.rtti");
  auto top = receiver - word(locator + 4);
  if (auto cd = word(locator + 8))
    top -= displacement(receiver - cd);
  auto source = receiver - int32_t(args[1].bits);
  auto tree = word(locator + 16);
  auto count = word(tree + 8);
  auto bases = word(tree + 12);
  if (!count)
    error("empty Microsoft class hierarchy", "E.vm.rtti");
  resolve(pointer(bases), size_t(count) * 4);

  auto type_name = [&](uint64_t descriptor) {
    return cstring(pointer(descriptor + 16));
  };
  auto from = type_name(args[2].bits);
  auto to = type_name(args[3].bits);
  struct Match {
    uint64_t address = 0;
    bool ambiguous = false, accessible = false;
    void add(uint64_t candidate, bool visible) {
      if (address && address != candidate)
        ambiguous = true;
      address = candidate;
      accessible |= visible;
    }
    bool unique() const { return address && !ambiguous && accessible; }
  };
  Match down, cross;
  bool public_source = false;
  // The array is in preorder. A target's source bases occupy its
  // descendant interval. A private edge hides only its own subtree
  // for the downcast, independent of the path above the target.
  uint64_t target = 0, end = 0, hidden_end = 0;
  for (uint64_t i = 0; i < count; ++i) {
    if (++steps > limit)
      error("evaluation step limit exceeded", "E.vm.limit");
    auto base = word(bases + i * 4);
    auto next = i + 1 + word(base + 4);
    if (next > count)
      error("invalid Microsoft base interval", "E.vm.rtti");
    auto flags = word(base + 20);
    if (i < end && (flags & 4))
      hidden_end = std::max(hidden_end, next);
    auto type = type_name(word(base));
    if (type != from && type != to)
      continue;
    // A virtual base's displacement is relative to the vbptr itself.
    auto part = top;
    if (auto pdisp = displacement(base + 12); pdisp >= 0) {
      auto vbptr = top + pdisp;
      part = vbptr + displacement(load(vbptr, 8) + displacement(base + 16));
    }
    part += displacement(base + 8);
    if (type == to) {
      target = part;
      end = next;
      hidden_end = i;
      cross.add(part, !(flags & 1));
    }
    if (type == from && part == source) {
      public_source |= !(flags & 1);
      if (i < end)
        down.add(target, i >= hidden_end);
    }
  }
  if (down.unique())
    return pointer(down.address);
  if (public_source && cross.unique())
    return pointer(cross.address);
  return 0;
}
} // namespace cf::ir
