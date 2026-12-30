#include "front/ast.hpp"
#include <algorithm>
#include <climits>

namespace cf::front {
bool Type::incomplete() const {
  if (k == K::Record)
    return !record->complete;
  if (array())
    return count == 0 || elem->incomplete();
  return k == K::Void || k == K::Auto || k == K::Deduced || k == K::Fn;
}
int Type::size() const {
  if (object())
    return record->size;
  if (ref())
    return elem->size();
  // [basic.types.general] Completing a class also completes an array
  // of known bound of that class. A structural type interned before
  // completion has no cached layout. Recheck the implementation bound
  // before using the newly known stride, including for nested arrays.
  if (array() && count && !bytes) {
    auto total = int64_t(count) * elem->size();
    if (total > INT_MAX / 2) {
      auto base = elem;
      while (base->array())
        base = base->elem;
      fail(base->record ? base->record->loc : Loc{}, "invalid array bound",
           "E.type.array");
    }
    return int(total);
  }
  return bytes;
}
int Type::align() const {
  if (object())
    return record->align;
  if (ref() || array())
    return elem->align();
  return alignment;
}
int Type::rank() const {
  if (k == K::Enum)
    return elem->rank();
  if (k == K::Bool)
    return 1;
  if (k == K::Long || k == K::ULong)
    return 5;
  if (k == K::LLong || k == K::ULLong)
    return 6;
  // [conv.rank] A format shared by multiple standard types has the
  // rank of double. Extended types take precedence only at equal rank.
  if (extended_real())
    return k == K::Float32 ? 7 : 8;
  if (real())
    return int(k) - int(K::Float) + 7;
  if (integral())
    return size() == 1 ? 2 : size() == 2 ? 3 : 4;
  return 0;
}
ir::Type Type::ir_type() const {
  using enum K;
  switch (k) {
  case Void:
  case Auto:
    return ir::Void;
  case Bool:
    return ir::Bool;
  case Char:
  case WChar:
    return elem->ir_type();
  case SChar:
    return ir::I8;
  case Char8:
  case UChar:
    return ir::U8;
  case Short:
    return ir::I16;
  case Char16:
  case UShort:
    return ir::U16;
  case Int:
    return ir::I32;
  case UInt:
  case Char32:
    return ir::U32;
  case Long:
    return bytes == 4 ? ir::I32 : ir::I64;
  case ULong:
    return bytes == 4 ? ir::U32 : ir::U64;
  case LLong:
    return ir::I64;
  case ULLong:
  case Info:
    return ir::U64;
  case Float:
  case Float32:
    return ir::F32;
  case Double:
  case Float64:
  case LongDouble:
    return ir::F64;
  case Member:
    return member_function() ? ir::Ptr : ms_member ? ir::I32 : ir::I64;
  case Enum:
    return elem->ir_type();
  default:
    return ir::Ptr;
  }
}
Ty TypeSystem::add(Type type) {
  if ((type.elem && type.elem->unit_local) ||
      (type.member() && type.record->type->unit_local) ||
      std::ranges::any_of(type.params, &Type::unit_local))
    type.unit_local = true;
  auto &t = pool.emplace_back(std::move(type));
  if (!t.plain)
    t.plain = &t;
  return &t;
}
TypeSystem::TypeSystem(Target t) : target(t) {
  auto make = [&](K k, string name, int n) {
    auto type = add({k, name, n, std::max(n, 1)});
    builtins[name] = basic[int(k)] = type;
    return type;
  };
  using enum K;
  make(Void, "void", 0);
  make(Bool, "bool", 1);
  make(SChar, "signed char", 1);
  make(UChar, "unsigned char", 1);
  make(Char, "char", 1)->elem = (*this)[t.unsigned_char() ? UChar : SChar];
  make(Char8, "char8_t", 1);
  make(Char16, "char16_t", 2);
  make(Char32, "char32_t", 4);
  make(Short, "short", 2);
  make(UShort, "unsigned short", 2);
  make(Int, "int", 4);
  make(UInt, "unsigned int", 4);
  make(WChar, "wchar_t", t.wchar_size())->elem =
      (*this)[t.wchar_size() == 2  ? UShort
              : t.unsigned_wchar() ? UInt
                                   : Int];
  make(Long, "long", t.long_size());
  make(ULong, "unsigned long", t.long_size());
  make(LLong, "long long", 8);
  make(ULLong, "unsigned long long", 8);
  if (t.windows_x64()) {
    builtins["__int8"] = builtins["_int8"] = (*this)[Char];
    builtins["__int16"] = builtins["_int16"] = (*this)[Short];
    builtins["__int32"] = builtins["_int32"] = (*this)[Int];
    builtins["__int64"] = builtins["_int64"] = (*this)[LLong];
  }
  make(Float, "float", 4);
  make(Double, "double", 8);
  make(LongDouble, "long double", t.long_double_size());
  make(Float32, "__cf_float32", 4);
  make(Float64, "__cf_float64", 8);
  make(Null, "decltype(nullptr)", 8);
  make(Auto, "auto", 0);
  basic[int(Info)] = add({Info, "std::meta::info", 8, 8});
  decltype_auto = add({K::Auto, "decltype(auto)"});
}
bool consteval_only(Ty t) {
  // Follow pointer, reference and member edges too. A class can point
  // back to itself, even through its own function signatures.
  std::unordered_set<Ty> visited;
  auto visit = [&](auto &&walk, Ty type) -> bool {
    if (!type)
      return false;
    type = type->plain;
    if (type->k == K::Info)
      return true;
    if (type->array() || type->ref() || type->ptr())
      return walk(walk, type->elem);
    if (type->member())
      return walk(walk, type->record->type) || walk(walk, type->elem);
    if (type->k == K::Fn) {
      if (walk(walk, type->elem))
        return true;
      for (auto p : type->params)
        if (walk(walk, p))
          return true;
    } else if (type->object() && visited.insert(type).second) {
      for (auto f : type->record->fields)
        if (walk(walk, f->type))
          return true;
    }
    return false;
  };
  return visit(visit, t);
}
Ty TypeSystem::intern(Type t) {
  string key = to_string(int(t.k)) + ":" + to_string(uintptr_t(t.elem)) + ":" +
               to_string(t.count) + ":" + to_string(t.variadic) + ":" +
               to_string(uintptr_t(t.plain)) + ":" + to_string(t.is_const) +
               to_string(t.is_volatile) + to_string(t.is_unaligned);
  if (t.member())
    key += ":" + to_string(uintptr_t(t.record));
  if (t.k == K::Fn)
    key += ":" + to_string(t.function_const) + to_string(t.function_volatile) +
           to_string(t.no_throw) + to_string(t.vector_call) + ":" +
           to_string(int(t.function_ref));
  for (auto p : t.params)
    key += ":" + to_string(uintptr_t(p));
  auto &slot = structural[key];
  if (!slot)
    slot = add(std::move(t));
  return slot;
}
Ty TypeSystem::qualify(Ty type, bool c, bool v, bool unaligned) {
  if (type->ref() || type->k == K::Fn)
    return type;
  c |= type->is_const;
  v |= type->is_volatile;
  unaligned |= type->is_unaligned;
  if (c == type->is_const && v == type->is_volatile &&
      unaligned == type->is_unaligned)
    return type;
  Type t = *type->plain;
  t.is_const = c;
  t.is_volatile = v;
  t.is_unaligned = unaligned;
  if (t.array())
    t.elem = qualify(t.elem, c, v, unaligned);
  t.name += (c ? " const" : string()) + (v ? " volatile" : string()) +
            (unaligned ? " __unaligned" : string());
  return intern(std::move(t));
}
// [dcl.fct] Qualified function types are valid for a pointer to member,
// but cannot form an ordinary pointer or reference. Use the same checks
// in a parsed declarator and during substitution of a dependent type-id.
Result<Ty> TypeSystem::indirect(Ty t, K kind, const Loc &loc) {
  if (t->qualified_function())
    return failure("pointer or reference to a qualified function type",
                   "E.type.function", loc);
  if (kind == K::Ptr) {
    if (t->ref())
      return failure("pointer to reference", "E.type.reference", loc);
    return ptr(t);
  }
  if (t->k == K::Void)
    return failure("reference to void", "E.type.reference", loc);
  return ref(t, kind == K::RRef);
}

Ty TypeSystem::ptr(Ty t) {
  Type result{K::Ptr, t->name + "*", 8, 8};
  result.elem = t;
  return intern(std::move(result));
}
namespace {
// A bare offset cannot record which union member to select during
// constant evaluation. Keep the general representation in that case.
bool needs_member_selector(const Record *owner) {
  for (auto field : owner->fields)
    if (field->anonymous_union ||
        ((field->is_base || field->anonymous_struct) &&
         needs_member_selector(field->type->record)))
      return true;
  return owner->is_union;
}
} // namespace

Ty TypeSystem::member(Record *owner, Ty t) {
  Type result{K::Member, t->name + " " + owner->name + "::*",
              t->k == K::Fn ? 16 : 8, 8};
  result.elem = t;
  result.record = owner;
  if (target.abi != Target::MSVC || !owner->complete || owner->polymorphic() ||
      !owner->virtual_bases.empty())
    return intern(std::move(result));
  if (t->k == K::Fn) {
    // A single chain has no this adjustment. A class derived from a
    // multiple-inheritance class still needs the adjustment field.
    result.ms_member = true;
    auto base = owner;
    while (base->bases.size() == 1)
      base = base->bases.front()->type->record;
    if (base->bases.empty())
      result.bytes = 8;
  } else if (!needs_member_selector(owner)) {
    result.ms_member = true;
    result.bytes = result.alignment = 4;
  }
  return intern(std::move(result));
}
Ty TypeSystem::signature(Ty function, bool c, bool v, K ref, bool no_throw) {
  if (c == function->function_const && v == function->function_volatile &&
      ref == function->function_ref && no_throw == function->no_throw)
    return function;
  if (function->function_const || function->function_volatile ||
      function->function_ref != K::Void || function->no_throw)
    function = this->function(function->elem, function->params,
                              function->variadic, function->vector_call);
  Type result = *function;
  result.plain = nullptr;
  result.function_const = c;
  result.function_volatile = v;
  result.function_ref = ref;
  result.no_throw = no_throw;
  if (c)
    result.name += " const";
  if (v)
    result.name += " volatile";
  if (ref != K::Void)
    result.name += ref == K::Ref ? " &" : " &&";
  if (no_throw)
    result.name += " noexcept";
  return intern(std::move(result));
}
Ty TypeSystem::ref(Ty t, bool rv) {
  if (t->ref()) {
    rv &= t->k == K::RRef;
    t = t->elem;
  }
  Type result{rv ? K::RRef : K::Ref, t->name + (rv ? "&&" : "&"), 8, 8};
  result.elem = t;
  return intern(std::move(result));
}
Ty TypeSystem::array(Ty t, int n, Loc loc) {
  // Qualifying the element or qualifying the whole array gives the
  // same array type. Preserve that identity through aliases and deduction.
  if (t->is_const || t->is_volatile || t->is_unaligned)
    return qualify(array(t->plain, n, loc), t->is_const, t->is_volatile,
                   t->is_unaligned);
  // [dcl.array] A class element may be incomplete when forming the
  // type. An inner array must still specify its bound. Object definitions
  // and operations requiring a layout check completeness separately.
  if (t->ref() || t->k == K::Void || t->k == K::Fn || t->k == K::Deduced ||
      (t->array() && !t->count))
    fail(loc, "invalid array element type '" + t->name + "'", "E.type.array");
  int stride = t->incomplete() ? 0 : t->size();
  if (n < 0 || int64_t(n) * stride > INT_MAX / 2)
    fail(loc, "invalid array bound", "E.type.array");
  Type result{K::Array, t->name + "[" + (n ? to_string(n) : "") + "]",
              n * stride, t->align()};
  result.elem = t;
  result.count = n;
  return intern(std::move(result));
}
Ty TypeSystem::function(Ty ret, const Types &params, bool var,
                        bool vector_call) {
  string name = ret->name + (vector_call ? " __vectorcall (" : " (");
  for (size_t i = 0; i < params.size(); ++i) {
    if (i)
      name += ", ";
    name += params[i]->name;
  }
  if (var)
    name += params.empty() ? "..." : ", ...";
  Type result{K::Fn, name + ")"};
  result.elem = ret;
  result.params = params;
  result.variadic = var;
  result.vector_call = vector_call;
  return intern(std::move(result));
}
Ty TypeSystem::decay(Ty t) {
  if (t->ref())
    t = t->elem;
  if (t->array())
    return ptr(t->elem);
  if (t->k == K::Fn)
    return ptr(t);
  return t->plain;
}
Ty TypeSystem::promote(Expr e) {
  // [conv.prom] The value set of an integral bit-field can be smaller
  // than the value set of its declared type.
  if (auto field = e->bit_field(); field && e->type->integral()) {
    int bits = field->value_bits();
    if (bits < 32 || (bits == 32 && ir::sign(e->type->ir_type())))
      return (*this)[K::Int];
    if (bits == 32)
      return (*this)[K::UInt];
  }
  return promote(e->type);
}
Ty TypeSystem::promote(Ty t) {
  t = t->plain;
  if (t->k == K::Enum && !t->scoped)
    t = t->elem;
  if (t->integral() && t->rank() < 4)
    return (*this)[K::Int];
  if (t->k == K::Char32)
    return (*this)[K::UInt];
  if (t->k == K::WChar)
    return t->elem;
  return t;
}
Ty TypeSystem::sized_integer(const string &name) const {
  if (target.windows_x64() &&
      (name.starts_with("__int") || name.starts_with("_int"))) {
    if (auto it = builtins.find(name); it != builtins.end())
      return it->second;
  }
  return nullptr;
}
Ty TypeSystem::unsigned_of(Ty t) {
  switch (t->k) {
  case K::Char:
  case K::SChar:
    return (*this)[K::UChar];
  case K::Short:
    return (*this)[K::UShort];
  case K::Int:
    return (*this)[K::UInt];
  case K::Long:
    return (*this)[K::ULong];
  case K::LLong:
    return (*this)[K::ULLong];
  default:
    return t;
  }
}
Ty TypeSystem::common(Ty a, Ty b) {
  a = promote(a);
  b = promote(b);
  if (a->rank() < b->rank() || (a->rank() == b->rank() && b->extended_real()))
    std::swap(a, b);
  if (a == b || a->real())
    return a;
  if (!ir::sign(a->ir_type()) || ir::sign(b->ir_type()) ||
      a->size() > b->size())
    return a;
  return unsigned_of(a);
}
Ty TypeSystem::integer(const Integer &n, const Loc &loc) {
  using enum K;
  if (n.width) {
    auto k = n.width == 8    ? Char
             : n.width == 16 ? Short
             : n.width == 32 ? Int
                             : LLong;
    return n.unsign ? unsigned_of((*this)[k]) : (*this)[k];
  }
  constexpr K options[] = {Int, UInt, Long, ULong, LLong, ULLong};
  if (n.length == 3) {
    Ty t = n.unsign ? size_type() : diff_type();
    if (!n.unsign && n.value > INT64_MAX) {
      if (n.base == 10)
        fail(loc, "value exceeds signed size type");
      return size_type();
    }
    return t;
  }
  for (int i = 2 * n.length; i < 6; ++i) {
    if (n.unsign ? !(i & 1) : n.base == 10 && (i & 1))
      continue;
    auto t = (*this)[options[i]];
    auto bits = t->size() * 8 - ir::sign(t->ir_type());
    if (bits == 64 || n.value < (uint64_t(1) << bits))
      return t;
  }
  fail(loc, "integer constant is outside the range of its type");
}
} // namespace cf::front
