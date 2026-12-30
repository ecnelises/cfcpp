#include "front/match.hpp"
#include "front/msvc.hpp"
#include "front/reflection.hpp"
#include <algorithm>

namespace cf::front {
namespace {
bool constexpr_constructor(const Record &r) {
  if (r.has_constexpr_constructor_template)
    return true;
  for (auto f : r.methods)
    if (f->ctor) {
      if ((f->constant || f->defaulted_first() || f->is_deleted) &&
          !transfer_member(*f))
        return true;
    }
  if (r.default_form == DefaultConstructor::Implicit && !r.default_ctor.deleted)
    return true;
  for (auto base : r.inherited_bases)
    if (constexpr_constructor(*base->type->record))
      return true;
  return false;
}

// [basic.types.general], [temp.param] Both properties inspect the same
// class hierarchy. Structural types impose extra requirements on *all*
// subobjects, including inactive union variants and their access.
enum class TypeProperty { LiteralBefore26, Literal, Structural };
bool satisfies_property(Ty type, TypeProperty property) {
  while (type->array())
    type = type->elem;
  bool strict = property == TypeProperty::Structural;
  if (!type->object())
    return type->scalar() ||
           (strict ? type->k == K::Ref : type->ref() || type->k == K::Void);
  auto &record = *type->record;
  // Until C++26, constructors and destructors of a class with virtual
  // bases cannot be constexpr. Check nested classes in the same dialect.
  if (property == TypeProperty::LiteralBefore26 &&
      !record.virtual_bases.empty())
    return false;
  if (strict && record.lambda)
    return record.captureless;
  auto dtor = record.destructor.method;
  // A union's defaulted destructor can be deleted because of a
  // non-trivial variant, even when that variant has a constexpr
  // destructor. Its usability is checked separately at object creation.
  if (!record.complete ||
      (record.destructor.deleted && (strict || !record.is_union)) ||
      (dtor && !dtor->defaulted_first() && !dtor->constant))
    return false;
  bool usable_variant = record.fields.empty();
  for (auto field : record.fields) {
    if (strict && (field->access != Access::Public || field->mutable_field))
      return false;
    auto elem = field->type;
    while (elem->array())
      elem = elem->elem;
    bool valid = satisfies_property(elem, property);
    if (strict && !valid)
      return false;
    if (valid && !elem->is_volatile)
      usable_variant = true;
    else if (!record.is_union)
      return false;
  }
  if (record.lambda)
    return true;
  if (!usable_variant)
    return false;
  return record.aggregate() || constexpr_constructor(record);
}
} // namespace

bool literal_type(Ty type, int year) {
  return satisfies_property(type, year < 26 ? TypeProperty::LiteralBefore26
                                            : TypeProperty::Literal);
}

bool structural(Ty type) {
  return satisfies_property(type, TypeProperty::Structural);
}

namespace {
void check_address(Context &ctx, const string &symbol, Loc loc) {
  if (symbol.starts_with(".Lcf.meta.text."))
    fail(loc, "a template argument cannot designate reflection query text",
         "E.template.address");
  if (std::ranges::find(ctx.strings, symbol, &ir::Data::name) !=
      ctx.strings.end())
    fail(loc, "a template argument cannot designate a string literal",
         "E.template.address");
}

// [temp.type] Equal addresses need not designate the same object. Retain
// the selected variants in an object, and the path taken through any
// unions in the referent of a pointer or reference.
string variants(const vector<ir::UnionState> &states) {
  string key;
  for (auto &member : states)
    key += "_u" + to_string(member.offset) + "_" + hex_bytes(member.type) +
           "_" + to_string(member.index);
  return key;
}

string referent(const ir::Fixup &fix) {
  auto key = hex_bytes(fix.symbol) + "_" + to_string(fix.addend);
  if (fix.hi >= 0)
    key += "_r" + to_string(fix.lo) + "_" + to_string(fix.hi);
  if (!fix.erased_type.empty())
    key += "_v" + hex_bytes(fix.erased_type);
  return key + variants(fix.path);
}

auto variant_position(const ir::UnionState &member) {
  return std::pair{member.offset, string_view(member.type)};
}

// [temp.type] A structural value may contain reflections at any depth.
// The image must keep its VM handles for later evaluation. Replace them
// only in the key, with the semantic identity of each designated entity.
string object_key(Context &ctx, Ty type, const ir::Data &data, Loc loc) {
  if (!ctx.reflections || !type->object() || !consteval_only(type))
    return hex_bytes(data.bytes);
  string bytes = data.bytes, identities;
  auto visit = [&](auto &&self, Ty t, int at) -> void {
    if (t->k == K::Info) {
      uint64_t handle = 0;
      for (int i = t->size(); i--;) {
        auto &byte = bytes.at(at + i);
        handle = handle * 256 + uint8_t(byte);
        byte = 0;
      }
      const auto &value = ctx.reflections->get(handle, loc);
      identities += "_i" + to_string(at) + "_" + hex_bytes(value.key);
    } else if (t->array()) {
      for (int i = 0; i < t->count; ++i)
        self(self, t->elem, at + i * t->elem->size());
    } else if (t->object()) {
      const auto &r = *t->record;
      if (r.is_union) {
        auto key = std::pair{at, string_view(r.name)};
        auto it =
            std::ranges::lower_bound(data.active, key, {}, variant_position);
        if (it == data.active.end() || variant_position(*it) != key ||
            size_t(it->index) >= r.fields.size())
          return;
        auto member = r.fields[it->index];
        self(self, member->type, at + member->offset);
      } else {
        for (auto member : r.fields)
          self(self, member->type, at + member->offset);
      }
    }
  };
  visit(visit, type, 0);
  return hex_bytes(bytes) + identities;
}

TemplateValue parameter_object(Context &ctx, Expr value) {
  auto type = value->type->plain;
  auto loc = value->loc;
  if (!structural(type))
    fail(loc, "template parameter type '" + type->name + "' is not structural",
         "E.template.structural");

  // Evaluate once. Canonical target bytes and symbolic relocations form
  // the key. VM allocation addresses are never part of type identity.
  Variable temp{"template parameter", ctx.types.qualify(type, true), loc,
                Storage::Global};
  temp.constant = true;
  temp.inline_storage = true;
  temp.init = value;
  static_initialize(ctx, temp, true);
  return parameter_image(ctx, std::move(temp));
}
} // namespace

TemplateValue parameter_image(Context &ctx, Variable temp) {
  auto type = temp.type->plain;
  auto loc = temp.loc;
  auto &data = *temp.image;
  std::ranges::sort(data.active, {}, variant_position);
  std::ranges::sort(data.fixups, {}, &ir::Fixup::offset);
  string key = "obj" + object_key(ctx, type, data, loc) + variants(data.active);
  bool local = type->unit_local;
  for (auto &fix : data.fixups) {
    check_address(ctx, fix.symbol, loc);
    // The key contains symbolic relocations. A static object or function
    // in another unit can have exactly the same spelling.
    local |= std::ranges::any_of(ctx.variables,
                                 [&](const Variable &v) {
                                   return v.symbol == fix.symbol &&
                                          v.unit_local();
                                 }) ||
             std::ranges::any_of(ctx.functions, [&](const Function &f) {
               return f.local && f.symbol == fix.symbol;
             });
    key += "_p" + to_string(fix.offset) + "_" + referent(fix);
  }
  // A plain relocation lowers directly to a symbol. A subobject also
  // needs the bounds recorded by VM::materialize to survive substitution.
  if (type->ptr()) {
    if (data.fixups.empty())
      return {ctx.literal(loc, type, 0), "0"};
    auto &fix = data.fixups.front();
    key = "addr" + referent(fix);
    if (fix.hi < 0 && fix.path.empty() && fix.erased_type.empty()) {
      auto result = ctx.make(N::ConstantAddress, loc, type, {}, fix.symbol);
      result->bits = uint64_t(fix.addend);
      result->address_packing = uint8_t(fix.packing);
      return {result, std::move(key), local};
    }
  }
  auto &canonical = ctx.parameter_objects[type->name + "=" + key];
  if (!canonical) {
    if (local) {
      temp.is_static = data.local = true;
      temp.inline_storage = data.weak = false;
    }
    temp.symbol = data.name = "_ZTA" + hex_bytes(type->name) + "_" + key;
    if (!local && type->object() && ctx.opt.target.abi == Target::MSVC)
      if (auto name = msvc_parameter_object(ctx, type, data))
        temp.symbol = data.name = std::move(*name);
    canonical = &ctx.variables.emplace_back(std::move(temp));
    canonical->folded = nullptr;
  }
  auto use = ctx.use(canonical, loc);
  if (!type->object()) {
    use->type = type;
    use->lvalue = false;
  }
  return {use, std::move(key), local};
}
TemplateValue template_value(Context &ctx, Expr expr) {
  if (!expr->type)
    fail(expr->loc, "unresolved template argument", "E.template.argument");
  auto type = expr->type->plain;
  if (type->object() || type->member_function() || type->ptr())
    return parameter_object(ctx, expr);
  auto number = constant(ctx, expr);
  if (type->k == K::Info) {
    auto &r = reflections(ctx).get(number, expr->loc);
    return {ctx.literal(expr->loc, type, number), "reflect" + hex_bytes(r.key)};
  }
  return {ctx.literal(expr->loc, type, number), to_string(number)};
}

bool equivalent_values(Context &ctx, Expr left, Expr right) {
  if (left == right)
    return true;
  if (left->type && right->type && left->type->integral() &&
      right->type->integral())
    return constant(ctx, left) == constant(ctx, right);
  return template_value(ctx, left).key == template_value(ctx, right).key;
}
} // namespace cf::front
