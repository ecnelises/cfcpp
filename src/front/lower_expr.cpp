#include "front/calling.hpp"
#include "front/dispatch.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include "front/msvc_rtti.hpp"
#include "front/string_builtin.hpp"
#include "front/union.hpp"
#include "ir/choices.hpp"
#include <algorithm>
#include <bit>
#include <map>

namespace cf::front {
namespace {
// [expr.context] Only these built-in operations cause a discarded
// volatile glvalue to be read. Calls and assignments are excluded.
bool volatile_operand(Expr e) {
  switch (e->kind) {
  case N::Name:
  case N::Field:
  case N::Deref:
  case N::MemberAccess:
    return true;
  case N::Conditional:
    return volatile_operand(e->arg(1)) && volatile_operand(e->arg(2));
  case N::Binary:
    return e->text == "," && volatile_operand(e->arg(1));
  default:
    return false;
  }
}
} // namespace
bool discarded_read(Expr e) {
  return (e->lvalue || e->xvalue) && e->type->is_volatile &&
         volatile_operand(e);
}
bool transfer_byte(Ty type) {
  // [basic.indet] char8_t and unrelated enums can have the same CFIR
  // representation without the language's byte transfer permissions.
  return type->k == K::UChar ||
         (type->k == K::Char && type->elem->k == K::UChar) ||
         (type->k == K::Enum && type->plain->name == "std::byte" &&
          type->ir_type() == ir::U8);
}
void Lower::discard(Expr e) {
  if ((e->lvalue || e->xvalue) && !discarded_read(e))
    place(e);
  else
    value(e);
}
ir::Op unary_operation(string_view op) {
  if (op == "-")
    return ir::Neg;
  if (op == "~")
    return ir::Not;
  if (op == "clz" || op == "clz.nonzero" || op == "clz.sign")
    return ir::Clz;
  if (op == "ctz" || op == "ctz.nonzero")
    return ir::Ctz;
  if (op == "popcount")
    return ir::Popcount;
  if (op == "sqrt")
    return ir::Sqrt;
  fail("unsupported unary operation '" + string(op) + "'");
}
ir::Op operation(const string &op) {
  static const Map<ir::Op> codes = {
      {"+", ir::Add},  {"-", ir::Sub},    {"*", ir::Mul},   {"/", ir::Div},
      {"%", ir::Mod},  {"&", ir::BitAnd}, {"|", ir::BitOr}, {"^", ir::BitXor},
      {"<<", ir::Shl}, {">>", ir::Shr},   {"==", ir::Eq},   {"!=", ir::Ne},
      {"<", ir::Lt},   {"<=", ir::Le},    {">", ir::Gt},    {">=", ir::Ge}};
  if (!codes.contains(op))
    fail("unsupported binary operation '" + op + "'");
  return codes.at(op);
}
int Lower::load(int p, Ty t, Variable *bits) {
  if (bits) {
    if (auto it = selected_bits.find(p); it != selected_bits.end())
      return access_bits(p, t, it->second, std::nullopt);
    return load_bits(p, t, bits);
  }
  if (t->aggregate() || t->member_function() || t->k == K::Fn)
    return p;
  int id = b.emit(ir::Load, t->ir_type(), {p});
  out.code.back().vol = t->is_volatile;
  out.code.back().byte_transfer = checked && transfer_byte(t);
  return id;
}
void Lower::store(int p, int v, Ty t, Variable *bits) {
  if (bits) {
    if (auto it = selected_bits.find(p); it != selected_bits.end()) {
      access_bits(p, t, it->second, v);
      return;
    }
    return store_bits(p, v, t, bits);
  }
  if (t->aggregate() || t->member_function()) {
    if (empty_class(t))
      return;
    b.emit(ir::Copy, ir::Void, {p, v}, t->size());
    return;
  }
  b.emit(ir::Store, ir::Void, {p, v});
  out.code.back().vol = t->is_volatile;
}
int Lower::cast(int v, ir::Type from, ir::Type to) {
  if (from == to)
    return v;
  if (to == ir::Void)
    return 0;
  return b.emit(ir::Cast, to, {v});
}
int Lower::offset(int p, int64_t n) {
  if (!n)
    return p;
  return b.emit(ir::Add, ir::Ptr, {p, b.literal(n, ir::I64)});
}
int Lower::packed(int p, int alignment) {
  if (!checked || !alignment || alignment >= 8)
    return p;
  return b.emit(ir::Packed, ir::Ptr, {p}, alignment);
}
int Lower::field_address(int p, const Variable *field) {
  auto address = offset(p, field->offset);
  if (checked)
    address = packed(address, access_packing(*field));
  return address;
}
int Lower::allocate(Ty type, int alignment) {
  if (type->incomplete() || type->size() <= 0)
    fail(b.loc, "cannot allocate '" + type->name + "'", "E.lower");
  int p = b.alloc(type->size(), std::max(type->align(), alignment));
  if (eval && type->object())
    out.code.back().symbol = describe_type(module, type);
  return p;
}
int Lower::base_conversion(Expr e, int address) {
  bool pointer = e->type->ptr();
  Ty src = pointer ? e->arg()->type->elem : e->arg()->type;
  Ty dst = pointer ? e->type->elem : e->type;
  int delta = int(e->bits);
  if ((checked || ctx.opt.source_run) &&
      (delta < 0 ||
       (!delta && dst->record->offset_to(src->record, false) >= 0 &&
        src->record != dst->record))) {
    b.loc = e->loc;
    if (!eval)
      return external("__cf_adjust_base", ir::Ptr,
                      {address, b.literal(delta, ir::I64),
                       b.literal(dst->size(), ir::U64)});
    return external(
        "__cf_downcast$" + similar_type_id(dst), ir::Ptr,
        {address, b.literal(-delta, ir::U64), b.literal(pointer, ir::Bool)});
  }
  // A zero-sized base can occupy the end of its enclosing object.
  // Validate the derived object before adjusting the address.
  if (eval && src->record != dst->record)
    external(pointer ? "__cf_base_pointer" : "__cf_bind_reference", ir::Void,
             {address});
  auto result =
      pointer ? adjust_pointer(address, delta, src->record, dst->record)
              : subobject_address(address, src->record, delta, dst->record);
  return src->record == dst->record ? result : base_bounds(result, dst);
}
int Lower::variable(Variable *v) {
  if (v->binding)
    return place(v->binding);
  if (checked && !jump_slots.empty())
    if (auto it = jump_slots.find(v); it != jump_slots.end())
      return b.emit(ir::Load, ir::Ptr, {it->second});
  if (auto it = locals.find(v); it != locals.end())
    return it->second;
  bool global = v->storage == Storage::Global;
  bool unknown_ref = eval && !source && !global && ctx.opt.dialect.year >= 23 &&
                     v->type->ref() && !v->image && !v->constant;
  if (global && !unknown_ref) {
    if (!eval && !v->thread_init.empty())
      external(v->thread_init, ir::Void, {});
    int p = b.emit(v->thread_storage ? ir::ThreadAddr : ir::Addr, ir::Ptr, {},
                   0, 0, v->symbol);
    if (v->type->ref())
      p = b.emit(ir::Load, ir::Ptr, {p});
    return p;
  }
  if (eval && v->init && (v->constant || v->folded)) {
    if (v->type->ref()) {
      auto start = temps.size();
      int p = place(v->init);
      locals[v] = p;
      // Reconstructing an enclosing constant reference must preserve
      // its lifetime-extended temporary across later full-expressions.
      extend(v->init, start);
      return p;
    }
    int p = allocate(v->type, v->alignment);
    locals[v] = p;
    init(p, v->type, v->init);
    if (checked)
      b.emit(ir::Freeze, ir::Void, {p});
    return p;
  }
  if (eval && !source &&
      (unknown_ref || v->storage == Storage::Local ||
       v->storage == Storage::Parameter)) {
    // [expr.const] Preserve the identity of an enclosing object without
    // making its value available. P2280 also gives each unknown reference
    // a stable, unspecified binding throughout this evaluation.
    bool self = v->name == "this" && v->type->ptr();
    if (unknown_ref ||
        (!v->type->ref() && (!self || ctx.opt.dialect.year >= 23))) {
      auto type = self || unknown_ref ? v->type->elem : v->type;
      if (!type->incomplete() && type->k != K::Fn && type->size() > 0) {
        int p = allocate(type);
        b.emit(ir::Freeze, ir::Void, {p});
        if (unknown_ref || self)
          external("__cf_unknown_binding", ir::Void, {p});
        else if (v->storage == Storage::Local ||
                 v->storage == Storage::Parameter)
          external("__cf_enclosing_local", ir::Void, {p});
        if (self) {
          auto slot = allocate(v->type);
          b.emit(ir::Store, ir::Void, {slot, p});
          b.emit(ir::Freeze, ir::Void, {slot});
          p = slot;
        }
        locals[v] = p;
        return p;
      }
      if (unknown_ref && type->array() && !type->count && type->elem &&
          !type->elem->incomplete() && type->elem->size() > 0) {
        int p = allocate(type->elem);
        b.emit(ir::Freeze, ir::Void, {p});
        external("__cf_unknown_bound", ir::Void, {p});
        locals[v] = p;
        return p;
      }
    }
  }
  fail(b.loc, "cannot access '" + v->name + "' outside its scope",
       eval ? "E.constexpr" : "E.lower");
}
void Lower::guard(int reason, Loc loc) {
  b.loc = std::move(loc);
  if (checked)
    b.emit(ir::Guard, ir::Void, {b.literal(0, ir::Bool)}, reason);
}
namespace {
// Keep the containing object's identity. Equal field declarations on
// distinct objects and identically named fields of nested objects do
// not imply a conflict. Only follow simple, side-effect-free paths.
Vars access_path(Expr n) {
  Vars path;
  while (n) {
    if (n->kind == N::Name) {
      if (n->var->binding) {
        n = n->var->binding;
        continue;
      }
      path.push_back(n->var);
      return path;
    }
    if (n->kind == N::Field)
      path.push_back(bit_group(n->var).first);
    else if (n->kind == N::Deref && n->text != "[]")
      path.push_back(nullptr);
    else if (n->kind != N::Cast ||
             (n->text != "base" && n->text != "reference"))
      return {};
    n = n->arg();
  }
  return {};
}
} // namespace
// Track direct scalar accesses on unconditionally evaluated operands. Short
// circuit and conditional branches have their own sequencing boundaries.
void Lower::check_sequencing(Expr a, Expr other, const Loc &loc) {
  if (!checked)
    return;
  std::map<Vars, bool> access;
  bool conflict = false;
  auto walk = [&](auto &&visit, Expr n, bool lhs, bool write) -> void {
    if (!n || conflict)
      return;
    if (n->kind == N::Name || n->kind == N::Field || n->kind == N::Deref) {
      if (n->type->scalar()) {
        auto path = access_path(n);
        if (!path.empty()) {
          bool effect = write || n->type->is_volatile;
          if (lhs)
            access[std::move(path)] |= effect;
          else if (auto it = access.find(path);
                   it != access.end() && (effect || it->second))
            conflict = true;
        }
      }
      if (n->kind == N::Name)
        return;
    }
    if (n->kind == N::Call || n->kind == N::Indirect || n->kind == N::Address ||
        n->kind == N::Conditional)
      return;
    if (n->kind == N::Binary && (n->text == "&&" || n->text == "||"))
      return;
    for (size_t i = 0; i < n->children.size(); ++i)
      visit(visit, n->arg(i), lhs,
            i == 0 && (n->kind == N::Update || n->kind == N::Assign));
  };
  walk(walk, a, true, false);
  walk(walk, other, false, false);
  if (conflict)
    guard(1, loc);
}
int Lower::place(Expr e) {
  if (bound.contains(e))
    return bound.at(e);
  b.loc = e->loc;
  if (auto owner = static_owner(e)) {
    // Construct directly into permanent storage, but keep the object
    // on the unwind list until the entire reference binding succeeds.
    int p = owner_address(*owner);
    init(p, owner->type, e);
    temps.push_back({p, owner->type, e});
    temps.back().static_object = owner;
    return p;
  }
  switch (e->kind) {
  case N::Name:
    if (!e->children.empty())
      discard(e->arg());
    return variable(e->var);
  case N::String:
    return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->text);
  case N::Function:
    if (!e->fn)
      fail(e->loc, "unresolved function address");
    if (e->fn->is_static && !e->children.empty())
      discard(e->arg());
    return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->fn->symbol);
  case N::MemberAccess:
    return member_place(e);
  case N::Field: {
    auto p = field_address(place(e->arg()), e->var);
    if (e->var->type->ref())
      return b.emit(ir::Load, ir::Ptr, {p});
    if (checked && e->var->owner && e->var->owner->is_union)
      return union_field(p, e->var);
    if (checked && e->type->size() > 0)
      p = b.emit(ir::Bounds, ir::Ptr, {p}, e->type->size());
    return p;
  }
  case N::Deref:
    return value(e->arg());
  case N::TypeId: {
    if (e->children.empty())
      return b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->text);
    auto address = place(e->arg());
    if (e->arg()->kind == N::Deref) {
      int valid = b.label(), invalid = b.label();
      b.branch(cast(address, ir::Ptr, ir::Bool), valid, invalid);
      b.mark(invalid);
      throw_standard("std::bad_typeid", e->loc);
      b.mark(valid);
    }
    auto r = e->arg()->type->record;
    address = subobject_address(address, r, r->tables.front().offset);
    int table =
        b.emit(ir::Load, ir::Ptr, {packed(address, e->arg()->type->align())});
    if (DispatchLayout{ctx}.microsoft)
      return microsoft_typeid(*this, table);
    return b.emit(ir::Load, ir::Ptr,
                  {offset(table, DispatchLayout{ctx}.header() + 16)});
  }
  case N::Cast:
    if (eval && e->text == "reinterpret")
      external("__cf_reinterpret_cast", ir::Void, {});
    if (e->text == "dynamic")
      return dynamic_conversion(e);
    if (e->text == "base")
      return base_conversion(e, place(e->arg()));
    return place(e->arg());
  case N::Assign: {
    int dest = 0, rhs = 0;
    if (e->text == "=") {
      rhs = value(e->arg(1));
      dest = place(e->arg());
      b.loc = e->loc;
      if (!e->type->object() || transfer_for(e->type, true, !e->arg(1)->lvalue,
                                             e->arg(1)->type->is_const)
                                    .trivial)
        activate_assignment(dest, e->arg());
    } else if (e->text == "operator=") {
      // Explicit call of the implicit assignment operator.
      dest = place(e->arg());
      rhs = value(e->arg(1));
    } else {
      // [expr.ass] Finish the right operand before evaluating the
      // destination. Bind its address once for the promoted read and
      // final store, even if the lvalue comes from a conversion function.
      auto op = e->arg(1);
      int right = value(op->arg(1));
      dest = place(e->arg());
      bound[e->arg()] = dest;
      int left = value(op->arg());
      bound.erase(e->arg());
      int result = binary_operation(op, left, right);
      rhs = cast(result, op->type->ir_type(), e->type->ir_type());
    }
    b.loc = e->loc;
    if (e->type->object())
      transfer(dest, rhs, e->type, true, !e->arg(1)->lvalue,
               e->arg(1)->type->is_const, false, e);
    else
      store(dest, rhs, e->type, e->arg()->bit_field());
    return dest;
  }
  case N::Update: {
    auto p = place(e->arg());
    auto t = e->type;
    auto old = load(p, t, e->arg()->bit_field());
    bool inc = e->text == "++";
    auto kind = t->ir_type();
    int changed;
    if (t->ptr())
      changed = offset(old, (inc ? 1 : -1) * t->elem->size());
    else {
      auto promoted = ctx.types.promote(e->arg())->ir_type();
      int v = cast(old, kind, promoted);
      int delta = b.literal(promoted == ir::F64   ? 0x3ff0000000000000ull
                            : promoted == ir::F32 ? 0x3f800000u
                                                  : 1,
                            promoted);
      b.loc = e->loc;
      changed = cast(b.emit(inc ? ir::Add : ir::Sub, promoted, {v, delta}),
                     promoted, kind);
    }
    store(p, changed, t, e->arg()->bit_field());
    return e->bits ? old : p;
  }
  case N::Await:
    return await_expression(e, true);
  case N::Conditional:
    // Accessing a member of a class prvalue materializes the result
    // object, even if the selected operand already has an address.
    return select(e, e->lvalue || e->xvalue || !e->type->indirect_value());
  case N::VarArgs:
    return variable_arguments(e);
  case N::Call:
  case N::Indirect:
    return call(e);
  case N::BitCast: {
    if (!e->bits)
      break;
    if (eval && e->text == "runtime")
      b.emit(ir::Guard, ir::Void, {b.literal(0, ir::Bool)}, 5);
    int src = place(e->arg());
    int dest = allocate(e->type);
    b.loc = e->loc;
    b.emit(ir::Copy, ir::Void, {dest, src}, e->type->size());
    temps.push_back({dest, e->type, e});
    return dest;
  }
  case N::Construct:
  case N::Init: {
    auto dest = allocate(e->type);
    init(dest, e->type, e);
    temps.push_back({dest, e->type, e});
    return dest;
  }
  case N::Binary:
    if (e->text == ",") {
      discard(e->arg());
      return place(e->arg(1));
    }
    break;
  default:
    break;
  }
  if (e->type && e->type->scalar()) {
    int p = allocate(e->type);
    auto v = value(e);
    store(p, v, e->type);
    temps.push_back({p, e->type, e});
    return p;
  }
  fail(e->loc, "expression has no storage", "E.lower");
}
int Lower::select(Expr e, bool address, int destination) {
  bool logical = e->kind == N::Binary;
  bool materialize = !address && e->type->indirect_value() && !destination;
  if (materialize)
    destination = allocate(e->type);
  ir::Type t = destination ? ir::Void : address ? ir::Ptr : e->type->ir_type();
  int result = t == ir::Void ? 0 : b.alloc(ir::size(t), ir::size(t));
  BitChoice fields;
  if (address && e->bit_field())
    fields.slot = b.alloc(4, 4);
  int yes = b.label(), no = b.label(), join = b.label();
  int c = value(e->arg());
  auto split = out.code.size();
  b.branch(c, yes, no);
  for (bool truth : {true, false}) {
    auto start = temps.size();
    b.mark(truth ? yes : no);
    int v = 0;
    if (logical && ((e->text == "&&") != truth))
      v = b.literal(truth, ir::Bool);
    else {
      auto arm = e->arg(logical || truth ? 1 : 2);
      if (arm->kind == N::Throw)
        throw_expression(arm);
      else if (destination)
        init(destination, e->type, arm);
      else {
        v = address ? place(arm) : value(arm);
        if (fields.slot && !b.ended())
          remember_bits(fields, v, arm->bit_field());
      }
    }
    if (result && !b.ended())
      b.emit(ir::Store, ir::Void, {result, v});
    // Temporaries in a selected arm must survive until the enclosing
    // full-expression ends. Null slots on the untaken path suppress
    // cleanup. Move slot initialization into the dominating block.
    if (b.ended())
      temps.resize(start);
    for (size_t i = start; i < temps.size(); ++i) {
      auto &life = temps[i];
      auto pos = out.code.size();
      int slot = b.alloc(8, 8);
      b.emit(ir::Store, ir::Void, {slot, b.literal(0, ir::Ptr)});
      std::rotate(out.code.begin() + split, out.code.begin() + pos,
                  out.code.end());
      split += out.code.size() - pos;
      int addr = life.conditional ? b.emit(ir::Load, ir::Ptr, {life.address})
                                  : life.address;
      b.emit(ir::Store, ir::Void, {slot, addr});
      life.address = slot;
      life.conditional = true;
    }
    b.jump(join);
  }
  b.mark(join);
  if (materialize)
    temps.push_back({destination, e->type, e});
  if (destination)
    return destination;
  if (result && eval && !address && transfer_byte(e->type))
    return external("__cf_constexpr_byte", t, {result});
  int id = result ? b.emit(ir::Load, t, {result}) : 0;
  if (id && checked && !address && transfer_byte(e->type))
    out.code.back().byte_transfer = true;
  if (fields.slot && !fields.choices.empty())
    selected_bits.emplace(id, std::move(fields));
  return id;
}
int Lower::binary(Expr e) {
  auto a = e->arg(), c = e->arg(1);
  auto &op = e->text;
  if (op == "&&" || op == "||")
    return select(e, false);
  if (op == ",") {
    discard(a);
    return value(c);
  }
  if (op != "<<" && op != ">>")
    check_sequencing(a, c, e->loc);
  int lhs = value(a), rhs = value(c);
  return binary_operation(e, lhs, rhs);
}
int Lower::binary_operation(Expr e, int lhs, int rhs) {
  auto a = e->arg(), c = e->arg(1);
  auto &op = e->text;
  b.loc = e->loc;
  if (a->type->member_function() && (op == "==" || op == "!="))
    return member_equal(lhs, rhs, a->type, op == "!=");
  if (a->type->member() && a->type->record->is_union &&
      (op == "==" || op == "!=")) {
    // [expr.eq] Two non-null data member pointers to the same union
    // compare equal even if they designate different members.
    return b.emit(operation(op), ir::Bool,
                  {cast(lhs, ir::I64, ir::Bool), cast(rhs, ir::I64, ir::Bool)});
  }
  if (a->type->member() && !a->type->ms_data_member() &&
      (op == "==" || op == "!=")) {
    auto mask = b.literal(displacement_mask, ir::I64);
    lhs = b.emit(ir::BitAnd, ir::I64, {lhs, mask});
    rhs = b.emit(ir::BitAnd, ir::I64, {rhs, mask});
  }
  if (op == "<=>") {
    // Materialize each operand once. The three comparisons are mutually
    // exclusive. When all are false the operands are unordered.
    auto cmp = [&](ir::Op operation) {
      return cast(b.emit(operation, ir::Bool, {lhs, rhs}), ir::Bool, ir::I32);
    };
    int less = cmp(ir::Lt), greater = cmp(ir::Gt);
    int result = b.emit(ir::Sub, ir::I32, {greater, less});
    if (!a->type->real())
      return result;
    int ordered = b.emit(ir::BitOr, ir::I32, {less, greater});
    ordered = b.emit(ir::BitOr, ir::I32, {ordered, cmp(ir::Eq)});
    int unordered = b.emit(ir::Sub, ir::I32, {b.literal(1), ordered});
    return b.emit(
        ir::Add, ir::I32,
        {result, b.emit(ir::Mul, ir::I32, {unordered, b.literal(2)})});
  }
  if (a->type->ptr() && (op == "+" || op == "-")) {
    auto scale = a->type->elem->size();
    if (c->type->ptr()) {
      int bytes = checked ? b.emit(ir::Distance, ir::I64, {lhs, rhs})
                          : b.emit(ir::Sub, ir::I64,
                                   {cast(lhs, ir::Ptr, ir::I64),
                                    cast(rhs, ir::Ptr, ir::I64)});
      return scale == 1
                 ? bytes
                 : b.emit(ir::Div, ir::I64, {bytes, b.literal(scale, ir::I64)});
    }
    if (scale != 1)
      rhs = b.emit(ir::Mul, ir::I64, {rhs, b.literal(scale, ir::I64)});
    if (op == "-")
      rhs = b.emit(ir::Neg, ir::I64, {rhs});
    return b.emit(ir::Add, ir::Ptr, {lhs, rhs});
  }
  return b.emit(operation(op), e->type->ir_type(), {lhs, rhs});
}
int Lower::external(const string &symbol, ir::Type t, vector<int> args) {
  return b.emit(ir::Call, t, std::move(args), 0, 0, symbol);
}
unsigned Lower::call_arguments(Expr e, Ty signature, size_t first,
                               vector<int> &args, bool indirect,
                               int *receiver) {
  // The argument list of an assignment written in operator notation runs
  // right to left. Keep the lowered arguments in their original ABI slots.
  // their own sequencing, and list-initialization can impose lexical order.
  size_t count = e->children.size() - first;
  auto plan = checked && !eval && count >= 2 &&
                      (e->kind == N::Call || e->kind == N::Indirect)
                  ? ctx.opt.choice_plan
                  : nullptr;
  if (plan && e->fn && unqualified(e->fn->name).starts_with("operator"))
    plan = nullptr;
  string_view reason;
  if (plan) {
    if (count > AnalysisOptions::max_arguments)
      reason = "argument-count";
    else if (signature->variadic || signature->params.size() != count)
      reason = "variadic";
    else if (!std::ranges::all_of(signature->params, [](Ty t) {
               return t->scalar() && !t->indirect_value();
             }))
      reason = "parameter-type";
  }
  bool observe = plan && reason.empty();
  size_t start = out.code.size(), initial_temps = temps.size();
  vector<ir::ArgumentRegion> regions;
  CallingConvention abi{module.target, signature->vector_call};
  vector<size_t> pending;
  const bool reverse = e->assignment_syntax && count == 2;
  for (size_t step = 0; step < count; ++step) {
    size_t i = first + (reverse ? count - 1 - step : step);
    auto arg = e->arg(i);
    if (observe)
      regions.push_back({arg->loc, out.code.size() - start});
    auto formal = i - first < signature->params.size()
                      ? signature->params[i - first]
                      : nullptr;
    if (!formal && arg->type->indirect_value())
      formal = arg->type;
    if (formal && formal->indirect_value()) {
      auto pt = abi.parameter(formal);
      int copy = allocate(
          formal, module.target.windows_x64() && pt == ir::Ptr ? 16 : 0);
      if (checked && indirect && ctx.opt.dialect.year >= 26)
        external("__cf_indeterminate", ir::Void,
                 {copy, args.front(), b.literal(args.size() - 1)});
      else if (checked && e->fn && i - first < e->fn->params.size() &&
               e->fn->params[i - first]->indeterminate)
        external("__cf_indeterminate", ir::Void, {copy});
      init(copy, formal, arg);
      if (pt == ir::Ptr)
        args.push_back(copy);
      else if (empty_class(formal))
        args.push_back(b.literal(0, pt));
      else
        args.push_back(b.emit(ir::Load, pt, {copy}));
      if (abi.owns_parameter(formal) && needs_destruction(formal))
        pending.push_back(temps.size());
      temps.push_back({copy, formal});
    } else
      args.push_back(formal && formal->ref() ? bind_reference(arg)
                                             : value(arg));
  }
  if (reverse)
    std::swap(args[args.size() - 2], args.back());
  if (receiver)
    *receiver = place(e->arg());
  // The caller owns each completed parameter until the final argument
  // has been evaluated. On MS x64 the callee then destroys the objects.
  for (auto it = pending.rbegin(); it != pending.rend(); ++it)
    temps.erase(temps.begin() + *it);
  if (!plan)
    return 0;
  if (observe && initial_temps != temps.size())
    reason = "temporary-lifetime";
  auto name = e->fn ? e->fn->name : string("<indirect>");
  if (!reason.empty())
    return plan->exclude({std::move(name), e->loc, count, string(reason)});
  return plan->add(out, start, std::move(regions), std::move(name), e->loc);
}

string Lower::constructor_entry(const Function &f, bool as_base,
                                vector<int> &args) {
  if (f.owner->virtual_bases.empty())
    return f.symbol;
  if (!eval)
    if (auto index = CallingConvention{module.target}.vbase_flag(f)) {
      args.insert(args.begin() + *index, b.literal(!as_base, ir::I32));
      return f.symbol;
    }
  return as_base ? f.symbol + ".base" : f.symbol;
}

int Lower::call(Expr e, int destination, vector<int> *arguments, bool as_base) {
  bool indirect = e->kind == N::Indirect;
  bool member = indirect && e->arg()->kind == N::MemberAccess &&
                e->arg()->type->k == K::Fn;
  Ty signature = member     ? e->arg()->type
                 : indirect ? e->arg()->type->elem
                            : e->fn->type(ctx.types);
  Ty ret = signature->elem;
  bool constructor = e->kind == N::Construct;
  bool has_object = member || (!indirect && e->fn->implicit_object());
  CallingConvention abi{module.target, signature->vector_call};
  auto result = abi.result(ret, has_object, constructor);
  bool materialize = ret->indirect_value() && !destination;
  vector<int> args;
  size_t first = 0;
  int receiver = 0;
  vector<int> assigned;
  if (e->assignment_syntax) {
    // Evaluate a member's receiver after the parameter is initialized,
    // while the caller still owns the parameter during exception cleanup.
    call_arguments(e, signature, size_t(has_object), assigned, false,
                   has_object ? &receiver : nullptr);
  }
  if (member) {
    auto [code, self] = member_callee(e->arg());
    args.push_back(code);
    receiver = self;
    ++first;
  } else if (indirect) {
    args.push_back(value(e->arg()));
    ++first;
  }
  if (ret->indirect_value()) {
    if (!destination)
      destination = allocate(ret);
    if (result.hidden && !result.after_this)
      args.push_back(destination);
  }
  if (member)
    args.push_back(receiver);
  else if (constructor)
    args.push_back(destination);
  else if (!indirect && e->fn->implicit_object()) {
    int self = e->assignment_syntax ? receiver : place(e->arg());
    bool dispatch = e->fn->is_virtual && !e->bits;
    // A virtual call follows the actual shared base. A qualified call
    // goes straight to the ABI entry with its nominal this adjustment.
    if (dispatch)
      self = subobject_address(self, e->fn->owner, e->fn->vslot.offset);
    else if (!eval)
      self = offset(self, e->fn->vslot.offset);
    if (dispatch) {
      int table =
          b.emit(ir::Load, ir::Ptr, {packed(self, e->fn->owner->align)});
      DispatchLayout layout{ctx};
      int entry = offset(table, layout.function(e->fn->vslot.index));
      int code = b.emit(ir::Load, ir::Ptr, {entry});
      if (layout.caller_adjusts(eval, e->fn->dtor)) {
        int delta =
            b.emit(ir::Load, ir::I64,
                   {offset(table, layout.adjustment(e->fn->vslot.index))});
        self = virtual_address(self, table, delta);
      }
      args.insert(args.begin(), code);
      indirect = true;
    }
    args.push_back(self);
    ++first;
  }
  if (result.after_this)
    args.push_back(destination);
  size_t fixed = signature->params.size() + args.size() - indirect;
  unsigned excluded = 0;
  if (e->assignment_syntax)
    args.insert(args.end(), assigned.begin(), assigned.end());
  else if (inherited_call && inherited_call->expression == e)
    args.insert(args.end(), inherited_call->arguments.begin(),
                inherited_call->arguments.end());
  else
    excluded = call_arguments(e, signature, first, args, indirect);
  // A matching placement delete must reuse the converted arguments if
  // initialization fails, without evaluating the placement list again.
  if (arguments)
    *arguments = args;
  b.loc = e->loc;
  auto symbol = indirect ? string{} : e->fn->symbol;
  // Installed Microsoft headers declare these as ordinary C functions.
  // Recognize the exact signatures after overload resolution and argument
  // conversion. In particular, don't intercept a GNU __cpuid overload or
  // a function defined in this translation unit.
  if (!indirect && ctx.opt.ms_extensions && ctx.opt.target.windows_x64() &&
      e->fn->c_link && !e->fn->defined && !e->fn->owner &&
      !signature->variadic && !signature->vector_call) {
    auto &ty = ctx.types;
    auto &params = signature->params;
    if (auto op = windows_atomic(symbol, ret, params, args))
      return *op;
    if (!eval)
      if (auto op = windows_vector(symbol, ret, params, args)) {
        if (materialize)
          temps.push_back({destination, ret, e});
        return *op;
      }
    if (symbol == "__fastfail" && ret == ty[K::Void] && params.size() == 1 &&
        params.front() == ty[K::UInt])
      return b.emit(ir::Trap, ir::Void, std::move(args));
    if (ret == ty[K::ULLong] && ((symbol == "__rdtsc" && params.empty()) ||
                                 (symbol == "__rdtscp" && params.size() == 1 &&
                                  params[0] == ty.ptr(ty[K::UInt]))))
      return b.emit(ir::X86Timestamp, ir::U64, std::move(args));
    if (ret == ty[K::Void] &&
        ((symbol == "__cpuid" && params.size() == 2) ||
         (symbol == "__cpuidex" && params.size() == 3 &&
          params[2] == ty[K::Int])) &&
        params[0] == ty.ptr(ty[K::Int]) && params[1] == ty[K::Int]) {
      if (args.size() == 2)
        args.push_back(b.literal(0));
      return b.emit(ir::X86Cpuid, ir::Void, std::move(args));
    }
  }
  if (constructor) {
    auto size = args.size();
    symbol = constructor_entry(*e->fn, as_base, args);
    fixed += args.size() - size;
  }
  if (direct_callees && !indirect)
    direct_callees->push_back(e->fn);
  auto id =
      b.emit(indirect ? ir::Indirect : ir::Call, result.type, std::move(args),
             0, signature->variadic ? int(fixed + 1) : 0, symbol);
  out.code.back().vector_call = abi.convention(signature, has_object);
  out.code.back().excluded_call = excluded;
  if (signature->variadic)
    for (size_t i = first + signature->params.size(); i < e->children.size();
         ++i)
      out.code.back().variadic_types.push_back(e->arg(i)->type->plain->name);
  if (ctx.exceptions && (!e->fn || (!e->fn->no_throw && (e->fn->can_propagate ||
                                                         e->fn->is_virtual))))
    check_exception();
  // The register for an empty class contains no value bits. Its
  // destination may share storage with a live no_unique_address sibling.
  if (ret->indirect_value() && !result.hidden && !empty_class(ret))
    b.emit(ir::Store, ir::Void, {destination, id});
  if (materialize)
    temps.push_back({destination, ret, e});
  return ret->indirect_value() || constructor ? destination : id;
}
// Use the target character width and ordinary loads even in constant
// evaluation. This preserves pointer provenance, object bounds and the
// distinction between a counted range and a null-terminated string.
int Lower::string_operation(Expr e) {
  using B = StringBuiltin;
  auto op = string_builtin(e->text);
  bool length = op->operation == B::Length;
  bool find = op->operation == B::Find;
  int first = value(e->arg());
  int second = length ? 0 : value(e->arg(1));
  int limit = op->bounded ? value(e->arg(2)) : 0;
  b.loc = e->loc;
  // Narrow comparisons use unsigned bytes, including on signed-char
  // targets. Wide comparisons use the target's wchar_t ordering.
  auto unit = op->unit == B::Wide ? ctx.types[K::WChar]->ir_type() : ir::U8;
  if (find)
    second = cast(second, e->arg(1)->type->ir_type(), unit);
  auto result = e->type->ir_type();
  int index = b.alloc(8, 8);
  int answer = length ? index : b.alloc(ir::size(result), ir::size(result));
  b.emit(ir::Store, ir::Void, {index, b.literal(0, ir::U64)});
  if (!length)
    b.emit(ir::Store, ir::Void, {answer, b.literal(0, result)});

  int loop = b.label(), done = b.label();
  b.mark(loop);
  int count = b.emit(ir::Load, ir::U64, {index});
  if (op->bounded) {
    int read = b.label();
    b.branch(b.emit(ir::Eq, ir::Bool, {count, limit}), done, read);
    b.mark(read);
  }
  int bytes = cast(count, ir::U64, ir::I64);
  if (ir::size(unit) != 1)
    bytes =
        b.emit(ir::Mul, ir::I64, {bytes, b.literal(ir::size(unit), ir::I64)});
  int address = b.emit(ir::Add, ir::Ptr, {first, bytes});
  int x = b.emit(ir::Load, unit, {address});
  if (!length) {
    int hit = b.label(), skip = b.label();
    int y = find ? second
                 : b.emit(ir::Load, unit,
                          {b.emit(ir::Add, ir::Ptr, {second, bytes})});
    b.branch(b.emit(find ? ir::Eq : ir::Ne, ir::Bool, {x, y}), hit, skip);
    b.mark(hit);
    if (find) {
      b.emit(ir::Store, ir::Void, {answer, address});
    } else {
      // Only the sign is specified. Avoid subtracting wide code units
      // whose difference might not fit the return type.
      int less = cast(b.emit(ir::Lt, ir::Bool, {x, y}), ir::Bool, ir::I32);
      int twice = b.emit(ir::Add, ir::I32, {less, less});
      int sign = b.emit(ir::Sub, ir::I32, {b.literal(1), twice});
      b.emit(ir::Store, ir::Void, {answer, sign});
    }
    b.jump(done);
    b.mark(skip);
  }
  // strchr can match the terminator itself, so test it after the match.
  if (op->terminated) {
    int next = b.label();
    b.branch(b.emit(ir::Eq, ir::Bool, {x, b.literal(0, unit)}), done, next);
    b.mark(next);
  }
  int advanced = b.emit(ir::Add, ir::U64, {count, b.literal(1, ir::U64)});
  b.emit(ir::Store, ir::Void, {index, advanced});
  b.jump(loop);
  b.mark(done);
  return b.emit(ir::Load, result, {answer});
}
int Lower::value(Expr e) {
  poll(ctx.opt.cancel, eval ? "constexpr" : "lower");
  b.loc = e->loc;
  if (e->kind == N::Name && !initializer_objects.empty()) {
    if (auto it = initializer_objects.find(e->var);
        it != initializer_objects.end())
      return it->second;
  }
  // A nested function can read a constant from the enclosing block
  // without odr-using it. There is no stack slot in this function.
  // An identity use still goes through place() and needs a binding.
  if (e->kind == N::Name && e->var->folded &&
      (eval || e->var->storage == Storage::Enumerator ||
       // A non-odr-use of a usable constant does not need the object
       // provided by another translation unit under extern template.
       (e->var->storage == Storage::Global && e->var->constant &&
        ctx.variable_instances.contains(e->var->name)) ||
       (e->var->storage == Storage::Local && !e->var->binding &&
        !locals.contains(e->var)) ||
       (e->var->owner && e->var->storage == Storage::Global &&
        !e->var->inline_storage)) &&
      !e->type->is_volatile) {
    if (!e->children.empty())
      discard(e->arg());
    return value(e->var->folded);
  }
  if (e->lvalue || e->xvalue) {
    auto p = place(e);
    b.loc = e->loc;
    // [conv.lval] Converting a nullptr_t glvalue yields the null pointer
    // constant without reading the stored representation.
    if (e->type->k == K::Null)
      return b.literal(0, e->type->ir_type());
    return load(p, e->type, e->bit_field());
  }
  auto t = e->type ? e->type->ir_type() : ir::Void;
  switch (e->kind) {
  case N::Await:
    return await_expression(e, false);
  case N::MemberAddress:
    return member_value(e);
  case N::MemberRelation:
    return member_relation(e);
  case N::Literal:
    // [expr.type.conv] An empty conversion to void produces no value
    // and must not create a constant with a void result in the IR.
    if (e->type->k == K::Void)
      return 0;
    if (e->type->member_function())
      return member_value(e);
    return b.literal(e->bits, t);
  case N::Throw:
    throw_expression(e);
    return 0;
  case N::Atomic:
    return atomic_expression(e);
  case N::Breakpoint:
    return b.emit(ir::Breakpoint);
  case N::NonlocalJump: {
    int env = value(e->arg());
    if (e->children.size() == 1) {
      b.loc = e->loc;
      return b.emit(ir::SaveContext, ir::I32, {env});
    }
    int result = value(e->children[1]);
    b.loc = e->loc;
    return b.emit(ir::RestoreContext, ir::Void, {env, result});
  }
  case N::X86Timestamp: {
    vector<int> args;
    if (!e->children.empty())
      args.push_back(value(e->arg()));
    b.loc = e->loc;
    return b.emit(ir::X86Timestamp, ir::U64, std::move(args));
  }
  case N::X86Hint:
    return b.emit(ir::X86Hint, ir::Void, {}, e->bits);
  case N::X86Asm: {
    // The first children are the output places, in source order. Execute
    // the instructions before writing any register back to user memory.
    auto &outputs = e->text;
    vector<int> places;
    for (size_t i = 0; i < outputs.size(); ++i)
      places.push_back(place(e->arg(i)));
    int aux = 0, stamp = 0;
    if (outputs.find('c') != string::npos)
      aux = b.alloc(4, 4);
    for (size_t i = outputs.size(); i < e->children.size(); ++i) {
      auto instruction = e->arg(i);
      b.loc = instruction->loc;
      if (instruction->kind == N::X86Timestamp)
        stamp = aux ? b.emit(ir::X86Timestamp, ir::U64, {aux})
                    : b.emit(ir::X86Timestamp, ir::U64);
      else
        value(instruction);
    }
    for (size_t i = 0; i < outputs.size(); ++i) {
      // Each result is a 32-bit register write, zero-extended for a
      // 64-bit destination even when the destination is signed.
      int part;
      if (outputs[i] == 'c')
        part = b.emit(ir::Load, ir::U32, {aux});
      else {
        int bits = stamp;
        if (outputs[i] == 'd')
          bits = b.emit(ir::Shr, ir::U64, {stamp, b.literal(32, ir::U64)});
        part = cast(bits, ir::U64, ir::U32);
      }
      auto type = e->arg(i)->type;
      store(places[i], cast(part, ir::U32, type->ir_type()), type);
    }
    return 0;
  }
  case N::X86Cpuid: {
    int output = value(e->arg());
    int leaf = value(e->arg(1));
    int subleaf = value(e->arg(2));
    b.loc = e->loc;
    return b.emit(ir::X86Cpuid, ir::Void, {output, leaf, subleaf});
  }
  case N::Fenv: {
    if (e->children.empty())
      return b.emit(ir::FenvGet, ir::U64);
    int image = value(e->arg());
    b.loc = e->loc;
    return b.emit(ir::FenvSet, ir::Void, {image});
  }
  case N::BitCast:
    if (eval && transfer_byte(e->type))
      return external("__cf_constexpr_byte", t,
                      {place(e->bits ? e : e->arg())});
    if (e->bits)
      return load(place(e), e->type);
    if (checked && transfer_byte(e->type)) {
      // [bit.cast] The destination can preserve an unknown representation
      // even when an ordinary read of the source type would be invalid.
      if (e->arg()->lvalue || e->arg()->xvalue) {
        int address = place(e->arg());
        int id = load(address, e->type, e->arg()->bit_field());
        out.code.back().vol = e->arg()->type->is_volatile;
        return id;
      }
      if (transfer_byte(e->arg()->type))
        return value(e->arg());
    }
    return b.emit(ir::BitCast, t, {value(e->arg())});
  case N::ExceptionOp:
    return exception_operation(e);
  case N::StringOperation:
    return string_operation(e);
  case N::StringData: {
    int data = value(e->arg());
    int count = value(e->arg(1));
    Ty character = e->type->elem;
    // The checked representation uses all-zero bytes for the value of
    // charT() in the built-in character types. Other traits may differ.
    if ((!checked && !eval) || character->k < K::Char ||
        character->k > K::WChar)
      return data;
    b.loc = e->loc;
    return external("__cf_string_data", ir::Ptr,
                    {data, count, b.literal(character->size(), ir::U64)});
  }
  case N::IsConstant:
    return b.literal(eval, ir::Bool);
  case N::FrameAddress:
    return b.emit(ir::FrameAddress, ir::Ptr);
  case N::Name:
    if (e->var->folded)
      return value(e->var->folded);
    return load(variable(e->var), e->type);
  case N::Address: {
    int p = place(e->arg());
    auto type = e->arg()->type;
    // [conv.array], [expr.add] A row decays to a pointer into that
    // row. Taking the address of the row keeps the outer array bounds.
    if (checked && e->text == "decay" && type->array() && type->size() > 0)
      p = b.emit(ir::Bounds, ir::Ptr, {p}, type->size(), 1);
    return p;
  }
  case N::ConstantAddress:
    return packed(
        offset(b.emit(ir::Addr, ir::Ptr, {}, 0, 0, e->text), int64_t(e->bits)),
        e->address_packing);
  case N::Unary: {
    auto x = value(e->arg());
    b.loc = e->loc;
    if (e->text == "+")
      return x;
    if (e->text == "!")
      return b.emit(ir::Eq, ir::Bool, {x, b.literal(0, ir::Bool)});
    if (checked && (e->text == "clz.nonzero" || e->text == "ctz.nonzero"))
      b.emit(ir::Guard, ir::Void, {cast(x, t, ir::Bool)}, 9);
    if (e->text == "clz.sign") {
      // Complement a negative operand so the leading run is all zeros.
      int sign = b.emit(ir::Shr, t, {x, b.literal(8 * ir::size(t) - 1, t)});
      int mask = b.emit(ir::Neg, t, {sign});
      x = b.emit(ir::BitXor, t, {x, mask});
    }
    return b.emit(unary_operation(e->text), t, {x});
  }
  case N::Cast: {
    if (e->type->k == K::Void) {
      if (!eval && e->text == "ms-unreachable")
        b.emit(ir::Trap);
      else if (eval || e->text != "ms-assume")
        discard(e->arg());
      return 0;
    }
    if (eval && e->text == "reinterpret")
      external("__cf_reinterpret_cast", ir::Void, {});
    if (e->text == "dynamic")
      return dynamic_conversion(e);
    auto v = value(e->arg());
    b.loc = e->loc;
    if (eval && e->type->ptr() && e->arg()->type->ptr()) {
      auto src = e->arg()->type->elem;
      auto dst = e->type->elem;
      if (src->k == K::Void && dst->k != K::Void)
        return external("__cf_from_void$" + similar_type_id(dst), ir::Ptr, {v});
      if (ctx.opt.dialect.year >= 26 &&
          ((dst->k == K::Void && src->k != K::Void) ||
           loses_array_bound(src, dst)))
        return external("__cf_erase_type$" + similar_type_id(src), ir::Ptr,
                        {v});
    }
    if (e->text == "member-adjust")
      return member_adjust(v, e->arg()->type, e->type, int64_t(e->bits));
    if (e->text == "member-bool")
      return member_present(v, e->arg()->type);
    if (e->text == "base")
      return base_conversion(e, v);
    if (checked && t == ir::U8 && !transfer_byte(e->type) &&
        transfer_byte(e->arg()->type))
      return b.emit(ir::Cast, t, {v});
    return cast(v, e->arg()->type->ir_type(), t);
  }
  case N::Binary:
    return binary(e);
  case N::Conditional:
    return select(e, false);
  case N::Update:
    return place(e);
  case N::Construct:
  case N::Init:
    return place(e);
  case N::VarArgs:
    return variable_arguments(e);
  case N::Call:
  case N::Indirect:
    return call(e);
  case N::New:
    return new_expression(e);
  case N::Delete:
    return delete_expression(e);
  case N::Launder: {
    auto element = e->type->elem;
    int p = value(e->arg());
    if (!checked)
      return p;
    bool known = !element->incomplete();
    b.loc = e->loc;
    return external("__cf_launder$" + describe_type(module, element), ir::Ptr,
                    {p, b.literal(known ? element->size() : 0, ir::U64),
                     b.literal(known ? element->align() : 1, ir::U64)});
  }
  case N::StartLifetime: {
    if (e->text == "within") {
      auto p = e->arg();
      auto source = p->type->elem->plain;
      auto target = e->children.size() == 2 ? e->arg(1)->type->elem->plain
                                            : ctx.types[K::Void];
      auto object = source->k == K::Void ? target : source;
      uint64_t sz = object->incomplete() || object->k == K::Void
                        ? 1
                        : uint64_t(object->size());
      vector<int> args{value(p), b.literal(sz, ir::U64)};
      string operation = "__cf_within_lifetime$";
      if (source->k == K::Void && target->k != K::Void) {
        operation = "__cf_within_void$";
      } else if (source->object() && target->object() && source != target) {
        int down = target->record->offset_to(source->record, false);
        if (down >= 0) {
          operation = "__cf_within_derived$";
          args.push_back(b.literal(down, ir::U64));
        }
      }
      return external(operation + similar_type_id(target), ir::Bool,
                      std::move(args));
    }
    if (e->text == "as") {
      auto element = e->type->elem;
      int p = value(e->arg());
      int count = value(e->arg(1));
      int implicit = value(e->arg(2));
      int array = 0, immutable = 0;
      if (e->children.size() == 5) {
        array = value(e->arg(3));
        immutable = value(e->arg(4));
      }
      if (!checked)
        return p;
      vector<int> args{p,
                       count,
                       b.literal(element->size(), ir::U64),
                       b.literal(element->align(), ir::U64),
                       implicit,
                       b.literal(element->k == K::Bool, ir::Bool)};
      if (array) {
        args.push_back(array);
        args.push_back(immutable);
      }
      return external("__cf_start_lifetime_as$" +
                          describe_type(module, element),
                      ir::Ptr, std::move(args));
    }
    auto type = e->arg()->type;
    int p = place(e->arg());
    // [obj.lifetime] Starting the object does not write its storage.
    // The checked interpreter additionally records its active subobjects.
    if (checked)
      external("__cf_start_lifetime$" + hex_bytes(type->plain->name), ir::Void,
               {p, b.literal(type->size(), ir::U64),
                b.literal(type->align(), ir::U64),
                b.literal(type->array(), ir::Bool)});
    return 0;
  }
  case N::Trap:
    if (e->text == "constant-diagnostic" && eval)
      return external("__cf_constexpr_error", ir::Void, {value(e->arg())});
    if (e->text == "precondition") {
      int valid = value(e->arg());
      b.loc = e->loc;
      if (checked)
        b.emit(ir::Guard, ir::Void, {valid}, 3);
      else {
        int ok = b.label(), bad = b.label();
        b.branch(valid, ok, bad);
        b.mark(bad);
        b.emit(ir::Trap);
        b.mark(ok);
      }
      return 0;
    }
    b.emit(ir::Trap);
    return 0;
  default:
    fail(e->loc, "cannot lower expression '" + string(node_name(e->kind)) + "'",
         "E.lower");
  }
}
} // namespace cf::front
