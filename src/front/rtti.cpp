#include "front/dispatch.hpp"
#include "front/exception_pointer.hpp"
#include "front/lower.hpp"
#include "front/msvc_rtti.hpp"
#include "front/parser.hpp"
#include <algorithm>
#include <map>

namespace cf::front {
string info_symbol(Ty t) { return ".Lcf.type." + hex_bytes(t->plain->name); }
Expr Parser::type_id_expression(Loc loc) {
  auto info = lookup_type("::std::type_info");
  if (!info || !info->object() || info->incomplete())
    diagnostic(loc, "include <typeinfo> before using typeid",
               "E.typeid.header");
  need("(");
  Expr operand = nullptr;
  Ty type = enclosed_type();
  if (type && type->qualified_function())
    diagnostic(loc, "typeid cannot name a cv- or ref-qualified function type",
               "E.typeid.function");
  if (!type) {
    ++unevaluated;
    operand = expression();
    --unevaluated;
    type = operand->type;
  }
  need(")");
  if (type && type->ref())
    type = type->elem;
  complete_class(type, loc);
  if (!type || (type->object() && type->incomplete()))
    diagnostic(loc, "typeid requires a complete class type",
               "E.typeid.incomplete");
  type = type->plain;
  type->needs_info = true;
  auto symbol = DispatchLayout{ctx}.microsoft ? microsoft_descriptor(type)
                                              : info_symbol(type);
  auto result = ctx.make(N::TypeId, loc, ty.qualify(info, true), {}, symbol);
  if (operand && (operand->lvalue || operand->xvalue) && type->object() &&
      type->record->polymorphic())
    result->children.push_back(operand);
  if (!result->children.empty() && operand->kind == N::Deref)
    ctx.exceptions = true;
  result->lvalue = true;
  return result;
}

Expr Parser::dynamic_conversion(Expr e, Ty target, Loc loc) {
  bool ref = target->ref();
  if (!ref && !target->ptr())
    diagnostic(loc, "dynamic_cast destination must be a pointer or reference",
               "E.cast.dynamic");
  if (!e->type || (!ref && !e->type->ptr()) ||
      (target->k == K::Ref && !e->lvalue))
    diagnostic(loc, "invalid dynamic_cast operand", "E.cast.dynamic");
  Ty dest = target->elem, from = ref ? e->type : e->type->elem;
  complete_class(from, loc);
  complete_class(dest, loc);
  bool to_void = !ref && dest->k == K::Void;
  if (!from->object() || from->incomplete() ||
      (!to_void && (!dest->object() || dest->incomplete())) ||
      (from->is_const && !dest->is_const) ||
      (from->is_volatile && !dest->is_volatile))
    diagnostic(loc, "invalid type or cv-qualification in dynamic_cast",
               "E.cast.dynamic");
  if (!to_void && from->record->offset_to(dest->record, false) != -1)
    return convert(e, target);
  if (!from->record->polymorphic())
    diagnostic(loc, "dynamic_cast source is not polymorphic",
               "E.cast.polymorphic");
  auto result = ctx.make(N::Cast, loc, ref ? dest : target, {e}, "dynamic");
  if (!to_void) {
    if (DispatchLayout{ctx}.microsoft && ctx.opt.windows_sdk)
      dest->plain->needs_info = true;
    Quoted q;
    q.bytes = dest->plain->name;
    result->children.push_back(ctx.string_node({Kind::String, "", loc}, q));
  }
  if (ref)
    ctx.exceptions = true;
  result->lvalue = target->k == K::Ref;
  result->xvalue = target->k == K::RRef;
  return result;
}

namespace {
// The two runtime tests in [expr.dynamic.cast] depend on the identity
// of the source subobject. A repeated base is not necessarily ambiguous
// when only one target is derived from that particular base.
struct ClassGraph {
  struct Part {
    Ty type;
    int delta;
    int64_t link;
    // Include inaccessible bases when counting derived objects. Two
    // paths to a shared base can differ in access.
    std::map<int, bool> bases;
  };
  vector<Part> parts;
  std::map<string, vector<int>> copies;
  std::unordered_map<const Record *, int> shared;

  int include(Ty type, int delta, int64_t link) {
    int id = int(parts.size());
    parts.push_back({type, delta, link, {}});
    parts[id].bases[id] = true;
    copies[type->name].push_back(id);
    if (!type->object())
      return id;
    for (auto edge : type->record->bases) {
      int sub;
      if (!edge->is_virtual_base)
        sub = include(edge->type, delta + edge->offset, link);
      else {
        auto base = edge->type->record;
        if (auto it = shared.find(base); it != shared.end())
          sub = it->second;
        else {
          // A constructor's virtual bases can be placed by an outer
          // class. Follow its actual links at run time, including for
          // non-virtual subobjects nested within a shared base.
          auto field = parts.front().type->record->virtual_base(base);
          // Keep the low word compatible with private base links.
          // The high word selects a Microsoft vbtable byte displacement.
          int64_t slot = int64_t(field->vbtable_index) * 4;
          int64_t location = (slot << 32) | (field->link_offset + 1);
          sub = include(edge->type, 0, location);
          shared.emplace(base, sub);
        }
      }
      for (auto [index, visible] : parts[sub].bases) {
        auto &path = parts[id].bases[index];
        path = path || (visible && edge->access == Access::Public);
      }
    }
    return id;
  }

  // Source zero gives the unambiguous public type list, also used by
  // exception handlers. A cross-cast needs a public path on both sides.
  vector<int> targets(int source) const {
    vector<int> result;
    auto &root = parts.front().bases;
    for (auto &[name, candidates] : copies) {
      if (root.at(source) && candidates.size() == 1 &&
          root.at(candidates.front())) {
        result.push_back(candidates.front());
        continue;
      }
      int unique = -1;
      for (auto i : candidates)
        if (parts[i].bases.contains(source)) {
          if (unique >= 0) {
            unique = -1;
            break;
          }
          unique = i;
        }
      if (unique >= 0 && parts[unique].bases.at(source))
        result.push_back(unique);
    }
    return result;
  }

  // Private type_info and extent, optional source index, then the public
  // list. Only emit alternate target lists for genuinely different casts.
  // Intra-descriptor offsets do not need separate linker relocations.
  template <class Name> void write(ir::Data &d, Name name_of) const {
    auto word = [&](int pos, int64_t value) {
      for (int i = 0; i < 8; ++i)
        d.bytes[pos + i] = char(uint64_t(value) >> (8 * i));
    };
    auto entry = [&](int index) {
      auto &part = parts[index];
      int pos = int(d.bytes.size());
      d.bytes.resize(pos + 24);
      d.fixups.push_back({pos, name_of(part.type), 0});
      word(pos + 8, part.delta);
      word(pos + 16, part.link);
    };
    auto list = [&](const vector<int> &indices) {
      for (auto index : indices)
        entry(index);
      d.bytes.resize(d.bytes.size() + 8);
    };
    d.bytes.resize(32);
    auto root = parts.front().type;
    if (root->object())
      word(16, root->size());
    auto common = targets(0);
    list(common);
    if (common.size() == parts.size() || !root->object() ||
        !root->record->polymorphic())
      return;
    std::map<vector<int>, int> positions;
    vector<std::pair<int, int>> index;
    for (int i = 1; i < int(parts.size()); ++i) {
      if (!parts[i].type->record->polymorphic())
        continue;
      auto alternatives = targets(i);
      if (alternatives == common)
        continue;
      auto [it, added] = positions.emplace(alternatives, int(d.bytes.size()));
      if (added)
        list(alternatives);
      index.emplace_back(i, it->second);
    }
    if (!index.empty()) {
      word(24, int(d.bytes.size()));
      for (auto [source, offset] : index) {
        entry(source);
        int pos = int(d.bytes.size());
        d.bytes.resize(pos + 8);
        word(pos, offset);
      }
      d.bytes.resize(d.bytes.size() + 8);
    }
  }
};

string type_key(Ty type) {
  return ".Lcf.typename." + hex_bytes(type->plain->name);
}

// An index entry additionally checks the physical source address
// to distinguish repeated bases.
int lookup(Lower &code, int entries, int name, int top, int miss,
           int source = 0) {
  auto &b = code.b;
  int slot = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, entries});
  int test = b.label(), start = b.label();
  int next = b.label(), hit = b.label();
  b.jump(test);
  b.mark(test);
  int entry = b.emit(ir::Load, ir::Ptr, {slot});
  int key = b.emit(ir::Load, ir::Ptr, {entry});
  b.branch(code.cast(key, ir::Ptr, ir::Bool), start, miss);
  b.mark(start);
  compare_type_keys(code, key, name, hit, next);
  b.mark(next);
  b.emit(ir::Store, ir::Void, {slot, code.offset(entry, source ? 32 : 24)});
  b.jump(test);
  b.mark(hit);
  if (!source) {
    // A null pointer conversion only asks whether the type matches.
    // Return a non-null witness without touching any object storage.
    int nonnull = b.label(), witness = b.label();
    b.branch(code.cast(top, ir::Ptr, ir::Bool), nonnull, witness);
    b.mark(witness);
    b.emit(ir::Ret, ir::Void, {entry});
    b.mark(nonnull);
  }
  int delta = b.emit(ir::Load, ir::I64, {code.offset(entry, 8)});
  int link = b.emit(ir::Load, ir::I64, {code.offset(entry, 16)});
  int base = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {base, top});
  int shared = b.label(), adjust = b.label();
  b.branch(code.cast(link, ir::I64, ir::Bool), shared, adjust);
  b.mark(shared);
  int displacement = b.emit(ir::Sub, ir::I64, {link, b.literal(1, ir::I64)});
  int slot_offset = 0;
  if (DispatchLayout{code.ctx}.microsoft) {
    slot_offset =
        b.emit(ir::Shr, ir::I64, {displacement, b.literal(32, ir::I64)});
    displacement =
        code.cast(code.cast(displacement, ir::I64, ir::U32), ir::U32, ir::I64);
  }
  int field = b.emit(ir::Add, ir::Ptr, {top, displacement});
  if (slot_offset) {
    int via_table = b.label(), direct = b.label();
    b.branch(code.cast(slot_offset, ir::I64, ir::Bool), via_table, direct);
    b.mark(via_table);
    b.emit(ir::Store, ir::Void,
           {base, code.vbtable_address(code.packed(field, 1), slot_offset)});
    b.jump(adjust);
    b.mark(direct);
  }
  b.emit(ir::Store, ir::Void, {base, b.emit(ir::Load, ir::Ptr, {field})});
  b.jump(adjust);
  b.mark(adjust);
  int origin = b.emit(ir::Load, ir::Ptr, {base});
  int address = b.emit(ir::Add, ir::Ptr, {origin, delta});
  if (!source)
    return address;
  int found = b.label();
  b.branch(b.emit(ir::Eq, ir::Bool, {address, source}), found, next);
  b.mark(found);
  return b.emit(ir::Load, ir::I64, {code.offset(entry, 24)});
}

void emit_find(Context &ctx, ir::Module &module, bool eval, bool cast) {
  Lower code(ctx, module, eval);
  auto &b = code.b;
  code.out.name = cast ? ".Lcf.rtti.cast" : ".Lcf.rtti.find";
  code.out.local = true;
  code.out.constant = true;
  code.out.params = {ir::Ptr, ir::Ptr, ir::Ptr};
  code.out.result = ir::Ptr;
  int type = b.emit(ir::Arg, ir::Ptr, {}, 0);
  int top = b.emit(ir::Arg, ir::Ptr, {}, 1);
  int name = b.emit(ir::Arg, ir::Ptr, {}, 2);
  int entries = code.offset(type, 32);
  if (cast) {
    code.out.params.push_back(ir::Ptr);
    code.out.params.push_back(ir::Ptr);
    int from = b.emit(ir::Arg, ir::Ptr, {}, 3);
    int source = b.emit(ir::Arg, ir::Ptr, {}, 4);
    int slot = b.alloc(8, 8);
    b.emit(ir::Store, ir::Void, {slot, entries});
    int index = b.emit(ir::Load, ir::I64, {code.offset(type, 24)});
    int select = b.label(), ready = b.label();
    b.branch(code.cast(index, ir::I64, ir::Bool), select, ready);
    b.mark(select);
    int start = b.emit(ir::Add, ir::Ptr, {type, index});
    int at = lookup(code, start, from, top, ready, source);
    b.emit(ir::Store, ir::Void, {slot, b.emit(ir::Add, ir::Ptr, {type, at})});
    b.jump(ready);
    b.mark(ready);
    entries = b.emit(ir::Load, ir::Ptr, {slot});
  }
  int miss = b.label();
  int result = lookup(code, entries, name, top, miss);
  b.emit(ir::Ret, ir::Void, {result});
  b.mark(miss);
  b.emit(ir::Ret, ir::Void, {b.literal(0, ir::Ptr)});
}
} // namespace
void emit_rtti(Context &ctx, ir::Module &module, bool eval) {
  std::map<string, Ty> entries;
  for (auto &t : ctx.types.pool)
    if (t.needs_info ||
        (t.object() && t.record->complete && t.record->polymorphic()))
      entries.emplace(t.plain->name, t.plain);
  // A throw and a handler can occur in separate translation units.
  // Publish profiles for the static types used on either side.
  bool cast = false, handler = false, pointer = false;
  std::unordered_set<Ty> profiles;
  for (auto &e : ctx.nodes) {
    cast |= e.kind == N::Cast && e.text == "dynamic" && e.children.size() > 1;
    Ty type = nullptr;
    if (e.kind == N::Handler && e.var) {
      handler = true;
      if (pointer_handler(e.var->type)) {
        pointer = true;
        type = e.var->type;
        if (type->ref())
          type = type->elem;
      }
    } else if (e.kind == N::Throw && !e.children.empty())
      type = e.arg()->type;
    if (!type || (!type->ptr() && !type->member() && type->k != K::Null))
      continue;
    type = type->plain;
    if (!profiles.insert(type).second)
      continue;
    entries.emplace(type->name, type);
    if (type->ptr() && type->elem->object()) {
      Ty pointee = type->elem->plain;
      entries.emplace(pointee->name, pointee);
    }
  }
  DispatchLayout layout{ctx};
  if (layout.microsoft && !eval) {
    // Non-polymorphic bases also need descriptors in a Microsoft
    // hierarchy. Traverse in declaration order for reproducible objects.
    std::unordered_set<const Record *> included;
    auto include = [&](auto &&self, const Record &r) -> void {
      if (!included.insert(&r).second)
        return;
      entries.emplace(r.name, r.type);
      for (auto edge : r.bases)
        self(self, *edge->type->record);
      emit_microsoft_hierarchy(module, r);
    };
    for (auto &r : ctx.records)
      if (r.complete && r.polymorphic() && r.virtual_bases.empty())
        include(include, r);
  }
  std::unordered_set<string> strings;
  auto name_of = [&](Ty type) {
    auto name = type_key(type);
    if (strings.insert(name).second)
      module.data.push_back({name, type->name + '\0', 1, true, true});
    return name;
  };
  for (auto &[name, t] : entries) {
    ir::Data d{info_symbol(t), string(16, 0), 8, true, true};
    if (ctx.names.contains("std::type_info")) {
      auto info = ctx.names.at("std::type_info");
      if (info->object() && info->record->polymorphic()) {
        auto &table = info->record->tables.front();
        d.fixups.push_back(
            {0, table.symbol, DispatchLayout{ctx}.address_point(table)});
      }
    }
    d.fixups.push_back({8, name_of(t), 0});
    if (layout.microsoft)
      emit_microsoft_type(ctx, module, t, d, eval);
    ClassGraph graph;
    graph.include(t, 0, 0);
    graph.write(d, name_of);
    if (profiles.contains(t))
      describe_pointer_exception(ctx, module, t, d, eval);
    module.data.push_back(std::move(d));
  }
  if (handler)
    emit_find(ctx, module, eval, false);
  if (pointer)
    emit_pointer_match(ctx, module, eval);
  if (cast)
    emit_find(ctx, module, eval, true);
}
int Lower::dynamic_conversion(Expr e) {
  bool ref = e->lvalue || e->xvalue;
  int pointer = ref ? place(e->arg()) : value(e->arg());
  int result = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {result, b.literal(0, ir::Ptr)});
  int check = b.label(), done = b.label();
  b.branch(cast(pointer, ir::Ptr, ir::Bool), check, done);
  b.mark(check);
  auto source_type = e->arg()->type;
  if (!ref)
    source_type = source_type->elem;
  auto r = source_type->record;
  int receiver = subobject_address(pointer, r, r->tables.front().offset);
  int table =
      b.emit(ir::Load, ir::Ptr, {packed(receiver, source_type->align())});
  if (!eval && !ctx.opt.source_run && DispatchLayout{ctx}.microsoft &&
      (ctx.opt.windows_sdk || e->children.size() == 1)) {
    Ty to = e->children.size() == 1 ? nullptr : ref ? e->type : e->type->elem;
    microsoft_cast(*this, pointer, receiver, table, source_type, to, result,
                   done);
  }
  int top = virtual_address(receiver, table);
  int adjusted = top;
  if (e->children.size() > 1) {
    int info = b.emit(ir::Load, ir::Ptr,
                      {offset(table, DispatchLayout{ctx}.header() + 16)});
    int from = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, type_key(source_type));
    int target = place(e->arg(1));
    adjusted =
        external(".Lcf.rtti.cast", ir::Ptr, {info, top, target, from, pointer});
    adjusted = dynamic_target(adjusted, ref ? e->type : e->type->elem);
  }
  b.emit(ir::Store, ir::Void, {result, adjusted});
  b.jump(done);
  b.mark(done);
  int address = b.emit(ir::Load, ir::Ptr, {result});
  if (ref) {
    int success = b.label(), error = b.label();
    b.branch(cast(address, ir::Ptr, ir::Bool), success, error);
    b.mark(error);
    throw_standard("std::bad_cast", e->loc);
    b.mark(success);
  }
  return address;
}
} // namespace cf::front
