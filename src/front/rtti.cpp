#include "front/dispatch.hpp"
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
// A private descriptor starts with a type_info object, the dynamic extent
// and a list of unique public subobjects. Compare names by contents so
// translation units do not depend on pointer identity or linker coalescing.
void emit_find(Context &ctx, ir::Module &module, bool eval) {
  Lower code(ctx, module, eval);
  auto &b = code.b;
  code.out.name = ".Lcf.rtti.find";
  code.out.local = true;
  code.out.constant = true;
  code.out.params = {ir::Ptr, ir::Ptr, ir::Ptr};
  code.out.result = ir::Ptr;
  int type = b.emit(ir::Arg, ir::Ptr, {}, 0);
  int top = b.emit(ir::Arg, ir::Ptr, {}, 1);
  int name = b.emit(ir::Arg, ir::Ptr, {}, 2);
  int slot = b.alloc(8, 8), position = b.alloc(8, 8);
  b.emit(ir::Store, ir::Void, {slot, code.offset(type, 24)});
  int test = b.label(), start = b.label(), compare = b.label(),
      match = b.label(), step = b.label();
  int next = b.label(), hit = b.label(), miss = b.label();
  b.jump(test);
  b.mark(test);
  int entry = b.emit(ir::Load, ir::Ptr, {slot});
  int key = b.emit(ir::Load, ir::Ptr, {entry});
  b.branch(code.cast(key, ir::Ptr, ir::Bool), start, miss);
  b.mark(start);
  b.emit(ir::Store, ir::Void, {position, b.literal(0, ir::I64)});
  b.jump(compare);
  b.mark(compare);
  int i = b.emit(ir::Load, ir::I64, {position});
  int ca = b.emit(ir::Load, ir::U8, {b.emit(ir::Add, ir::Ptr, {key, i})});
  int cb = b.emit(ir::Load, ir::U8, {b.emit(ir::Add, ir::Ptr, {name, i})});
  b.branch(b.emit(ir::Eq, ir::Bool, {ca, cb}), match, next);
  b.mark(match);
  b.branch(code.cast(ca, ir::U8, ir::Bool), step, hit);
  b.mark(step);
  b.emit(ir::Store, ir::Void,
         {position, b.emit(ir::Add, ir::I64, {i, b.literal(1, ir::I64)})});
  b.jump(compare);
  b.mark(next);
  b.emit(ir::Store, ir::Void, {slot, code.offset(entry, 16)});
  b.jump(test);
  b.mark(hit);
  int delta = b.emit(ir::Load, ir::I64, {code.offset(entry, 8)});
  b.emit(ir::Ret, ir::Void, {b.emit(ir::Add, ir::Ptr, {top, delta})});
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
    auto name = ".Lcf.typename." + hex_bytes(type->name);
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
    d.bytes.resize(24);
    if (t->object())
      for (int i = 0; i < 8; ++i)
        d.bytes[16 + i] = char(uint64_t(t->size()) >> (8 * i));
    auto add = [&](Ty base, int64_t delta) {
      int pos = int(d.bytes.size());
      d.fixups.push_back({pos, name_of(base), 0});
      d.bytes.resize(pos + 16);
      for (int i = 0; i < 8; ++i)
        d.bytes[pos + 8 + i] = char(uint64_t(delta) >> (8 * i));
    };
    add(t, 0);
    if (t->object())
      for (auto &r : ctx.records) {
        if (&r == t->record || !r.complete)
          continue;
        int delta = t->record->offset_to(&r);
        if (delta >= 0)
          add(r.type, delta);
      }
    d.bytes.resize(d.bytes.size() + 8);
    module.data.push_back(std::move(d));
  }
  if (std::ranges::any_of(ctx.nodes, [](auto &e) {
        return (e.kind == N::Cast && e.text == "dynamic" &&
                e.children.size() > 1) ||
               (e.kind == N::Handler && e.var);
      }))
    emit_find(ctx, module, eval);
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
  int table =
      b.emit(ir::Load, ir::Ptr, {packed(pointer, source_type->align())});
  if (!eval && !ctx.opt.source_run && DispatchLayout{ctx}.microsoft &&
      (ctx.opt.windows_sdk || e->children.size() == 1)) {
    Ty to = e->children.size() == 1 ? nullptr : ref ? e->type : e->type->elem;
    microsoft_cast(*this, pointer, table, source_type, to, result, done);
  }
  int top = virtual_address(pointer, table);
  int adjusted = top;
  if (e->children.size() > 1) {
    int info = b.emit(ir::Load, ir::Ptr,
                      {offset(table, DispatchLayout{ctx}.header() + 16)});
    adjusted =
        external(".Lcf.rtti.find", ir::Ptr, {info, top, place(e->arg(1))});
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
