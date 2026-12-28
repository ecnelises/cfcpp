#include "front/msvc_rtti.hpp"
#include "front/dispatch.hpp"
#include "front/lower.hpp"
#include "front/msvc.hpp"
#include <algorithm>

namespace cf::front {
string microsoft_descriptor(Ty t) {
  return ".Lcf.ms.type." + hex_bytes(t->plain->name);
}

string microsoft_locator(const DispatchTable &table) {
  return table.symbol + ".locator";
}

namespace {
// Windows x64 uses image-relative 32-bit fields in the RTTI structures
// declared by the SDK's rttidata.h, even for the locator's self-reference.
void word(ir::Data &data, int offset, int value) {
  for (int i = 0; i != 4; ++i)
    data.bytes.at(offset + i) = char(uint32_t(value) >> (8 * i));
}

void relative(ir::Data &data, int offset, const string &symbol) {
  data.fixups.push_back({offset, symbol});
  data.fixups.back().rva = true;
}

string hierarchy(const Record &r) {
  return ".Lcf.ms.hierarchy." + hex_bytes(r.name);
}

struct Subobject {
  const Record *record;
  int offset, flags, descendants;
};
} // namespace

void emit_microsoft_hierarchy(ir::Module &module, const Record &r) {
  // The base array is a preorder traversal, including the complete
  // object. Each entry covers itself followed by its descendants.
  constexpr int multiple = 1, ambiguous = 4;
  constexpr int hidden = 1, repeated = 2, private_edge = 4, private_path = 8,
                has_hierarchy = 64;
  vector<Subobject> bases;
  std::unordered_map<const Record *, int> counts;
  int attributes = 0;
  auto visit = [&](auto &&self, const Record &part, int delta,
                   int flags) -> void {
    auto start = bases.size();
    bases.push_back({&part, delta, flags, 0});
    if (part.bases.size() > 1)
      attributes |= multiple;
    if (++counts[&part] > 1)
      attributes |= ambiguous;
    for (auto edge : part.bases) {
      int next = flags & (hidden | private_path);
      if (edge->access != Access::Public)
        next |= hidden | private_edge | private_path;
      self(self, *edge->type->record, delta + edge->offset, next);
    }
    bases[start].descendants = int(bases.size() - start - 1);
  };
  visit(visit, r, 0, 0);
  auto name = hierarchy(r);
  ir::Data array{name + ".bases", string(4 * (bases.size() + 1), 0), 4, true,
                 true};
  for (size_t i = 0; i < bases.size(); ++i) {
    auto &base = bases[i];
    ir::Data descriptor{name + ".base." + to_string(i), string(28, 0), 4, true,
                        true};
    relative(descriptor, 0, microsoft_descriptor(base.record->type));
    word(descriptor, 4, base.descendants);
    word(descriptor, 8, base.offset);
    word(descriptor, 12, -1); // PMD.pdisp, no virtual base pointer
    if (counts.at(base.record) > 1)
      base.flags |= repeated;
    word(descriptor, 20, base.flags | has_hierarchy);
    relative(descriptor, 24, hierarchy(*base.record));
    relative(array, int(i * 4), descriptor.name);
    module.data.push_back(std::move(descriptor));
  }
  ir::Data tree{name, string(16, 0), 4, true, true};
  word(tree, 4, attributes);
  word(tree, 8, int(bases.size()));
  relative(tree, 12, array.name);
  module.data.push_back(std::move(array));
  module.data.push_back(std::move(tree));
  for (auto &table : r.tables) {
    ir::Data locator{microsoft_locator(table), string(24, 0), 4, true, true};
    word(locator, 0, 1); // COL_SIG_REV1
    word(locator, 4, table.offset);
    relative(locator, 12, microsoft_descriptor(r.type));
    relative(locator, 16, name);
    relative(locator, 20, locator.name);
    module.data.push_back(std::move(locator));
  }
}

void emit_microsoft_type(Context &ctx, ir::Module &module, Ty type,
                         ir::Data &info, bool eval) {
  // Use the same symbol in a constant initializer and the final image.
  // Constant evaluation reads the canonical name through a bounded pointer.
  ir::Data object{microsoft_descriptor(type), string(16, 0), 8, true, eval};
  if (eval) {
    object.bytes.resize(24);
    object.fixups = info.fixups;
  } else {
    object.bytes += msvc_type_name(ctx, type);
    object.bytes += '\0';
    if (object.bytes.size() < 24)
      object.bytes.resize(24);
    if (ctx.opt.windows_sdk)
      object.fixups.push_back({0, "??_7type_info@@6B@"});
    else if (info.fixups.front().offset == 0)
      object.fixups.push_back(info.fixups.front());
  }
  // The private descriptor still carries the canonical name and base
  // list. Refer to the public object from its first word for evaluation
  // and classes that use the private virtual-base layout.
  if (info.fixups.front().offset == 0)
    info.fixups.erase(info.fixups.begin());
  info.fixups.push_back({0, object.name});
  module.data.push_back(std::move(object));
}

int microsoft_typeid(Lower &code, int table) {
  auto &b = code.b;
  auto local = [&] {
    int info = b.emit(ir::Load, ir::Ptr, {code.offset(table, -16)});
    return b.emit(ir::Load, ir::Ptr, {info});
  };
  if (code.eval)
    return local();
  int locator = b.emit(ir::Load, ir::Ptr, {code.offset(table, -8)});
  int slot = b.alloc(8, 8);
  int regular = b.label(), fallback = b.label(), done = b.label();
  b.branch(code.cast(locator, ir::Ptr, ir::Bool), regular, fallback);
  b.mark(regular);
  // The locator belongs to the provider's image, which may be a DLL.
  auto rva = [&](int field) {
    int value = b.emit(ir::Load, ir::U32, {code.offset(locator, field)});
    return code.cast(value, ir::U32, ir::U64);
  };
  // These are distinct contributions to the image. Address arithmetic
  // must not give the descriptor the locator's subobject range.
  int address = code.cast(locator, ir::Ptr, ir::U64);
  int base = b.emit(ir::Sub, ir::U64, {address, rva(20)});
  int target = b.emit(ir::Add, ir::U64, {base, rva(12)});
  int object = code.cast(target, ir::U64, ir::Ptr);
  b.emit(ir::Store, ir::Void, {slot, object});
  b.jump(done);
  b.mark(fallback);
  b.emit(ir::Store, ir::Void, {slot, local()});
  b.jump(done);
  b.mark(done);
  return b.emit(ir::Load, ir::Ptr, {slot});
}

void microsoft_cast(Lower &code, int pointer, int receiver, int table, Ty from,
                    Ty to, int result, int done) {
  auto &b = code.b;
  int locator = b.emit(ir::Load, ir::Ptr, {code.offset(table, -8)});
  int regular = b.label(), fallback = b.label();
  b.branch(code.cast(locator, ir::Ptr, ir::Bool), regular, fallback);
  b.mark(regular);
  int adjusted;
  if (to) {
    // Use the nonthrowing pointer operation even for references. A failed
    // reference cast must throw through the caller's cfcpp runtime.
    int source =
        b.emit(ir::Addr, ir::Ptr, {}, 0, 0, microsoft_descriptor(from));
    int target = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, microsoft_descriptor(to));
    int zero = b.literal(0);
    int displacement = zero;
    if (pointer != receiver) {
      int base = code.cast(pointer, ir::Ptr, ir::U64);
      int address = code.cast(receiver, ir::Ptr, ir::U64);
      displacement = code.cast(b.emit(ir::Sub, ir::U64, {address, base}),
                               ir::U64, ir::I32);
    }
    adjusted = code.external("__RTDynamicCast", ir::Ptr,
                             {receiver, displacement, source, target, zero});
  } else {
    int displacement = b.emit(ir::Load, ir::U32, {code.offset(locator, 4)});
    int delta =
        b.emit(ir::Neg, ir::I64, {code.cast(displacement, ir::U32, ir::I64)});
    adjusted = b.emit(ir::Add, ir::Ptr, {receiver, delta});
  }
  b.emit(ir::Store, ir::Void, {result, adjusted});
  b.jump(done);
  b.mark(fallback);
}
} // namespace cf::front
