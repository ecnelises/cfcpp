#include "front/parser.hpp"
#include "front/reflection.hpp"

namespace cf::front {
// [meta.reflection.traits] Reuse the associated library specialization.
// Synthetic names bind the exact types, including local classes, without
// reparsing diagnostic spellings or performing lookup at the query site.
uint64_t ReflectionStore::trait(string_view name, Operands args, Loc loc) {
  auto invalid = [&] {
    fail(loc, "invalid type arguments for std::meta::" + string(name),
         "E.reflect.exception");
  };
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
  for (size_t i = 0; i < args.size(); ++i) {
    auto &r = get(args[i], loc);
    if (!r.represents_type())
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
    p.scopes.back().names.emplace(param, r.type);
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
