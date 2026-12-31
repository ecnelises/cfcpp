#include "front/msvc_rtti.hpp"
#include "front/dispatch.hpp"
#include "front/lower.hpp"
#include "front/msvc.hpp"
#include "ir/msvc_rtti.hpp"
#include <algorithm>
#include <map>

namespace cf::front {
string microsoft_descriptor(Ty t) {
  return ".Lcf.ms.type." + dispatch_key(t->plain->name);
}

string microsoft_locator(const DispatchTable &table) {
  return table.symbol + ".locator";
}

int microsoft_cd_offset(const Record &r, const DispatchTable &table) {
  if (table.virtual_base)
    if (auto base = r.virtual_at(table.offset); base && base->vtordisp)
      return 4 + table.offset - base->offset;
  return 0;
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
  return ".Lcf.ms.hierarchy." + dispatch_key(r.name);
}

// PMD.mdisp is relative to the last shared subobject on the path.
// Using a slot and an inner offset as the identity also distinguishes
// different virtual bases that happen to start at the same address.
using BaseLocation = std::pair<int, int>;
struct Subobject {
  const Record *record;
  const Variable *shared;
  int offset, flags, descendants;

  BaseLocation location() const {
    return {shared ? shared->vbtable_index : 0, offset};
  }
};
} // namespace

void emit_microsoft_hierarchy(ir::Module &module, const Record &r) {
  // The base array is a preorder traversal, including the complete
  // object. Each entry covers itself followed by its descendants.
  constexpr int multiple = 1, virtual_inheritance = 2, ambiguous = 4;
  constexpr int hidden = 1, repeated = 2, private_edge = 4, private_path = 8,
                virtual_edge = 16, has_hierarchy = 64;
  vector<Subobject> bases;
  std::unordered_map<const Record *, std::map<BaseLocation, bool>> paths;
  int attributes = 0;
  auto visit = [&](auto &&self, const Record &part, const Variable *shared,
                   int delta, int flags) -> void {
    auto start = bases.size();
    bases.push_back({&part, shared, delta, flags, 0});
    auto &visible = paths[&part][bases.back().location()];
    visible = visible || !(flags & hidden);
    if (part.bases.size() > 1)
      attributes |= multiple;
    for (auto edge : part.bases) {
      int next = flags & (hidden | private_path);
      if (edge->access != Access::Public)
        next |= hidden | private_edge | private_path;
      auto parent = edge->type->record;
      if (edge->is_virtual_base)
        self(self, *parent, r.virtual_base(parent), 0, next | virtual_edge);
      else
        self(self, *parent, shared, delta + edge->offset, next);
    }
    bases[start].descendants = int(bases.size() - start - 1);
  };
  visit(visit, r, nullptr, 0, 0);
  // The CRT distinguishes virtual from non-virtual multiple inheritance.
  // A single chain uses the simple walk even when it has a vbptr.
  if ((attributes & multiple) && !r.virtual_bases.empty())
    attributes |= virtual_inheritance;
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
    word(descriptor, 12, base.shared ? base.shared->link_offset : -1);
    if (base.shared)
      word(descriptor, 16, 4 * base.shared->vbtable_index);
    // A repeated path to one shared base leaves it unambiguous. A
    // private edge keeps its own marker even when there is another
    // public path from the complete object to that subobject.
    auto &locations = paths.at(base.record);
    if (locations.size() > 1) {
      base.flags |= repeated;
      attributes |= ambiguous;
    }
    if (locations.at(base.location()))
      base.flags &= ~(hidden | private_path);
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
    word(locator, 8, microsoft_cd_offset(r, table));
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
      object.fixups.push_back({0, ir::msvc::type_info_table});
    else if (info.fixups.front().offset == 0)
      object.fixups.push_back(info.fixups.front());
  }
  // The private descriptor still carries the canonical name and base
  // list. Its first word points to the public object for evaluation and
  // cfcpp's construction tables.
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
    // COL.cdOffset points back from this vfptr to a signed vtordisp.
    // A secondary vfptr can be well past the start of the virtual base.
    int cd = b.emit(ir::Load, ir::U32, {code.offset(locator, 8)});
    int adjust = b.label(), fixed = b.label();
    b.branch(code.cast(cd, ir::U32, ir::Bool), adjust, fixed);
    b.mark(adjust);
    int offset = code.cast(cd, ir::U32, ir::I64);
    int back = b.emit(ir::Neg, ir::I64, {offset});
    int field = b.emit(ir::Add, ir::Ptr, {receiver, back});
    int value = b.emit(ir::Load, ir::I32, {code.packed(field, 1)});
    int correction =
        b.emit(ir::Neg, ir::I64, {code.cast(value, ir::I32, ir::I64)});
    int top = b.emit(ir::Add, ir::Ptr, {adjusted, correction});
    b.emit(ir::Store, ir::Void, {result, top});
    b.jump(done);
    b.mark(fixed);
  }
  b.emit(ir::Store, ir::Void, {result, adjusted});
  b.jump(done);
  b.mark(fallback);
}
} // namespace cf::front
