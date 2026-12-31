#include "front/parser.hpp"
#include "front/reflection.hpp"

namespace cf::front {
namespace {
bool requires_complete_trait(string_view name) {
  return name == "is_trivially_copyable_type" ||
         name == "is_standard_layout_type" || name == "is_empty_type" ||
         name == "is_polymorphic_type" || name == "is_abstract_type" ||
         name == "is_final_type" || name == "is_aggregate_type" ||
         name == "is_structural_type" ||
         name == "is_default_constructible_type" ||
         name == "is_copy_constructible_type" ||
         name == "is_move_constructible_type" ||
         name == "is_copy_assignable_type" ||
         name == "is_move_assignable_type" || name == "is_swappable_type" ||
         name == "is_destructible_type" ||
         name == "is_trivially_default_constructible_type" ||
         name == "is_trivially_copy_constructible_type" ||
         name == "is_trivially_move_constructible_type" ||
         name == "is_trivially_copy_assignable_type" ||
         name == "is_trivially_move_assignable_type" ||
         name == "is_trivially_destructible_type" ||
         name == "is_nothrow_default_constructible_type" ||
         name == "is_nothrow_copy_constructible_type" ||
         name == "is_nothrow_move_constructible_type" ||
         name == "is_nothrow_copy_assignable_type" ||
         name == "is_nothrow_move_assignable_type" ||
         name == "is_nothrow_swappable_type" ||
         name == "is_nothrow_destructible_type" ||
         name == "is_implicit_lifetime_type" ||
         name == "has_virtual_destructor" ||
         name == "has_unique_object_representations" || name == "tuple_size" ||
         name == "variant_size" || name == "tuple_element" ||
         name == "variant_alternative" || name == "is_assignable_type" ||
         name == "is_swappable_with_type" ||
         name == "is_trivially_assignable_type" ||
         name == "is_nothrow_assignable_type" ||
         name == "is_nothrow_swappable_with_type" ||
         name == "is_base_of_type" || name == "is_virtual_base_of_type" ||
         name == "is_layout_compatible_type" ||
         name == "is_pointer_interconvertible_base_of_type" ||
         name == "is_constructible_type" ||
         name == "is_trivially_constructible_type" ||
         name == "is_nothrow_constructible_type";
}
bool touches_staged(const EvaluationContext &evaluation, Ty type) {
  while (type && type->array())
    type = type->elem;
  return evaluation.staged(type);
}
} // namespace
// [meta.reflection.traits] Reuse the associated library specialization.
// Synthetic names bind the exact types, including local classes, without
// reparsing diagnostic spellings or performing lookup at the query site.
uint64_t ReflectionStore::trait(const EvaluationContext &evaluation,
                                string_view name, Operands args, Loc loc) {
  auto invalid = [&] {
    fail(loc, "invalid type arguments for std::meta::" + string(name),
         "E.reflect.exception");
  };
  if (name == "is_complete_type" || name == "is_enumerable_type") {
    if (args.size() != 1)
      invalid();
    auto &r = get(args[0], loc);
    if (r.represents_type() && evaluation.staged(r.type))
      return 0;
  }
  auto indexed = name == "tuple_element" || name == "variant_alternative";
  bool order = name == "type_order";
  string primary(name);
  string suffix = "_v";
  if (name.starts_with("is_") && name.ends_with("_type"))
    primary.resize(name.size() - 5);
  else if (!name.starts_with("has_") && !name.starts_with("reference_") &&
           name != "rank" && name != "tuple_size" && name != "variant_size" &&
           !order)
    suffix = "_t";
  string text = "::std::" + primary + suffix + "<";
  if (indexed) {
    if (args.size() != 2)
      invalid();
    text += to_string(args.front()) + "ULL,";
    args = args.subspan(1);
  }
  Parser p(ctx, {});
  p.template_depth = 1;
  bool needs_complete = requires_complete_trait(name);
  for (size_t i = 0; i < args.size(); ++i) {
    auto &r = get(args[i], loc);
    if (!r.represents_type())
      invalid();
    // Staged aggregates stay incomplete until the enclosing consteval block
    // commits; do not let trait instantiation complete them prematurely.
    if (needs_complete && touches_staged(evaluation, r.type))
      invalid();
    // A violated mandate of the associated trait throws before
    // instantiation, even when the library enforces it in a class body.
    if (name == "make_signed" || name == "make_unsigned") {
      auto t = r.type;
      if ((!t->integral() && t->k != K::Enum) || t->k == K::Bool)
        invalid();
    }
    if (name == "underlying_type" && r.type->k != K::Enum)
      invalid();
    if (i)
      text += ",";
    string param = "__cf_argument" + to_string(i);
    text += param;
    p.scopes.back().names.write().emplace(param, r.type);
  }
  text += order ? ">.__value" : ">";
  p.tokens = lex(text, loc.file, ctx.opt.dialect);
  if (!p.tokens.empty() && p.tokens.back().kind == Kind::Newline)
    p.tokens.pop_back();
  for (auto &token : p.tokens)
    token.loc = loc;
  auto result = suffix == "_t" ? type(p.type_id(true))
                               : cf::front::constant(ctx, p.expression());
  if (!p.done())
    invalid();
  return result;
}
} // namespace cf::front
