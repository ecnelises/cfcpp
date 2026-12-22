#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [temp.param] Structural class values may only contain public,
// non-mutable structural subobjects (including array elements).
bool structural(Ty type) {
  if (type->array())
    return structural(type->elem);
  if (!type->object())
    return type->scalar() || type->k == K::Ref;
  auto &record = *type->record;
  if (record.lambda)
    return record.captureless;
  if (!record.complete || record.polymorphic() || record.destructor.deleted)
    return false;
  auto valid = [](Variable *field) {
    return field->access == Access::Public && !field->mutable_field &&
           structural(field->type);
  };
  return std::ranges::all_of(record.fields, valid) &&
         std::ranges::all_of(record.bases, valid);
}

void check_address(Context &ctx, const string &symbol, Loc loc) {
  if (std::ranges::find(ctx.strings, symbol, &ir::Data::name) !=
      ctx.strings.end())
    fail(loc, "a template argument cannot designate a string literal",
         "E.template.address");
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
  auto &data = *temp.image;
  string key = "obj" + hex_bytes(data.bytes);
  if (type->object() && type->record->is_union && value->var)
    key += "_" + hex_bytes(value->var->name);
  for (auto &fix : data.fixups) {
    check_address(ctx, fix.symbol, loc);
    key += "_" + to_string(fix.offset) + "_" + hex_bytes(fix.symbol) + "_" +
           to_string(fix.addend);
  }
  // A plain relocation lowers directly to a symbol. A subobject also
  // needs the bounds recorded by VM::materialize to survive substitution.
  if (type->ptr()) {
    if (data.fixups.empty())
      return {ctx.literal(loc, type, 0), "0"};
    auto &fix = data.fixups.front();
    key = "addr" + hex_bytes(fix.symbol) + "_" + to_string(fix.addend);
    if (fix.hi < 0) {
      auto result = ctx.make(N::ConstantAddress, loc, type, {}, fix.symbol);
      result->bits = uint64_t(fix.addend);
      return {result, std::move(key)};
    }
    key += "_" + to_string(fix.lo) + "_" + to_string(fix.hi);
  }
  auto &canonical = ctx.parameter_objects[type->name + "=" + key];
  if (!canonical) {
    temp.symbol = data.name = "_ZTA" + hex_bytes(type->name) + "_" + key;
    canonical = &ctx.variables.emplace_back(std::move(temp));
    canonical->folded = nullptr;
  }
  auto use = ctx.use(canonical, loc);
  if (!type->object()) {
    use->type = type;
    use->lvalue = false;
  }
  return {use, std::move(key)};
}
} // namespace

TemplateValue template_value(Context &ctx, Expr expr) {
  if (!expr->type)
    fail(expr->loc, "unresolved template argument", "E.template.argument");
  auto type = expr->type->plain;
  if (type->object() || type->member_function() || type->ptr())
    return parameter_object(ctx, expr);
  auto number = constant(ctx, expr);
  if (type->member() && type->record->is_union && expr->var)
    return {expr, "field" + hex_bytes(expr->var->name)};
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
