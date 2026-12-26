#include "front/dependent.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <cctype>
#include <climits>

namespace cf::front {
string_view DependentValue::integral_name(K kind) {
  switch (kind) {
  case K::Bool:
    return "bool";
  case K::Char:
    return "char";
  case K::SChar:
    return "signed char";
  case K::UChar:
    return "unsigned char";
  case K::Char8:
    return "char8_t";
  case K::Char16:
    return "char16_t";
  case K::Char32:
    return "char32_t";
  case K::WChar:
    return "wchar_t";
  case K::Short:
    return "short";
  case K::UShort:
    return "unsigned short";
  case K::Int:
    return "int";
  case K::UInt:
    return "unsigned int";
  case K::Long:
    return "long";
  case K::ULong:
    return "unsigned long";
  case K::LLong:
    return "long long";
  case K::ULLong:
    return "unsigned long long";
  default:
    return {};
  }
}

std::optional<K> DependentValue::integral_kind(string_view name) {
  for (int k = int(K::Bool); k <= int(K::ULLong); ++k)
    if (integral_name(K(k)) == name)
      return K(k);
  return std::nullopt;
}

bool DependentValue::real_kind(K kind) {
  return kind >= K::Float && kind <= K::Float64;
}

string_view DependentValue::scalar_name(K kind) {
  if (auto name = integral_name(kind); !name.empty())
    return name;
  switch (kind) {
  case K::Float:
    return "float";
  case K::Double:
    return "double";
  case K::LongDouble:
    return "long double";
  case K::Float32:
    return "__cf_float32";
  case K::Float64:
    return "__cf_float64";
  case K::Null:
    return "decltype(nullptr)";
  default:
    return {};
  }
}

std::optional<K> DependentValue::scalar_kind(string_view name) {
  if (auto k = integral_kind(name))
    return k;
  for (K k :
       {K::Float, K::Double, K::LongDouble, K::Float32, K::Float64, K::Null})
    if (scalar_name(k) == name)
      return k;
  return std::nullopt;
}

std::optional<K>
DependentValue::parse_scalar_type(std::span<const Token> tokens) {
  if (tokens.empty())
    return std::nullopt;
  if (tokens.size() == 1) {
    const auto &s = tokens[0].text;
    if (s == "bool")
      return K::Bool;
    if (s == "char")
      return K::Char;
    if (s == "char8_t")
      return K::Char8;
    if (s == "char16_t")
      return K::Char16;
    if (s == "char32_t")
      return K::Char32;
    if (s == "wchar_t")
      return K::WChar;
    if (s == "short")
      return K::Short;
    if (s == "int" || s == "signed")
      return K::Int;
    if (s == "unsigned")
      return K::UInt;
    if (s == "long")
      return K::Long;
    if (s == "float")
      return K::Float;
    if (s == "double")
      return K::Double;
    if (s == "__cf_float32")
      return K::Float32;
    if (s == "__cf_float64")
      return K::Float64;
    return std::nullopt;
  }
  string joined;
  for (size_t i = 0; i < tokens.size(); ++i) {
    if (!tokens[i].id())
      return std::nullopt;
    if (i)
      joined += ' ';
    joined += tokens[i].text;
  }
  if (joined == "signed char")
    return K::SChar;
  if (joined == "unsigned char")
    return K::UChar;
  if (joined == "signed short" || joined == "short int" ||
      joined == "signed short int")
    return K::Short;
  if (joined == "unsigned short" || joined == "unsigned short int")
    return K::UShort;
  if (joined == "signed int")
    return K::Int;
  if (joined == "unsigned int")
    return K::UInt;
  if (joined == "signed long" || joined == "long int" ||
      joined == "signed long int")
    return K::Long;
  if (joined == "unsigned long" || joined == "unsigned long int")
    return K::ULong;
  if (joined == "long long" || joined == "signed long long" ||
      joined == "long long int" || joined == "signed long long int")
    return K::LLong;
  if (joined == "unsigned long long" || joined == "unsigned long long int")
    return K::ULLong;
  if (joined == "long double")
    return K::LongDouble;
  return std::nullopt;
}

bool DependentValue::signed_kind(K kind) {
  return kind == K::SChar || kind == K::Short || kind == K::Int ||
         kind == K::Long || kind == K::LLong;
}

Json DependentValue::json() const {
  auto site = loc;
  site.site = 0;
  Json result{{"location", site.json()}};
  if (op == "::" && type_query_param && !field_name.empty()) {
    result["kind"] = "type-member";
    result["index"] = int(*type_query_param);
    result["name"] = field_name;
  } else if (op == "requires") {
    auto json_req_type = [&](const ReqType &rt) -> Json {
      Json tr;
      if (rt.type_param) {
        tr["kind"] = "type-parameter";
        tr["index"] = int(*rt.type_param);
      } else {
        tr["kind"] = "scalar";
        tr["type"] = scalar_name(*rt.scalar_type);
      }
      if (!rt.member_path.empty()) {
        Json::Array ms;
        for (const auto &m : rt.member_path)
          ms.emplace_back(m);
        tr["members"] = std::move(ms);
      }
      if (rt.is_const)
        tr["const"] = true;
      if (rt.ref_or_ptr != K::Void)
        tr["ref"] = rt.ref_or_ptr == K::Ptr   ? "pointer"
                    : rt.ref_or_ptr == K::Ref ? "lvalue"
                                              : "rvalue";
      return tr;
    };
    Json::Array ps;
    for (const auto &rp : req_params) {
      auto rloc = rp.loc;
      rloc.site = 0;
      ps.push_back({{"name", rp.name},
                    {"location", rloc.json()},
                    {"type", json_req_type(rp.type)}});
    }
    Json::Array rs;
    for (const auto &req : requirements) {
      auto rloc = req.loc;
      rloc.site = 0;
      Json rr{{"location", rloc.json()}};
      if (req.kind == Requirement::Kind::Simple) {
        rr["kind"] = "simple";
        rr["expression"] = req.expr->json();
      } else if (req.kind == Requirement::Kind::Type) {
        rr["kind"] = "type";
        rr["type"] = json_req_type(req.type);
      } else if (req.kind == Requirement::Kind::Nested) {
        rr["kind"] = "nested";
        rr["expression"] = req.expr->json();
      } else {
        rr["kind"] = "compound";
        rr["expression"] = req.expr->json();
        if (req.is_noexcept)
          rr["noexcept"] = true;
        if (!req.return_concept.empty()) {
          rr["concept"] = req.return_concept;
          Json::Array cargs;
          for (const auto &a : req.return_concept_args) {
            if (a.type_param)
              cargs.emplace_back(Json{{"kind", "type-parameter"},
                                      {"index", int(*a.type_param)}});
            else if (a.scalar_type)
              cargs.emplace_back(Json{{"kind", "scalar"},
                                      {"type", scalar_name(*a.scalar_type)}});
            else if (a.decltype_expr)
              cargs.emplace_back(Json{{"kind", "decltype"},
                                      {"expression", a.decltype_expr->json()}});
            else
              cargs.emplace_back(
                  Json{{"kind", "value"}, {"expression", a.value->json()}});
          }
          rr["concept_args"] = std::move(cargs);
        }
      }
      rs.push_back(std::move(rr));
    }
    result["kind"] = "requires";
    result["parameters"] = std::move(ps);
    result["requirements"] = std::move(rs);
  } else if (op == "concept" && !concept_name.empty()) {
    Json::Array args;
    for (auto &a : concept_args) {
      if (a.type_param)
        args.emplace_back(
            Json{{"kind", "type-parameter"}, {"index", int(*a.type_param)}});
      else if (a.scalar_type)
        args.emplace_back(
            Json{{"kind", "scalar"}, {"type", scalar_name(*a.scalar_type)}});
      else if (a.decltype_expr)
        args.emplace_back(Json{{"kind", "decltype"},
                               {"expression", a.decltype_expr->json()}});
      else
        args.emplace_back(
            Json{{"kind", "value"}, {"expression", a.value->json()}});
    }
    result["kind"] = "concept-id";
    result["name"] = concept_name;
    result["arguments"] = std::move(args);
  } else if ((op == "." || op == "->") && left && is_member_call &&
             !callee_name.empty()) {
    Json::Array args;
    for (auto &a : call_args)
      args.push_back(a->json());
    result["kind"] = op == "." ? "dot-call" : "arrow-call";
    result["object"] = left->json();
    result["callee"] = callee_name;
    result["arguments"] = std::move(args);
  } else if ((op == "." || op == "->") && left && !field_name.empty()) {
    result["kind"] = op == "." ? "member" : "arrow";
    result["object"] = left->json();
    result["name"] = field_name;
  } else if (op == "fold" && fold_pack && left) {
    result["kind"] = "fold";
    result["operator"] = fold_op;
    result["pack"] = int(*fold_pack);
    if (fold_is_method_pack)
      result["method_pack"] = true;
    result["right_fold"] = fold_right;
    result["pattern"] = left->json();
    if (right)
      result["init"] = right->json();
  } else if (op == "[]" && left && right) {
    result["kind"] = "subscript";
    result["object"] = left->json();
    result["index"] = right->json();
  } else if (parameter) {
    result["kind"] = "value-parameter";
    result["index"] = int(*parameter);
  } else if (method_param) {
    result["kind"] = "method-parameter";
    result["index"] = int(*method_param);
  } else if (type_query_param) {
    result["kind"] = op;
    result["index"] = int(*type_query_param);
  } else if (pack_size_method_param) {
    result["kind"] = "sizeof...";
    result["index"] = int(*pack_size_method_param);
    result["method_pack"] = true;
  } else if (pack_size_param) {
    result["kind"] = "sizeof...";
    result["index"] = int(*pack_size_param);
  } else if (pack_index_param && left) {
    result["kind"] = "pack-index";
    result["pack"] = int(*pack_index_param);
    if (pack_index_is_method)
      result["method_pack"] = true;
    result["index"] = left->json();
  } else if ((op == "let" || op == "let_constexpr") && left && right &&
             !field_name.empty()) {
    result["kind"] = op == "let_constexpr" ? "let-constexpr" : "let";
    result["name"] = field_name;
    if (let_self)
      result["self"] = true;
    else if (cast_param)
      result["index"] = int(*cast_param);
    else if (cast_kind)
      result["type"] = scalar_name(*cast_kind);
    if (let_const)
      result["const"] = true;
    if (let_decl == K::Ref)
      result["decl"] = "lvalue";
    else if (let_decl == K::RRef)
      result["decl"] = "rvalue";
    else if (let_decl == K::Ptr)
      result["decl"] = "ptr";
    result["init"] = left->json();
    result["body"] = right->json();
  } else if ((op == "bind" || op == "bind_constexpr") && left && right &&
             !bind_names.empty()) {
    result["kind"] = op == "bind_constexpr" ? "bind-constexpr" : "bind";
    Json::Array names;
    for (auto &n : bind_names)
      names.emplace_back(n);
    result["names"] = std::move(names);
    if (let_const)
      result["const"] = true;
    if (let_decl == K::Ref)
      result["decl"] = "lvalue";
    else if (let_decl == K::RRef)
      result["decl"] = "rvalue";
    result["init"] = left->json();
    result["body"] = right->json();
  } else if (op == "range_for" && left && right &&
             (!field_name.empty() || !bind_names.empty())) {
    result["kind"] = "range-for";
    if (!bind_names.empty()) {
      Json::Array names;
      for (auto &n : bind_names)
        names.emplace_back(n);
      result["names"] = std::move(names);
    } else {
      result["name"] = field_name;
      if (let_self)
        result["self"] = true;
      else if (cast_param)
        result["index"] = int(*cast_param);
      else if (cast_kind)
        result["type"] = scalar_name(*cast_kind);
    }
    if (let_const)
      result["const"] = true;
    if (let_decl == K::Ref)
      result["decl"] = "lvalue";
    else if (let_decl == K::RRef)
      result["decl"] = "rvalue";
    result["range"] = left->json();
    result["body"] = right->json();
  } else if (!field_name.empty()) {
    result["kind"] = "field";
    result["name"] = field_name;
  } else if (!object_name.empty()) {
    result["kind"] = "object";
    result["name"] = object_name;
  } else if (is_init) {
    Json::Array elems;
    for (auto &e : elements)
      elems.push_back(e->json());
    result["kind"] = "init";
    result["elements"] = std::move(elems);
  } else if (!callee_name.empty()) {
    Json::Array args;
    for (auto &a : call_args)
      args.push_back(a->json());
    result["kind"] = is_member_call ? "member-call" : "call";
    result["callee"] = callee_name;
    if (!is_member_call && !callee_template_args.empty()) {
      Json::Array targs;
      for (auto &a : callee_template_args) {
        if (a.type_param)
          targs.emplace_back(
              Json{{"kind", "type-parameter"}, {"index", int(*a.type_param)}});
        else if (a.scalar_type)
          targs.emplace_back(
              Json{{"kind", "scalar"}, {"type", scalar_name(*a.scalar_type)}});
        else
          targs.emplace_back(
              Json{{"kind", "value"}, {"expression", a.value->json()}});
      }
      result["template_args"] = std::move(targs);
    }
    result["arguments"] = std::move(args);
  } else if ((op == "sizeof" || op == "alignof") && cast_kind) {
    result["kind"] = op + "-scalar";
    result["type"] = scalar_name(*cast_kind);
  } else if (op == "sizeof-expr" && left) {
    result["kind"] = "sizeof-expr";
    result["operand"] = left->json();
  } else if (op == "this") {
    result["kind"] = "this";
  } else if (op == "void_empty") {
    result["kind"] = "void-empty";
  } else if (op == "void_return") {
    result["kind"] = "void-return";
  } else if (op == "break") {
    result["kind"] = "break";
  } else if (op == "continue") {
    result["kind"] = "continue";
  } else if (op == "default") {
    result["kind"] = "default";
    if (right)
      result["body"] = right->json();
  } else if (op == "case" && left) {
    result["kind"] = "case";
    result["value"] = left->json();
    if (right)
      result["body"] = right->json();
  } else if (op == "for" && third) {
    result["kind"] = "for";
    if (left)
      result["condition"] = left->json();
    if (right)
      result["step"] = right->json();
    result["body"] = third->json();
  } else if ((op == "if_consteval" || op == "if_not_consteval") && right) {
    result["kind"] =
        op == "if_not_consteval" ? "if-not-consteval" : "if-consteval";
    result["then"] = right->json();
    if (third)
      result["else"] = third->json();
  } else if (!left) {
    if (literal_kind == K::Bool) {
      result["kind"] = "bool";
      result["value"] = literal != 0;
    } else if (literal_kind == K::Null) {
      result["kind"] = "null";
    } else if (real_kind(literal_kind)) {
      int width =
          (literal_kind == K::Float || literal_kind == K::Float32) ? 4 : 8;
      string bytes(width, '\0');
      for (int i = 0; i < width; ++i)
        bytes[i] = char((literal >> (i * 8)) & 0xffu);
      result["kind"] = "float";
      result["type"] = scalar_name(literal_kind);
      result["bits"] = hex_bytes(bytes);
    } else if (literal_kind == K::Enum) {
      result["kind"] = "enum";
      result["type"] = enum_name;
      result["value"] = to_string(literal);
    } else if (literal_kind == K::Int && literal <= uint64_t(INT32_MAX)) {
      result["kind"] = "integer";
      result["value"] = int(literal);
    } else {
      result["kind"] = "integer";
      result["type"] = integral_name(literal_kind);
      result["value"] = signed_kind(literal_kind) ? to_string(int64_t(literal))
                                                  : to_string(literal);
    }
  } else if (op == "decay_copy" && left) {
    result["kind"] = "decay-copy";
    result["value"] = left->json();
  } else if (op == "cast" && left) {
    result["kind"] = "cast";
    if (cast_param)
      result["index"] = int(*cast_param);
    else if (cast_kind == K::Enum)
      result["enum_type"] = enum_name;
    else
      result["type"] = scalar_name(*cast_kind);
    result["value"] = left->json();
  } else if (op == "void_stmt" && left) {
    result["kind"] = "void-stmt";
    result["value"] = left->json();
  } else if (op == "seq" && left && right) {
    result["kind"] = "seq";
    result["first"] = left->json();
    result["next"] = right->json();
  } else if (DependentValue::assign_op(op) && left && right) {
    result["kind"] = "assign";
    result["operator"] = op;
    result["left"] = left->json();
    result["right"] = right->json();
  } else if (DependentValue::update_op(op) && left && !right) {
    result["kind"] = "update";
    result["operator"] = op;
    result["operand"] = left->json();
  } else if (op == "while" && left && right) {
    result["kind"] = "while";
    result["condition"] = left->json();
    result["body"] = right->json();
  } else if (op == "do_while" && left && right) {
    result["kind"] = "do-while";
    result["condition"] = left->json();
    result["body"] = right->json();
  } else if (op == "switch" && left && right) {
    result["kind"] = "switch";
    result["condition"] = left->json();
    result["body"] = right->json();
  } else if ((op == "if" || op == "if_constexpr") && left && right) {
    result["kind"] = op == "if_constexpr" ? "if-constexpr" : "if";
    result["condition"] = left->json();
    result["then"] = right->json();
    if (third)
      result["else"] = third->json();
  } else if (op == "?:" && left && right && third) {
    result["kind"] = "conditional";
    result["condition"] = left->json();
    result["then"] = right->json();
    result["else"] = third->json();
  } else {
    result["kind"] = right ? "binary" : "unary";
    result["operator"] = op;
    result["left"] = left->json();
    if (right)
      result["right"] = right->json();
  }
  if (parenthesized)
    result["parenthesized"] = true;
  return result;
}

bool is_fold_op(string_view op) {
  return op == "+" || op == "-" || op == "*" || op == "/" || op == "%" ||
         op == "&" || op == "|" || op == "^" || op == "<<" || op == ">>" ||
         op == "&&" || op == "||" || op == "==" || op == "!=" || op == "<" ||
         op == "<=" || op == ">" || op == ">=" || op == ",";
}

bool DependentValue::assign_op(string_view op) {
  return op == "=" || op == "+=" || op == "-=" || op == "*=" || op == "/=" ||
         op == "%=" || op == "&=" || op == "|=" || op == "^=" || op == "<<=" ||
         op == ">>=";
}

bool DependentValue::update_op(string_view op) {
  return op == "++" || op == "--" || op == "post++" || op == "post--";
}

bool DependentValue::operation(string_view op, bool unary) {
  if (op == "+" || op == "-")
    return true;
  if (unary)
    return op == "~" || op == "!" || op == "*" || op == "&";
  return op == "*" || op == "/" || op == "%" || op == "^" || op == "|" ||
         op == "&" || op == "<<" || op == ">>" || op == "<" || op == "<=" ||
         op == ">" || op == ">=" || op == "==" || op == "!=" || op == "&&" ||
         op == "||";
}

namespace {
bool supported_fn_param_type(Ty t, unsigned depth = 0) {
  if (!t || depth >= 32)
    return false;
  while (t->ptr() || t->ref() || t->array())
    t = t->elem;
  if (!t || t->unit_local || t->name.contains(".__local."))
    return false;
  if (t->k == K::Fn) {
    if (t->function_const || t->function_volatile || t->function_ref != K::Void)
      return false;
    if (!supported_fn_param_type(t->elem, depth + 1))
      return false;
    return std::ranges::all_of(
        t->params, [&](Ty p) { return supported_fn_param_type(p, depth + 1); });
  }
  return t->k <= K::Null || t->k == K::Enum || t->object();
}
} // namespace

// Support scalar constant template parameters (integral, floating-point,
// nullptr_t, and non-local enumerations) as well as simple pointers (to
// objects, void, or ordinary free functions), lvalue references to non-local
// scalars/enums/records, and structural aggregate/class types.
bool DependentValue::supported(const TemplateParam &param) {
  if (param.type)
    return false;
  if (!param.value_type)
    return param.declared.size() == 1 && param.declared[0].is("auto") &&
           param.template_constraint.empty();
  if (param.value_type->plain->k == K::Auto)
    return param.template_constraint.empty();
  auto plain = param.value_type->plain;
  if (plain->integral() || plain->real() || plain->k == K::Null ||
      (plain->k == K::Enum && !plain->unit_local))
    return true;
  if (plain->k == K::Ptr && plain->elem && plain->elem->k == K::Fn)
    return supported_fn_param_type(plain->elem);
  if (plain->k == K::Ptr || plain->k == K::Ref) {
    auto elem = plain->elem;
    if (!elem || elem->unit_local || elem->ptr() || elem->ref() ||
        elem->array() || elem->k == K::Fn)
      return false;
    auto base = elem->plain;
    if (base->unit_local || base->name.contains(".__local."))
      return false;
    return base->integral() || base->real() || base->k == K::Null ||
           base->k == K::Enum || base->object() ||
           (plain->k == K::Ptr && base->k == K::Void);
  }
  if (plain->object() && !plain->unit_local &&
      !plain->name.contains(".__local.") && structural(plain))
    return true;
  return false;
}

Variable *DependentValue::lookup_enumerator(Context &ctx, const Template &def,
                                            const string &spelling,
                                            const Loc &loc) {
  Parser parser(ctx, {});
  parser.ns = def.scope;
  auto *v = parser.lookup(spelling, &loc);
  if (!v || v->storage != Storage::Enumerator || !v->folded || !v->type ||
      v->type->plain->k != K::Enum || v->type->plain->unit_local)
    return nullptr;
  return v;
}

Ty DependentValue::lookup_enum_type(Context &ctx, const Template &def,
                                    std::span<const Token> tokens,
                                    const Loc &loc) {
  try {
    Parser parser(ctx, Tokens(tokens.begin(), tokens.end()));
    parser.ns = def.scope;
    auto name = parser.qualified_id();
    auto t = parser.done() ? parser.lookup_type(name, false, &loc) : nullptr;
    if (!t || t->plain->k != K::Enum || t->plain->unit_local)
      return nullptr;
    return t->plain;
  } catch (const Error &) {
    return nullptr;
  }
}

Variable *DependentValue::lookup_object(Context &ctx, const Template &def,
                                        string_view mod_prefix,
                                        const string &spelling, const Loc &loc,
                                        string &resolved_rel) {
  if (mod_prefix.empty())
    return nullptr;
  Parser parser(ctx, {});
  parser.ns = def.scope;
  auto prefix = string(mod_prefix) + "::";
  Variable *found = nullptr;
  string found_rel;
  for (auto &path : parser.paths(spelling)) {
    if (!path.starts_with(prefix))
      continue;
    auto it = ctx.globals.find(path);
    if (it == ctx.globals.end())
      continue;
    auto *g = it->second;
    if (!g || g->storage != Storage::Global || g->owner || g->is_static ||
        g->type->ref() || !g->type->scalar())
      continue;
    if (found && found != g)
      return nullptr;
    found = g;
    found_rel = path.substr(prefix.size());
  }
  if (!found) {
    auto *g = parser.lookup(spelling, &loc);
    if (!g || g->storage != Storage::Global || g->owner || g->is_static ||
        g->type->ref() || !g->type->scalar() || !g->name.starts_with(prefix))
      return nullptr;
    resolved_rel = g->name.substr(prefix.size());
    return g;
  }
  resolved_rel = std::move(found_rel);
  return found;
}

Function *DependentValue::lookup_function(Context &ctx, const Template &def,
                                          string_view mod_prefix,
                                          const string &spelling, size_t arity,
                                          string &resolved_rel) {
  if (mod_prefix.empty())
    return nullptr;
  Parser parser(ctx, {});
  parser.ns = def.scope;
  auto prefix = string(mod_prefix) + "::";
  Function *callee = nullptr;
  string found_rel;
  for (auto &path : parser.paths(spelling)) {
    if (!path.starts_with(prefix))
      continue;
    auto it = ctx.overloads.find(path);
    if (it == ctx.overloads.end() || it->second.size() != 1)
      continue;
    auto *f = it->second.front();
    if (f->owner || f->local || f->variadic || f->is_deleted || !f->result ||
        !f->result->scalar() || f->params.size() != arity)
      continue;
    bool ok_params = true;
    for (auto *param : f->params) {
      if (!param->type ||
          !(param->type->scalar() ||
            (param->type->k == K::Ref && param->type->elem->scalar()))) {
        ok_params = false;
        break;
      }
    }
    if (!ok_params)
      continue;
    if (callee && callee != f)
      return nullptr;
    callee = f;
    found_rel = path.substr(prefix.size());
  }
  if (callee)
    resolved_rel = std::move(found_rel);
  return callee;
}

bool DependentValue::lookup_callable(Context &ctx, const Template &def,
                                     string_view mod_prefix,
                                     const string &spelling,
                                     string &resolved_rel,
                                     bool require_template) {
  if (mod_prefix.empty())
    return false;
  Parser parser(ctx, {});
  parser.ns = def.scope;
  auto prefix = string(mod_prefix) + "::";
  string found;
  for (auto &path : parser.paths(spelling)) {
    if (!path.starts_with(prefix))
      continue;
    bool match = false;
    if (auto it = ctx.generic.find(path); it != ctx.generic.end()) {
      for (auto *t : it->second) {
        if (!t->record && !t->alias && !t->variable && !t->is_concept &&
            !t->owner && !t->guide && !t->constructor) {
          match = true;
          break;
        }
      }
    }
    if (!match && !require_template) {
      if (auto it = ctx.overloads.find(path); it != ctx.overloads.end()) {
        for (auto *f : it->second) {
          if (!f->owner && !f->local && !f->variadic && !f->is_deleted) {
            match = true;
            break;
          }
        }
      }
    }
    if (!match)
      continue;
    if (!found.empty() && found != path)
      return false;
    found = path;
  }
  if (found.empty())
    return false;
  resolved_rel = found.substr(prefix.size());
  return true;
}

const Template *
DependentValue::lookup_concept(Context &ctx, const Template &def,
                               string_view mod_prefix, const string &spelling,
                               size_t arity, string &resolved_rel) {
  if (mod_prefix.empty())
    return nullptr;
  Parser parser(ctx, {});
  parser.ns = def.scope;
  const Template *found = nullptr;
  string found_rel;
  auto prefix = string(mod_prefix) + "::";
  for (auto &path : parser.paths(spelling)) {
    if (!path.starts_with(prefix))
      continue;
    auto it = ctx.generic.find(path);
    if (it == ctx.generic.end())
      continue;
    for (auto *t : it->second) {
      if (!t->is_concept || !t->constraint_expr || t->owner || t->partial)
        continue;
      if (!TemplateMatch::resolved_arguments(*t, arity))
        continue;
      if (found && found != t)
        return nullptr;
      found = t;
      found_rel = path.substr(prefix.size());
    }
  }
  if (found)
    resolved_rel = std::move(found_rel);
  return found;
}

Expr DependentValue::parse_float(Context &ctx, const Token &token) {
  Parser parser(ctx, {});
  auto expr = parser.number(token);
  return expr && expr->type && expr->type->real() ? expr : nullptr;
}

namespace {
struct ValueReader {
  Context &ctx;
  const Template &def;
  std::span<const Token> input;
  std::span<const string> fields;
  std::span<const string> method_params;
  bool allow_this_fields = false;
  bool allow_assign = false;
  std::span<const string> methods;
  bool allow_this = false;
  size_t count = 0;
  size_t nodes = 0;
  bool allow_pack_ref = false;
  std::optional<size_t> *used_pack = nullptr;
  bool *pack_conflict = nullptr;
  std::optional<size_t> method_pack = std::nullopt;
  bool *used_method_pack = nullptr;

  bool record_pack(size_t index, bool is_method = false) {
    if (!allow_pack_ref || !used_pack || !pack_conflict)
      return false;
    bool cur_is_method = used_method_pack && *used_method_pack;
    if (*used_pack && (**used_pack != index || cur_is_method != is_method)) {
      *pack_conflict = true;
      return false;
    }
    *used_pack = index;
    if (used_method_pack)
      *used_method_pack = is_method;
    return true;
  }

  ValuePattern parse_sub(std::span<const Token> sub, unsigned depth) {
    ValueReader r{ctx,           def,
                  sub,           fields,
                  method_params, allow_this_fields,
                  allow_assign,  methods,
                  allow_this,    count,
                  nodes,         allow_pack_ref,
                  used_pack,     pack_conflict,
                  method_pack,   used_method_pack};
    auto v = r.conditional(depth + 1);
    count = r.count;
    nodes = r.nodes;
    return (v && r.input.empty()) ? v : nullptr;
  }

  const Token &next() {
    const auto &token = input.front();
    input = input.subspan(1);
    return token;
  }

  ValuePattern primary(unsigned depth) {
    // Bound both the expression stack and the serialized operator tree.
    if (input.empty() || depth >= 64 || ++count > 64 || ++nodes > 512)
      return {};
    auto &token = next();
    ValuePattern result;
    std::shared_ptr<DependentValue> node;
    if (token.is("(")) {
      int pd = 1, bd = 0, brd = 0, ad = 0;
      size_t close = 0;
      std::optional<size_t> dots;
      bool multi_dots = false;
      while (close < input.size() && pd > 0) {
        auto &t = input[close];
        if (pd == 1 && bd == 0 && brd == 0 && ad == 0 && t.is("...")) {
          if (dots)
            multi_dots = true;
          else
            dots = close;
        }
        if (t.is("("))
          ++pd;
        else if (t.is(")"))
          --pd;
        else if (t.is("["))
          ++bd;
        else if (t.is("]") && bd > 0)
          --bd;
        else if (t.is("{"))
          ++brd;
        else if (t.is("}") && brd > 0)
          --brd;
        else if (!bd && !brd && t.is("<"))
          ++ad;
        else if (!bd && !brd && t.is(">") && ad > 0)
          --ad;
        if (pd > 0)
          ++close;
      }
      if (pd == 0 && dots && !multi_dots) {
        auto inner = input.subspan(0, close);
        auto after = input.subspan(close + 1);
        size_t di = *dots;
        auto fold_node = std::make_shared<DependentValue>();
        fold_node->loc = token.loc;
        fold_node->op = "fold";
        if (di == 0 && inner.size() >= 3 && is_fold_op(inner[1].text)) {
          // Unary left fold: (... op E)
          std::optional<size_t> p_idx;
          bool p_bad = false;
          bool p_method = false;
          ValueReader sub{ctx,      def,           inner.subspan(2),
                          fields,   method_params, allow_this_fields,
                          false,    methods,       allow_this,
                          count,    nodes,         true,
                          &p_idx,   &p_bad,        method_pack,
                          &p_method};
          auto pat = sub.conditional(depth + 1);
          if (!pat || !sub.input.empty() || !p_idx || p_bad)
            return {};
          count = sub.count;
          nodes = sub.nodes;
          fold_node->fold_pack = *p_idx;
          fold_node->fold_is_method_pack = p_method;
          fold_node->fold_op = inner[1].text;
          fold_node->fold_right = false;
          fold_node->left = std::move(pat);
          input = after;
          return fold_node;
        }
        if (di + 1 == inner.size() && di >= 2 &&
            is_fold_op(inner[di - 1].text)) {
          // Unary right fold: (E op ...)
          std::optional<size_t> p_idx;
          bool p_bad = false;
          bool p_method = false;
          ValueReader sub{ctx,      def,           inner.subspan(0, di - 1),
                          fields,   method_params, allow_this_fields,
                          false,    methods,       allow_this,
                          count,    nodes,         true,
                          &p_idx,   &p_bad,        method_pack,
                          &p_method};
          auto pat = sub.conditional(depth + 1);
          if (!pat || !sub.input.empty() || !p_idx || p_bad)
            return {};
          count = sub.count;
          nodes = sub.nodes;
          fold_node->fold_pack = *p_idx;
          fold_node->fold_is_method_pack = p_method;
          fold_node->fold_op = inner[di - 1].text;
          fold_node->fold_right = true;
          fold_node->left = std::move(pat);
          input = after;
          return fold_node;
        }
        if (di >= 2 && di + 2 < inner.size() &&
            inner[di - 1].text == inner[di + 1].text &&
            is_fold_op(inner[di - 1].text)) {
          // Binary fold: (L op ... op R)
          std::optional<size_t> lp_idx, rp_idx;
          bool lp_bad = false, rp_bad = false;
          bool lp_method = false, rp_method = false;
          ValueReader lsub{ctx,       def,           inner.subspan(0, di - 1),
                           fields,    method_params, allow_this_fields,
                           false,     methods,       allow_this,
                           count,     nodes,         true,
                           &lp_idx,   &lp_bad,       method_pack,
                           &lp_method};
          auto lpat = lsub.conditional(depth + 1);
          if (!lpat || !lsub.input.empty() || lp_bad)
            return {};
          count = lsub.count;
          nodes = lsub.nodes;
          ValueReader rsub{ctx,       def,           inner.subspan(di + 2),
                           fields,    method_params, allow_this_fields,
                           false,     methods,       allow_this,
                           count,     nodes,         true,
                           &rp_idx,   &rp_bad,       method_pack,
                           &rp_method};
          auto rpat = rsub.conditional(depth + 1);
          if (!rpat || !rsub.input.empty() || rp_bad)
            return {};
          count = rsub.count;
          nodes = rsub.nodes;
          if (lp_idx.has_value() == rp_idx.has_value())
            return {};
          fold_node->fold_op = inner[di - 1].text;
          if (lp_idx) {
            fold_node->fold_pack = *lp_idx;
            fold_node->fold_is_method_pack = lp_method;
            fold_node->fold_right = true;
            fold_node->left = std::move(lpat);
            fold_node->right = std::move(rpat);
          } else {
            fold_node->fold_pack = *rp_idx;
            fold_node->fold_is_method_pack = rp_method;
            fold_node->fold_right = false;
            fold_node->left = std::move(rpat);
            fold_node->right = std::move(lpat);
          }
          input = after;
          return fold_node;
        }
      }
      result = conditional(depth + 1);
      if (!result || input.empty() || !next().is(")"))
        return {};
      auto wrapped = std::make_shared<DependentValue>(*result);
      wrapped->parenthesized = true;
      result = std::move(wrapped);
    } else if (DependentValue::operation(token.text, true) ||
               (allow_assign && (token.is("++") || token.is("--")))) {
      node = std::make_shared<DependentValue>();
      node->loc = token.loc;
      node->op = token.text;
      node->left = primary(depth + 1);
      return node->left ? node : nullptr;
    } else {
      node = std::make_shared<DependentValue>();
      node->loc = token.loc;
    }
    if (!token.is("(") && (token.is("true") || token.is("false"))) {
      node->literal_kind = K::Bool;
      node->literal = token.is("true") ? 1 : 0;
    } else if (token.is("requires") && !input.empty() &&
               (input.front().is("(") || input.front().is("{"))) {
      auto parse_req_type = [&](std::span<const Token> ts)
          -> std::optional<DependentValue::ReqType> {
        DependentValue::ReqType rt;
        if (ts.empty())
          return {};
        if (ts.front().is("const")) {
          rt.is_const = true;
          ts = ts.subspan(1);
        }
        if (ts.empty())
          return {};
        if (ts.front().is("typename"))
          ts = ts.subspan(1);
        if (ts.empty())
          return {};
        if (ts.back().is("*")) {
          rt.ref_or_ptr = K::Ptr;
          ts = ts.first(ts.size() - 1);
        } else if (ts.back().is("&&")) {
          rt.ref_or_ptr = K::RRef;
          ts = ts.first(ts.size() - 1);
        } else if (ts.back().is("&")) {
          rt.ref_or_ptr = K::Ref;
          ts = ts.first(ts.size() - 1);
        }
        if (!ts.empty() && ts.back().is("const")) {
          if (rt.is_const)
            return {};
          rt.is_const = true;
          ts = ts.first(ts.size() - 1);
        }
        if (ts.empty())
          return {};
        if (ts[0].id()) {
          auto tp =
              std::ranges::find(def.params, ts[0].text, &TemplateParam::name);
          if (tp != def.params.end() && tp->type && !tp->pack &&
              !tp->template_params) {
            rt.type_param = size_t(tp - def.params.begin());
            size_t k = 1;
            while (k < ts.size()) {
              if (k + 1 >= ts.size() || !ts[k].is("::") || !ts[k + 1].id() ||
                  keyword(ts[k + 1].text))
                return {};
              rt.member_path.push_back(ts[k + 1].text);
              k += 2;
            }
            return rt;
          }
        }
        if (auto sk = DependentValue::parse_scalar_type(ts);
            sk && *sk != K::Null) {
          rt.scalar_type = *sk;
          return rt;
        }
        return {};
      };
      vector<string> extended_params(method_params.begin(),
                                     method_params.end());
      FileSet rpseen(extended_params.begin(), extended_params.end());
      if (input.front().is("(")) {
        int pd = 1;
        size_t close_p = 1;
        while (close_p < input.size() && pd > 0) {
          if (input[close_p].is("("))
            ++pd;
          else if (input[close_p].is(")"))
            --pd;
          if (pd > 0)
            ++close_p;
        }
        if (pd != 0 || close_p >= input.size())
          return {};
        auto plist = input.subspan(1, close_p - 1);
        size_t start = 0;
        while (!plist.empty() && start <= plist.size()) {
          size_t comma = start;
          int a2 = 0, p2 = 0;
          while (comma < plist.size()) {
            auto &t = plist[comma];
            if (t.is("("))
              ++p2;
            else if (t.is(")") && p2 > 0)
              --p2;
            else if (!p2 && t.is("<"))
              ++a2;
            else if (!p2 && t.is(">") && a2 > 0)
              --a2;
            else if (!p2 && !a2 && t.is(","))
              break;
            ++comma;
          }
          auto part = plist.subspan(start, comma - start);
          if (part.size() < 2)
            return {};
          if (std::ranges::any_of(part, [](const Token &t) {
                return t.is("=") || t.is("...");
              }))
            return {};
          auto &name_tok = part.back();
          if (!name_tok.id() || keyword(name_tok.text) ||
              !rpseen.insert(name_tok.text).second)
            return {};
          auto rt = parse_req_type(part.first(part.size() - 1));
          if (!rt)
            return {};
          node->req_params.push_back(
              {name_tok.text, name_tok.loc, std::move(*rt)});
          extended_params.push_back(name_tok.text);
          if (comma == plist.size())
            break;
          start = comma + 1;
        }
        input = input.subspan(close_p + 1);
      }
      if (input.empty() || !input.front().is("{"))
        return {};
      int brd = 1;
      size_t close_br = 1;
      while (close_br < input.size() && brd > 0) {
        if (input[close_br].is("{"))
          ++brd;
        else if (input[close_br].is("}"))
          --brd;
        if (brd > 0)
          ++close_br;
      }
      if (brd != 0 || close_br >= input.size() || close_br < 2)
        return {};
      auto body = input.subspan(1, close_br - 1);
      auto after_req = input.subspan(close_br + 1);
      auto parse_with_params = [&](std::span<const Token> sub) -> ValuePattern {
        ValueReader r{ctx,   def,   sub,     fields, extended_params,
                      false, false, methods, false,  count,
                      nodes, false, nullptr, nullptr};
        auto v = r.conditional(depth + 1);
        count = r.count;
        nodes = r.nodes;
        return (v && r.input.empty()) ? v : nullptr;
      };
      auto mod_prefix_of = [](string_view path) -> string_view {
        if (!path.starts_with("__cf_module_"))
          return {};
        auto end = path.find("::");
        return end == string_view::npos ? string_view{} : path.substr(0, end);
      };
      auto mod_prefix = mod_prefix_of(def.name);
      size_t rpos = 0;
      while (rpos < body.size()) {
        size_t semi = rpos;
        int pd2 = 0, bd2 = 0, brd2 = 0;
        while (semi < body.size()) {
          auto &t = body[semi];
          if (t.is("("))
            ++pd2;
          else if (t.is(")") && pd2 > 0)
            --pd2;
          else if (t.is("["))
            ++bd2;
          else if (t.is("]") && bd2 > 0)
            --bd2;
          else if (t.is("{"))
            ++brd2;
          else if (t.is("}") && brd2 > 0)
            --brd2;
          else if (!pd2 && !bd2 && !brd2 && t.is(";"))
            break;
          ++semi;
        }
        if (semi >= body.size() || semi == rpos)
          return {};
        auto rspan = body.subspan(rpos, semi - rpos);
        DependentValue::Requirement req;
        req.loc = rspan.front().loc;
        if (rspan.front().is("typename")) {
          auto rt = parse_req_type(rspan.subspan(1));
          if (!rt || (!rt->type_param && !rt->scalar_type))
            return {};
          req.kind = DependentValue::Requirement::Kind::Type;
          req.type = std::move(*rt);
        } else if (rspan.front().is("requires")) {
          auto expr = parse_with_params(rspan.subspan(1));
          if (!expr)
            return {};
          req.kind = DependentValue::Requirement::Kind::Nested;
          req.expr = std::move(expr);
        } else if (rspan.front().is("{")) {
          int b2 = 1;
          size_t cb = 1;
          while (cb < rspan.size() && b2 > 0) {
            if (rspan[cb].is("{"))
              ++b2;
            else if (rspan[cb].is("}"))
              --b2;
            if (b2 > 0)
              ++cb;
          }
          if (b2 != 0 || cb >= rspan.size() || cb < 2)
            return {};
          auto expr = parse_with_params(rspan.subspan(1, cb - 1));
          if (!expr)
            return {};
          req.kind = DependentValue::Requirement::Kind::Compound;
          req.expr = std::move(expr);
          size_t tail = cb + 1;
          if (tail < rspan.size() && rspan[tail].is("noexcept")) {
            req.is_noexcept = true;
            ++tail;
          }
          if (tail < rspan.size() && rspan[tail].is("->")) {
            ++tail;
            if (tail >= rspan.size() || mod_prefix.empty())
              return {};
            string cname;
            while (tail < rspan.size() &&
                   (rspan[tail].id() || rspan[tail].is("::"))) {
              if (rspan[tail].is("::")) {
                cname += "::";
                ++tail;
              } else {
                cname += rspan[tail].text;
                ++tail;
              }
            }
            if (cname.empty())
              return {};
            vector<std::span<const Token>> extra_args;
            if (tail < rspan.size() && rspan[tail].is("<")) {
              int ang = 1, pp = 0, bb = 0;
              size_t ca = tail + 1;
              size_t seg = ca;
              while (ca < rspan.size() && ang > 0) {
                auto &tok = rspan[ca];
                if (tok.is("("))
                  ++pp;
                else if (tok.is(")") && pp > 0)
                  --pp;
                else if (tok.is("["))
                  ++bb;
                else if (tok.is("]") && bb > 0)
                  --bb;
                else if (!pp && !bb && tok.is("<"))
                  ++ang;
                else if (!pp && !bb && tok.is(">")) {
                  --ang;
                  if (ang == 0) {
                    if (ca > seg)
                      extra_args.push_back(rspan.subspan(seg, ca - seg));
                    break;
                  }
                } else if (!pp && !bb && ang == 1 && tok.is(",")) {
                  if (ca == seg)
                    return {};
                  extra_args.push_back(rspan.subspan(seg, ca - seg));
                  seg = ca + 1;
                }
                ++ca;
              }
              if (ang != 0 || ca >= rspan.size())
                return {};
              tail = ca + 1;
            }
            if (tail != rspan.size())
              return {};
            string concept_rel;
            auto *c = DependentValue::lookup_concept(
                ctx, def, mod_prefix, cname, 1 + extra_args.size(),
                concept_rel);
            if (!c)
              return {};
            req.return_concept = std::move(concept_rel);
            for (size_t ai = 0; ai < extra_args.size(); ++ai) {
              auto &as = extra_args[ai];
              auto &cp = c->params[std::min(ai + 1, c->params.size() - 1)];
              if (cp.type) {
                if (as.size() == 1 && as[0].id()) {
                  auto tp = std::ranges::find(def.params, as[0].text,
                                              &TemplateParam::name);
                  if (tp != def.params.end() && tp->type && !tp->pack) {
                    req.return_concept_args.push_back(
                        {size_t(tp - def.params.begin()), std::nullopt,
                         nullptr});
                    continue;
                  }
                }
                if (auto sk = DependentValue::parse_scalar_type(as)) {
                  req.return_concept_args.push_back(
                      {std::nullopt, *sk, nullptr});
                  continue;
                }
                return {};
              } else {
                auto val = parse_with_params(as);
                if (!val)
                  return {};
                req.return_concept_args.push_back(
                    {std::nullopt, std::nullopt, std::move(val)});
              }
            }
          } else if (tail != rspan.size()) {
            return {};
          }
        } else {
          auto expr = parse_with_params(rspan);
          if (!expr)
            return {};
          req.kind = DependentValue::Requirement::Kind::Simple;
          req.expr = std::move(expr);
        }
        node->requirements.push_back(std::move(req));
        rpos = semi + 1;
      }
      if (node->requirements.empty())
        return {};
      node->op = "requires";
      input = after_req;
      return node;
    } else if (ctx.opt.dialect.year >= 23 && token.is("auto") &&
               !input.empty() &&
               (input.front().is("(") || input.front().is("{"))) {
      bool brace = input.front().is("{");
      string_view open_d = brace ? "{" : "(";
      string_view close_d = brace ? "}" : ")";
      int d = 1;
      size_t close = 1;
      while (close < input.size() && d > 0) {
        if (input[close].is(open_d))
          ++d;
        else if (input[close].is(close_d))
          --d;
        if (d > 0)
          ++close;
      }
      if (d != 0 || close <= 1)
        return {};
      auto inner = parse_sub(input.subspan(1, close - 1), depth);
      if (!inner)
        return {};
      input = input.subspan(close + 1);
      node->op = "decay_copy";
      node->left = std::move(inner);
      return node;
    } else if (token.is("nullptr")) {
      node->literal_kind = K::Null;
      node->literal = 0;
    } else if (token.is("sizeof") && input.size() >= 4 && input[0].is("...") &&
               input[1].is("(") && input[2].id() && input[3].is(")")) {
      if (method_pack && *method_pack < method_params.size() &&
          input[2].text == method_params[*method_pack]) {
        next();
        next();
        next();
        next();
        node->op = "sizeof...";
        node->pack_size_method_param = *method_pack;
      } else {
        auto p =
            std::ranges::find(def.params, input[2].text, &TemplateParam::name);
        if (p == def.params.end() || !p->pack)
          return {};
        next();
        next();
        next();
        next();
        node->op = "sizeof...";
        node->pack_size_param = p - def.params.begin();
      }
    } else if ((token.is("sizeof") || token.is("alignof")) && !input.empty() &&
               input.front().is("(")) {
      int depth_p = 0, depth_b = 0, depth_br = 0;
      size_t close = 0;
      while (close < input.size()) {
        auto &t = input[close];
        if (t.is("("))
          ++depth_p;
        else if (t.is(")")) {
          if (--depth_p == 0)
            break;
        } else if (t.is("["))
          ++depth_b;
        else if (t.is("]") && depth_b > 0)
          --depth_b;
        else if (t.is("{"))
          ++depth_br;
        else if (t.is("}") && depth_br > 0)
          --depth_br;
        ++close;
      }
      if (close >= input.size() || depth_p != 0 || depth_b != 0 ||
          depth_br != 0 || close < 2)
        return {};
      auto inner = input.subspan(1, close - 1);
      auto after = input.subspan(close + 1);
      if (inner.size() == 1 && inner[0].id()) {
        auto p =
            std::ranges::find(def.params, inner[0].text, &TemplateParam::name);
        if (p != def.params.end() && p->type &&
            (!p->pack || record_pack(size_t(p - def.params.begin())))) {
          input = after;
          node->op = token.text;
          node->type_query_param = p - def.params.begin();
          return node;
        }
      }
      if (auto sk = DependentValue::parse_scalar_type(inner);
          sk && *sk != K::Null) {
        input = after;
        node->op = token.text;
        node->cast_kind = *sk;
        return node;
      }
      if (token.is("sizeof")) {
        auto saved_input = input;
        input = inner;
        auto sub = conditional(depth + 1);
        bool fully_consumed = input.empty();
        input = saved_input;
        if (!sub || !fully_consumed)
          return {};
        input = after;
        node->op = "sizeof-expr";
        node->left = std::move(sub);
        return node;
      }
      return {};
    } else if (token.is("sizeof") && !input.empty() && !input.front().is("(") &&
               !input.front().is("...")) {
      auto sub = primary(depth + 1);
      if (!sub)
        return {};
      node->op = "sizeof-expr";
      node->left = std::move(sub);
      return node;
    } else if (token.is("this") && input.size() >= 2 && input[0].is("->") &&
               input[1].id()) {
      next();
      auto &member = next();
      if (!input.empty() && input.front().is("(")) {
        next();
        vector<ValuePattern> parsed_args;
        if (!input.empty() && !input.front().is(")")) {
          for (;;) {
            if (parsed_args.size() >= 16)
              return {};
            auto arg = conditional(depth + 1);
            if (!arg)
              return {};
            parsed_args.push_back(std::move(arg));
            if (input.empty() || !input.front().is(","))
              break;
            next();
          }
        }
        if (input.empty() || !next().is(")"))
          return {};
        node->is_member_call = true;
        node->callee_name = member.text;
        node->call_args = std::move(parsed_args);
      } else {
        if (std::ranges::find(fields, member.text) == fields.end() &&
            (!allow_this_fields || !member.id() || keyword(member.text)))
          return {};
        node->field_name = member.text;
      }
    } else if (token.is("this") && allow_this) {
      node->op = "this";
    } else if (token.is("static_cast") && !input.empty() &&
               input.front().is("<")) {
      next();
      size_t end = 0;
      while (end < input.size() && !input[end].is(">")) {
        if (input[end].is("<") || input[end].is("(") || input[end].is("{"))
          return {};
        ++end;
      }
      if (end == 0 || end >= input.size())
        return {};
      auto target_toks = input.first(end);
      input = input.subspan(end + 1);
      if (input.empty() || !next().is("("))
        return {};
      auto inner = conditional(depth + 1);
      if (!inner || input.empty() || !next().is(")"))
        return {};
      auto tp = target_toks.size() == 1 && target_toks[0].id()
                    ? std::ranges::find(def.params, target_toks[0].text,
                                        &TemplateParam::name)
                    : def.params.end();
      node->op = "cast";
      node->left = std::move(inner);
      if (tp != def.params.end() && tp->type && !tp->pack) {
        node->cast_param = size_t(tp - def.params.begin());
      } else if (auto sk = DependentValue::parse_scalar_type(target_toks)) {
        node->cast_kind = *sk;
      } else {
        auto t =
            DependentValue::lookup_enum_type(ctx, def, target_toks, token.loc);
        if (!t)
          return {};
        node->cast_kind = K::Enum;
        node->enum_type = t;
        node->enum_name = string(ModuleVisibility::relative(t->name));
      }
    } else if (token.id()) {
      bool is_func_cast = false;
      if (!input.empty() && input.front().is("(")) {
        if (auto sk = DependentValue::parse_scalar_type(std::span(&token, 1))) {
          is_func_cast = true;
          next();
          auto inner = conditional(depth + 1);
          if (!inner || input.empty() || !next().is(")"))
            return {};
          node->op = "cast";
          node->cast_kind = *sk;
          node->left = std::move(inner);
        } else if (std::ranges::find(method_params, token.text) ==
                   method_params.end()) {
          auto tp =
              std::ranges::find(def.params, token.text, &TemplateParam::name);
          if (tp != def.params.end() && tp->type && !tp->pack) {
            is_func_cast = true;
            next();
            auto inner = conditional(depth + 1);
            if (!inner || input.empty() || !next().is(")"))
              return {};
            node->op = "cast";
            node->cast_param = size_t(tp - def.params.begin());
            node->left = std::move(inner);
          }
        }
      }
      if (!is_func_cast) {
        auto mp = (input.empty() || !input.front().is("::"))
                      ? std::ranges::find(method_params, token.text)
                      : method_params.end();
        if (mp != method_params.end()) {
          size_t mp_idx = size_t(mp - method_params.begin());
          if (method_pack && mp_idx == *method_pack) {
            if (input.size() >= 3 && input[0].is("...") && input[1].is("[")) {
              next();
              next();
              int bd = 1, pd = 0, brd = 0;
              size_t close = 0;
              while (close < input.size() && bd > 0) {
                auto &t = input[close];
                if (t.is("["))
                  ++bd;
                else if (t.is("]"))
                  --bd;
                else if (t.is("("))
                  ++pd;
                else if (t.is(")") && pd > 0)
                  --pd;
                else if (t.is("{"))
                  ++brd;
                else if (t.is("}") && brd > 0)
                  --brd;
                if (bd > 0)
                  ++close;
              }
              if (bd != 0 || pd != 0 || brd != 0 || close == 0)
                return {};
              auto idx = parse_sub(input.first(close), depth);
              if (!idx)
                return {};
              input = input.subspan(close + 1);
              node->op = "pack-index";
              node->pack_index_param = mp_idx;
              node->pack_index_is_method = true;
              node->left = std::move(idx);
            } else if (record_pack(mp_idx, true)) {
              node->method_param = mp_idx;
            } else {
              return {};
            }
          } else {
            node->method_param = mp_idx;
          }
        } else {
          auto p =
              std::ranges::find(def.params, token.text, &TemplateParam::name);
          if (p != def.params.end() && p->pack && !p->type &&
              DependentValue::supported(*p) && input.size() >= 3 &&
              input[0].is("...") && input[1].is("[")) {
            next();
            next();
            int bd = 1, pd = 0, brd = 0;
            size_t close = 0;
            while (close < input.size() && bd > 0) {
              auto &t = input[close];
              if (t.is("["))
                ++bd;
              else if (t.is("]"))
                --bd;
              else if (t.is("("))
                ++pd;
              else if (t.is(")") && pd > 0)
                --pd;
              else if (t.is("{"))
                ++brd;
              else if (t.is("}") && brd > 0)
                --brd;
              if (bd > 0)
                ++close;
            }
            if (bd != 0 || pd != 0 || brd != 0 || close == 0)
              return {};
            auto idx = parse_sub(input.first(close), depth);
            if (!idx)
              return {};
            input = input.subspan(close + 1);
            node->op = "pack-index";
            node->pack_index_param = size_t(p - def.params.begin());
            node->left = std::move(idx);
          } else if (p != def.params.end() &&
                     (!p->pack ||
                      record_pack(size_t(p - def.params.begin()))) &&
                     p->type && input.size() >= 2 && input[0].is("::") &&
                     input[1].id() && !keyword(input[1].text)) {
            next();
            auto &mem_tok = next();
            if (!input.empty() && input.front().is("::"))
              return {};
            node->op = "::";
            node->type_query_param = size_t(p - def.params.begin());
            node->field_name = mem_tok.text;
          } else if (p != def.params.end() &&
                     (!p->pack ||
                      record_pack(size_t(p - def.params.begin()))) &&
                     DependentValue::supported(*p) &&
                     (input.empty() || !input.front().is("::"))) {
            node->parameter = p - def.params.begin();
          } else if ((input.empty() || !input.front().is("::")) &&
                     std::ranges::find(fields, token.text) != fields.end()) {
            node->field_name = token.text;
          } else {
            string spelling = token.text;
            while (input.size() >= 2 && input[0].is("::") && input[1].id()) {
              next();
              spelling += "::" + next().text;
            }
            auto module_prefix_of = [](string_view path) -> string_view {
              if (!path.starts_with("__cf_module_"))
                return {};
              auto end = path.find("::");
              return end == string_view::npos ? string_view{}
                                              : path.substr(0, end);
            };
            auto mod_prefix = module_prefix_of(def.name);
            bool parsed_concept = false;
            if (!input.empty() && input.front().is("<") &&
                !mod_prefix.empty()) {
              auto saved_input = input;
              auto saved_count = count;
              auto saved_nodes = nodes;
              int ang = 0, par = 0, brk = 0;
              size_t close_a = input.size();
              bool bad_angle = false;
              for (size_t k = 0; k < input.size(); ++k) {
                auto &tok = input[k];
                if (tok.is("("))
                  ++par;
                else if (tok.is(")") && par > 0)
                  --par;
                else if (tok.is("["))
                  ++brk;
                else if (tok.is("]") && brk > 0)
                  --brk;
                else if (!par && !brk && tok.is("<"))
                  ++ang;
                else if (!par && !brk && tok.is(">>")) {
                  bad_angle = true;
                  break;
                } else if (!par && !brk && tok.is(">")) {
                  if (--ang == 0) {
                    close_a = k;
                    break;
                  }
                }
              }
              if (!bad_angle && close_a < input.size() && close_a > 1) {
                auto inner = input.subspan(1, close_a - 1);
                vector<std::span<const Token>> arg_spans;
                size_t seg_start = 0;
                int a2 = 0, p2 = 0, b2 = 0;
                for (size_t k = 0; k < inner.size(); ++k) {
                  auto &tok = inner[k];
                  if (tok.is("("))
                    ++p2;
                  else if (tok.is(")") && p2 > 0)
                    --p2;
                  else if (tok.is("["))
                    ++b2;
                  else if (tok.is("]") && b2 > 0)
                    --b2;
                  else if (!p2 && !b2 && tok.is("<"))
                    ++a2;
                  else if (!p2 && !b2 && tok.is(">") && a2 > 0)
                    --a2;
                  else if (!p2 && !b2 && !a2 && tok.is(",")) {
                    arg_spans.push_back(
                        inner.subspan(seg_start, k - seg_start));
                    seg_start = k + 1;
                  }
                }
                arg_spans.push_back(inner.subspan(seg_start));
                string concept_rel;
                auto *c = !arg_spans.empty() && arg_spans.size() <= 16
                              ? DependentValue::lookup_concept(
                                    ctx, def, mod_prefix, spelling,
                                    arg_spans.size(), concept_rel)
                              : nullptr;
                if (c) {
                  vector<DependentValue::ConceptArg> parsed_cargs;
                  bool ok = true;
                  for (size_t ai = 0; ai < arg_spans.size(); ++ai) {
                    auto &as = arg_spans[ai];
                    if (as.empty()) {
                      ok = false;
                      break;
                    }
                    auto &param = c->params[std::min(ai, c->params.size() - 1)];
                    if (param.type) {
                      if (as.size() == 1 && as[0].id()) {
                        auto tp = std::ranges::find(def.params, as[0].text,
                                                    &TemplateParam::name);
                        if (tp != def.params.end() && tp->type &&
                            (!tp->pack ||
                             record_pack(size_t(tp - def.params.begin())))) {
                          parsed_cargs.push_back(
                              {size_t(tp - def.params.begin()), std::nullopt,
                               nullptr});
                          continue;
                        }
                      }
                      if (as.size() >= 4 && as[0].is("decltype") &&
                          as[1].is("(") && as.back().is(")")) {
                        int pd = 1;
                        size_t k = 2;
                        while (k < as.size() && pd > 0) {
                          if (as[k].is("("))
                            ++pd;
                          else if (as[k].is(")"))
                            --pd;
                          if (pd > 0)
                            ++k;
                        }
                        if (pd == 0 && k == as.size() - 1 && k > 2) {
                          auto inner = as.subspan(2, k - 2);
                          if (!(inner.size() == 1 && inner[0].is("auto"))) {
                            auto val = parse_sub(inner, depth);
                            if (!val) {
                              ok = false;
                              break;
                            }
                            parsed_cargs.push_back({std::nullopt, std::nullopt,
                                                    nullptr, std::move(val)});
                            continue;
                          }
                        }
                      }
                      if (auto sk = DependentValue::parse_scalar_type(as)) {
                        parsed_cargs.push_back({std::nullopt, *sk, nullptr});
                        continue;
                      }
                      ok = false;
                      break;
                    } else {
                      auto val = parse_sub(as, depth);
                      if (!val) {
                        ok = false;
                        break;
                      }
                      parsed_cargs.push_back(
                          {std::nullopt, std::nullopt, std::move(val)});
                    }
                  }
                  if (!ok)
                    return {};
                  input = input.subspan(close_a + 1);
                  node->op = "concept";
                  node->concept_name = std::move(concept_rel);
                  node->concept_args = std::move(parsed_cargs);
                  parsed_concept = true;
                } else {
                  string rel_fn;
                  if (!arg_spans.empty() && arg_spans.size() <= 16 &&
                      close_a + 1 < input.size() &&
                      input[close_a + 1].is("(") &&
                      DependentValue::lookup_callable(ctx, def, mod_prefix,
                                                      spelling, rel_fn, true)) {
                    vector<DependentValue::ConceptArg> parsed_targs;
                    bool ok = true;
                    for (auto &as : arg_spans) {
                      if (as.empty()) {
                        ok = false;
                        break;
                      }
                      if (as.size() == 1 && as[0].id()) {
                        auto tp = std::ranges::find(def.params, as[0].text,
                                                    &TemplateParam::name);
                        if (tp != def.params.end() && tp->type &&
                            (!tp->pack ||
                             record_pack(size_t(tp - def.params.begin())))) {
                          parsed_targs.push_back(
                              {size_t(tp - def.params.begin()), std::nullopt,
                               nullptr});
                          continue;
                        }
                      }
                      if (auto sk = DependentValue::parse_scalar_type(as)) {
                        parsed_targs.push_back({std::nullopt, *sk, nullptr});
                        continue;
                      }
                      auto val = parse_sub(as, depth);
                      if (!val) {
                        ok = false;
                        break;
                      }
                      parsed_targs.push_back(
                          {std::nullopt, std::nullopt, std::move(val)});
                    }
                    if (ok) {
                      input = input.subspan(close_a + 2);
                      vector<ValuePattern> parsed_args;
                      if (!input.empty() && !input.front().is(")")) {
                        for (;;) {
                          if (parsed_args.size() >= 16) {
                            ok = false;
                            break;
                          }
                          auto arg = conditional(depth + 1);
                          if (!arg) {
                            ok = false;
                            break;
                          }
                          parsed_args.push_back(std::move(arg));
                          if (input.empty() || !input.front().is(","))
                            break;
                          next();
                        }
                      }
                      if (ok && !input.empty() && next().is(")")) {
                        node->callee_name = std::move(rel_fn);
                        node->callee_template_args = std::move(parsed_targs);
                        node->call_args = std::move(parsed_args);
                        parsed_concept = true;
                      }
                    }
                  }
                }
              }
              if (!parsed_concept) {
                input = saved_input;
                count = saved_count;
                nodes = saved_nodes;
              }
            }
            if (parsed_concept) {
              // handled above
            } else if (!input.empty() && input.front().is("(") &&
                       (!methods.empty() || !mod_prefix.empty())) {
              next();
              vector<ValuePattern> parsed_args;
              if (!input.empty() && !input.front().is(")")) {
                for (;;) {
                  if (parsed_args.size() >= 16)
                    return {};
                  auto arg = conditional(depth + 1);
                  if (!arg)
                    return {};
                  parsed_args.push_back(std::move(arg));
                  if (input.empty() || !input.front().is(","))
                    break;
                  next();
                }
              }
              if (input.empty() || !next().is(")"))
                return {};
              if (!spelling.contains("::") &&
                  std::ranges::find(methods, spelling) != methods.end()) {
                node->is_member_call = true;
                node->callee_name = spelling;
              } else if (!mod_prefix.empty()) {
                string rel_fn;
                if (DependentValue::lookup_function(
                        ctx, def, mod_prefix, spelling, parsed_args.size(),
                        rel_fn)) {
                  node->callee_name = std::move(rel_fn);
                } else if (DependentValue::lookup_callable(
                               ctx, def, mod_prefix, spelling, rel_fn, false)) {
                  node->callee_name = std::move(rel_fn);
                } else {
                  return {};
                }
              } else {
                return {};
              }
              node->call_args = std::move(parsed_args);
            } else {
              auto *v = DependentValue::lookup_enumerator(ctx, def, spelling,
                                                          token.loc);
              if (v) {
                node->literal_kind = K::Enum;
                node->enum_type = v->type->plain;
                node->enum_name =
                    string(ModuleVisibility::relative(v->type->plain->name));
                node->literal = v->folded->bits;
              } else {
                string obj_rel;
                if (DependentValue::lookup_object(ctx, def, mod_prefix,
                                                  spelling, token.loc, obj_rel))
                  node->object_name = std::move(obj_rel);
                else
                  return {};
              }
            }
          }
        }
      }
    } else if (token.kind == Kind::Number) {
      bool hex = token.text.starts_with("0x") || token.text.starts_with("0X");
      bool is_float =
          token.text.find_first_of(hex ? ".pP" : ".eE") != string::npos ||
          token.text.ends_with("f") || token.text.ends_with("F") ||
          token.text.ends_with("f32") || token.text.ends_with("F32") ||
          token.text.ends_with("f64") || token.text.ends_with("F64");
      if (is_float) {
        try {
          auto expr = DependentValue::parse_float(ctx, token);
          if (!expr)
            return {};
          node->literal_kind = expr->type->k;
          node->literal = expr->bits;
        } catch (const Error &) {
          return {};
        }
      } else {
        // Reuse the compiler's own integer literal parser so bases, suffixes,
        // digit separators, and C++23 size suffixes agree with expressions.
        try {
          auto parsed = integer_literal(token, ctx.opt.dialect);
          auto type = ctx.types.integer(parsed, token.loc);
          node->literal_kind = type->k;
          node->literal = parsed.value;
        } catch (const Error &) {
          return {};
        }
      }
    } else if (!token.is("("))
      return {};
    if (!result)
      result = std::move(node);
    while (result && !input.empty()) {
      if ((input.front().is(".") || input.front().is("->")) &&
          input.size() >= 2 && input[1].id() && !keyword(input[1].text)) {
        if (++nodes > 512)
          return {};
        auto &op_tok = next();
        auto &mem_tok = next();
        auto next_node = std::make_shared<DependentValue>();
        next_node->loc = op_tok.loc;
        next_node->op = op_tok.text;
        next_node->left = std::move(result);
        if (!input.empty() && input.front().is("(")) {
          next();
          vector<ValuePattern> parsed_args;
          if (!input.empty() && !input.front().is(")")) {
            for (;;) {
              if (parsed_args.size() >= 16)
                return {};
              auto arg = conditional(depth + 1);
              if (!arg)
                return {};
              parsed_args.push_back(std::move(arg));
              if (input.empty() || !input.front().is(","))
                break;
              next();
            }
          }
          if (input.empty() || !next().is(")"))
            return {};
          next_node->is_member_call = true;
          next_node->callee_name = mem_tok.text;
          next_node->call_args = std::move(parsed_args);
        } else {
          next_node->field_name = mem_tok.text;
        }
        result = std::move(next_node);
      } else if (input.front().is("[")) {
        if (++nodes > 512)
          return {};
        auto &op_tok = next();
        auto idx = conditional(depth + 1);
        if (!idx || input.empty() || !next().is("]"))
          return {};
        auto next_node = std::make_shared<DependentValue>();
        next_node->loc = op_tok.loc;
        next_node->op = "[]";
        next_node->left = std::move(result);
        next_node->right = std::move(idx);
        result = std::move(next_node);
      } else if (allow_assign &&
                 (input.front().is("++") || input.front().is("--"))) {
        if (++nodes > 512)
          return {};
        auto &op_tok = next();
        auto next_node = std::make_shared<DependentValue>();
        next_node->loc = op_tok.loc;
        next_node->op = op_tok.is("++") ? "post++" : "post--";
        next_node->left = std::move(result);
        result = std::move(next_node);
      } else {
        break;
      }
    }
    return result;
  }

  ValuePattern expression(int min, unsigned depth) {
    auto left = primary(depth);
    while (left && !input.empty()) {
      const auto &op = input.front();
      int prec = precedence(op.text);
      if (prec < min || !DependentValue::operation(op.text, false))
        break;
      next();
      auto right = expression(prec + 1, depth + 1);
      if (!right)
        return {};
      auto node = std::make_shared<DependentValue>();
      if (++nodes > 512)
        return {};
      node->loc = op.loc;
      node->op = op.text;
      node->left = std::move(left);
      node->right = std::move(right);
      left = std::move(node);
    }
    return left;
  }

  ValuePattern conditional(unsigned depth) {
    auto cond = expression(1, depth);
    if (!cond || input.empty() || !input.front().is("?"))
      return cond;
    auto &q = next();
    auto yes = conditional(depth + 1);
    if (!yes || input.empty() || !next().is(":"))
      return {};
    auto no = conditional(depth + 1);
    if (!no || ++nodes > 512)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = q.loc;
    node->op = "?:";
    node->left = std::move(cond);
    node->right = std::move(yes);
    node->third = std::move(no);
    return node;
  }

  ValuePattern assign_expr(unsigned depth) {
    auto lhs = conditional(depth);
    if (!lhs || !allow_assign || input.empty() ||
        !DependentValue::assign_op(input.front().text))
      return lhs;
    auto &op = next();
    auto rhs = assign_expr(depth + 1);
    if (!rhs || ++nodes > 512)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = op.loc;
    node->op = op.text;
    node->left = std::move(lhs);
    node->right = std::move(rhs);
    return node;
  }

  ValuePattern initializer(unsigned depth) {
    if (input.empty() || depth >= 64 || nodes >= 512)
      return {};
    if (!input.front().is("{")) {
      size_t saved = count;
      count = 0;
      auto expr = conditional(depth);
      count = saved;
      return expr;
    }
    auto &open = next();
    auto node = std::make_shared<DependentValue>();
    node->loc = open.loc;
    node->is_init = true;
    ++nodes;
    while (!input.empty() && !input.front().is("}")) {
      if (node->elements.size() >= 256)
        return {};
      auto elem = initializer(depth + 1);
      if (!elem)
        return {};
      node->elements.push_back(std::move(elem));
      if (!input.empty() && input.front().is(","))
        next();
      else
        break;
    }
    if (input.empty() || !next().is("}"))
      return {};
    return node;
  }
};
} // namespace

ValuePattern DependentValue::parse(
    Context &ctx, const Template &def, std::span<const Token> tokens,
    std::span<const string> fields, bool allow_init,
    std::span<const string> method_params, bool allow_this_fields,
    bool allow_assign, std::span<const string> methods, bool allow_this,
    std::optional<size_t> method_pack) {
  ValueReader reader{ctx,
                     def,
                     tokens,
                     fields,
                     method_params,
                     allow_this_fields,
                     allow_assign,
                     methods,
                     allow_this,
                     0,
                     0,
                     false,
                     nullptr,
                     nullptr,
                     method_pack,
                     nullptr};
  auto value =
      allow_init && !tokens.empty() && tokens.front().is("{")
          ? reader.initializer(0)
          : (allow_assign ? reader.assign_expr(0) : reader.conditional(0));
  return reader.input.empty() ? value : nullptr;
}

ValuePattern DependentValue::parse_return_body(
    Context &ctx, const Template &def, std::span<const Token> body_tokens,
    std::span<const string> fields, std::span<const string> method_params,
    string_view self_name, bool allow_this_fields, bool allow_void,
    std::span<const string> methods, bool allow_this, string_view class_name,
    bool allow_deduced, std::optional<size_t> method_pack) {
  auto find_match = [&](std::span<const Token> toks, size_t start,
                        string_view open, string_view close) -> size_t {
    int depth = 0;
    for (size_t i = start; i < toks.size(); ++i) {
      if (toks[i].is(open))
        ++depth;
      else if (toks[i].is(close)) {
        if (--depth == 0)
          return i;
      }
    }
    return toks.size();
  };
  auto find_semi = [&](std::span<const Token> toks, size_t start) -> size_t {
    int pd = 0, bd = 0, brd = 0;
    for (size_t i = start; i < toks.size(); ++i) {
      auto &t = toks[i];
      if (t.is("("))
        ++pd;
      else if (t.is(")") && pd > 0)
        --pd;
      else if (t.is("["))
        ++bd;
      else if (t.is("]") && bd > 0)
        --bd;
      else if (t.is("{"))
        ++brd;
      else if (t.is("}") && brd > 0)
        --brd;
      else if (!pd && !bd && !brd && t.is(";"))
        return i;
    }
    return toks.size();
  };
  const bool func_is_void = allow_void;
  auto make_if_node = [](const Loc &loc, string_view if_op, ValuePattern cond,
                         ValuePattern then_branch,
                         ValuePattern else_branch = nullptr) -> ValuePattern {
    auto node = std::make_shared<DependentValue>();
    node->loc = loc;
    node->op = string(if_op);
    node->left = std::move(cond);
    node->right = std::move(then_branch);
    node->third = std::move(else_branch);
    return node;
  };
  auto make_seq_node = [](const Loc &loc, ValuePattern first,
                          ValuePattern next) -> ValuePattern {
    auto seq = std::make_shared<DependentValue>();
    seq->loc = loc;
    seq->op = "seq";
    seq->left = std::move(first);
    seq->right = std::move(next);
    return seq;
  };
  auto try_parse_binding_decl =
      [&](std::span<const Token> decl_toks,
          const vector<string> &cur_params) -> std::shared_ptr<DependentValue> {
    size_t pos = 0;
    bool is_ce = false, is_const = false;
    while (pos < decl_toks.size() &&
           (decl_toks[pos].is("constexpr") || decl_toks[pos].is("const"))) {
      bool &flag = decl_toks[pos].is("constexpr") ? is_ce : is_const;
      if (flag)
        return {};
      flag = true;
      ++pos;
    }
    if (is_ce && ctx.opt.dialect.year < 26)
      return {};
    if (pos >= decl_toks.size() || !decl_toks[pos].is("auto"))
      return {};
    ++pos;
    if (pos < decl_toks.size() && decl_toks[pos].is("const")) {
      if (is_const)
        return {};
      is_const = true;
      ++pos;
    }
    K decl_kind = K::Void;
    if (pos < decl_toks.size() &&
        (decl_toks[pos].is("&") || decl_toks[pos].is("&&"))) {
      decl_kind = decl_toks[pos].is("&&") ? K::RRef : K::Ref;
      ++pos;
    }
    if (pos >= decl_toks.size() || !decl_toks[pos].is("["))
      return {};
    size_t close_br = find_match(decl_toks, pos, "[", "]");
    if (close_br >= decl_toks.size() || close_br + 1 >= decl_toks.size() ||
        !decl_toks[close_br + 1].is("=") || close_br + 2 >= decl_toks.size())
      return {};
    vector<string> names;
    FileSet seen_bind;
    for (size_t i = pos + 1; i < close_br;) {
      auto &nt = decl_toks[i];
      if (!nt.id() || keyword(nt.text))
        return {};
      bool is_placeholder = ctx.opt.dialect.year >= 26 && nt.text == "_";
      if (!is_placeholder) {
        if (!seen_bind.insert(nt.text).second ||
            std::ranges::find(def.params, nt.text, &TemplateParam::name) !=
                def.params.end() ||
            std::ranges::find(cur_params, nt.text) != cur_params.end())
          return {};
      }
      names.push_back(nt.text);
      ++i;
      if (i == close_br)
        break;
      if (!decl_toks[i].is(",") || i + 1 >= close_br)
        return {};
      ++i;
    }
    if (names.empty())
      return {};
    auto init_toks = decl_toks.subspan(close_br + 2);
    auto init =
        DependentValue::parse(ctx, def, init_toks, fields, true, cur_params,
                              allow_this_fields, false, methods, allow_this);
    if (!init)
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = decl_toks.front().loc;
    node->op = is_ce ? "bind_constexpr" : "bind";
    node->bind_names = std::move(names);
    node->let_const = is_const;
    node->let_decl = decl_kind;
    node->left = std::move(init);
    return node;
  };
  auto try_parse_local_decl =
      [&](std::span<const Token> decl_toks,
          const vector<string> &cur_params) -> std::shared_ptr<DependentValue> {
    size_t pos = 0;
    bool is_ce = false, is_const = false;
    while (pos < decl_toks.size() &&
           (decl_toks[pos].is("constexpr") || decl_toks[pos].is("const"))) {
      bool &flag = decl_toks[pos].is("constexpr") ? is_ce : is_const;
      if (flag)
        return {};
      flag = true;
      ++pos;
    }
    size_t eq = decl_toks.size();
    int pd = 0, bd = 0, brd = 0;
    for (size_t i = pos; i < decl_toks.size(); ++i) {
      auto &t = decl_toks[i];
      if (t.is("("))
        ++pd;
      else if (t.is(")") && pd > 0)
        --pd;
      else if (t.is("["))
        ++bd;
      else if (t.is("]") && bd > 0)
        --bd;
      else if (t.is("{"))
        ++brd;
      else if (t.is("}") && brd > 0)
        --brd;
      else if (!pd && !bd && !brd && t.is("=")) {
        eq = i;
        break;
      }
    }
    if (eq >= decl_toks.size() || eq < pos + 2 || eq + 1 >= decl_toks.size() ||
        !decl_toks[eq - 1].id() || keyword(decl_toks[eq - 1].text))
      return {};
    auto &name_tok = decl_toks[eq - 1];
    if (std::ranges::find(def.params, name_tok.text, &TemplateParam::name) !=
            def.params.end() ||
        std::ranges::find(cur_params, name_tok.text) != cur_params.end())
      return {};
    auto type_toks = decl_toks.subspan(pos, (eq - 1) - pos);
    K decl_kind = K::Void;
    if (type_toks.size() >= 2) {
      if (type_toks.back().is("&")) {
        decl_kind = K::Ref;
        type_toks = type_toks.first(type_toks.size() - 1);
      } else if (type_toks.back().is("&&")) {
        decl_kind = K::RRef;
        type_toks = type_toks.first(type_toks.size() - 1);
      } else if (type_toks.back().is("*")) {
        decl_kind = K::Ptr;
        type_toks = type_toks.first(type_toks.size() - 1);
      }
    }
    if (type_toks.empty() || (is_ce && decl_kind == K::RRef))
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = name_tok.loc;
    node->op = is_ce ? "let_constexpr" : "let";
    node->field_name = name_tok.text;
    node->let_const = is_const;
    node->let_decl = decl_kind;
    if (type_toks.size() == 1 && type_toks[0].is("auto")) {
    } else if (!class_name.empty() && type_toks.size() == 1 &&
               type_toks[0].is(class_name)) {
      node->let_self = true;
    } else if (auto sk = DependentValue::parse_scalar_type(type_toks)) {
      node->cast_kind = *sk;
    } else if (type_toks.size() == 1 && type_toks[0].id()) {
      auto tp = std::ranges::find(def.params, type_toks[0].text,
                                  &TemplateParam::name);
      if (tp == def.params.end() || !tp->type || tp->pack)
        return {};
      node->cast_param = size_t(tp - def.params.begin());
    } else {
      return {};
    }
    auto init_toks = decl_toks.subspan(eq + 1);
    node->left = DependentValue::parse(ctx, def, init_toks, fields, false,
                                       cur_params, allow_this_fields, false,
                                       methods, allow_this, method_pack);
    return node->left ? node : nullptr;
  };
  auto parse_stmt = [&](auto &&self_fn, std::span<const Token> toks,
                        unsigned depth, vector<string> &cur_params,
                        bool must_return, bool can_break,
                        bool can_continue) -> ValuePattern {
    if (depth >= 16)
      return {};
    if (toks.empty()) {
      if (must_return)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = def.loc;
      node->op = "void_empty";
      return node;
    }
    if (toks.front().is("break")) {
      if (!can_break || toks.size() != 2 || !toks[1].is(";"))
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = toks.front().loc;
      node->op = "break";
      return node;
    }
    if (toks.front().is("continue")) {
      if (!can_continue || toks.size() != 2 || !toks[1].is(";"))
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = toks.front().loc;
      node->op = "continue";
      return node;
    }
    if (toks.front().is("return")) {
      if (toks.size() == 2 && toks[1].is(";")) {
        if (!func_is_void && !allow_deduced)
          return {};
        auto node = std::make_shared<DependentValue>();
        node->loc = toks.front().loc;
        node->op = "void_return";
        return node;
      }
      if (func_is_void && !allow_deduced)
        return {};
      if (toks.size() < 3 || !toks.back().is(";"))
        return {};
      auto expr_toks = toks.subspan(1, toks.size() - 2);
      int bdepth = 0;
      for (auto &t : expr_toks) {
        if (t.is("{"))
          ++bdepth;
        else if (t.is("}")) {
          if (bdepth == 0)
            return {};
          --bdepth;
        } else if (bdepth == 0 && t.is(";"))
          return {};
      }
      if (bdepth != 0 || expr_toks.empty())
        return {};
      if (!self_name.empty() && expr_toks.size() >= 3 &&
          expr_toks.front().is(self_name) && expr_toks[1].is("{") &&
          expr_toks.back().is("}"))
        expr_toks = expr_toks.subspan(1);
      return DependentValue::parse(ctx, def, expr_toks, fields, true,
                                   cur_params, allow_this_fields, false,
                                   methods, allow_this, method_pack);
    }
    auto parse_if =
        [&](auto &&self_if, std::span<const Token> if_toks, unsigned if_depth,
            vector<string> &params, bool if_must_return,
            bool allow_implicit_else, bool if_can_break,
            bool if_can_continue) -> std::pair<ValuePattern, size_t> {
      if (if_depth >= 16)
        return {{}, 0};
      auto if_loc = if_toks.front().loc;
      size_t pos = 1;
      string_view if_op = "if";
      bool is_consteval_if = false;
      ValuePattern cond;
      size_t arm_start = 0;
      if (pos < if_toks.size() && if_toks[pos].is("constexpr")) {
        if_op = "if_constexpr";
        ++pos;
      } else if (pos < if_toks.size() && if_toks[pos].is("!") &&
                 pos + 1 < if_toks.size() && if_toks[pos + 1].is("consteval")) {
        if (ctx.opt.dialect.year < 23)
          return {{}, 0};
        if_op = "if_not_consteval";
        is_consteval_if = true;
        pos += 2;
      } else if (pos < if_toks.size() && if_toks[pos].is("consteval")) {
        if (ctx.opt.dialect.year < 23)
          return {{}, 0};
        if_op = "if_consteval";
        is_consteval_if = true;
        ++pos;
      }
      if (is_consteval_if) {
        arm_start = pos;
        if (arm_start >= if_toks.size() || !if_toks[arm_start].is("{"))
          return {{}, 0};
      } else {
        if (pos >= if_toks.size() || !if_toks[pos].is("("))
          return {{}, 0};
        size_t close_p = find_match(if_toks, pos, "(", ")");
        if (close_p >= if_toks.size() || close_p <= pos + 1)
          return {{}, 0};
        auto cond_toks = if_toks.subspan(pos + 1, close_p - (pos + 1));
        cond = DependentValue::parse(ctx, def, cond_toks, fields, false, params,
                                     allow_this_fields, false, methods,
                                     allow_this);
        if (!cond)
          return {{}, 0};
        arm_start = close_p + 1;
        if (arm_start >= if_toks.size())
          return {{}, 0};
      }
      std::span<const Token> then_toks;
      size_t after_then = arm_start;
      if (if_toks[arm_start].is("{")) {
        size_t close_b = find_match(if_toks, arm_start, "{", "}");
        if (close_b >= if_toks.size())
          return {{}, 0};
        then_toks = if_toks.subspan(arm_start + 1, close_b - (arm_start + 1));
        after_then = close_b + 1;
      } else if (if_toks[arm_start].is("if") ||
                 if_toks[arm_start].is("while") ||
                 if_toks[arm_start].is("for") || if_toks[arm_start].is("do") ||
                 if_toks[arm_start].is("switch")) {
        return {{}, 0};
      } else {
        size_t semi = find_semi(if_toks, arm_start);
        if (semi >= if_toks.size())
          return {{}, 0};
        then_toks = if_toks.subspan(arm_start, semi - arm_start + 1);
        after_then = semi + 1;
      }
      bool then_unconditionally_returns =
          !then_toks.empty() && then_toks.front().is("return") &&
          find_semi(then_toks, 0) + 1 == then_toks.size();
      if (after_then < if_toks.size() && if_toks[after_then].is("else")) {
        size_t else_start = after_then + 1;
        if (else_start >= if_toks.size())
          return {{}, 0};
        if (if_toks[else_start].is("{")) {
          size_t close_b = find_match(if_toks, else_start, "{", "}");
          if (close_b >= if_toks.size())
            return {{}, 0};
          size_t after_else = close_b + 1;
          bool arm_must_return =
              if_must_return && (after_else == if_toks.size());
          auto then_branch =
              self_fn(self_fn, then_toks, if_depth + 1, params, arm_must_return,
                      if_can_break, if_can_continue);
          auto else_branch = self_fn(
              self_fn,
              if_toks.subspan(else_start + 1, close_b - (else_start + 1)),
              if_depth + 1, params, arm_must_return, if_can_break,
              if_can_continue);
          if (!then_branch || !else_branch)
            return {{}, 0};
          return {make_if_node(if_loc, if_op, std::move(cond),
                               std::move(then_branch), std::move(else_branch)),
                  after_else};
        }
        if (is_consteval_if)
          return {{}, 0};
        if (if_toks[else_start].is("if")) {
          auto [else_branch, else_consumed] =
              self_if(self_if, if_toks.subspan(else_start), if_depth + 1,
                      params, if_must_return,
                      allow_implicit_else && then_unconditionally_returns,
                      if_can_break, if_can_continue);
          if (!else_branch)
            return {{}, 0};
          size_t after_else = else_start + else_consumed;
          bool arm_must_return =
              if_must_return && (after_else == if_toks.size());
          auto then_branch =
              self_fn(self_fn, then_toks, if_depth + 1, params, arm_must_return,
                      if_can_break, if_can_continue);
          if (!then_branch)
            return {{}, 0};
          return {make_if_node(if_loc, if_op, std::move(cond),
                               std::move(then_branch), std::move(else_branch)),
                  after_else};
        }
        if (if_toks[else_start].is("while") || if_toks[else_start].is("for") ||
            if_toks[else_start].is("do") || if_toks[else_start].is("switch"))
          return {{}, 0};
        size_t semi = find_semi(if_toks, else_start);
        if (semi >= if_toks.size())
          return {{}, 0};
        size_t after_else = semi + 1;
        bool arm_must_return = if_must_return && (after_else == if_toks.size());
        auto then_branch =
            self_fn(self_fn, then_toks, if_depth + 1, params, arm_must_return,
                    if_can_break, if_can_continue);
        auto else_branch =
            self_fn(self_fn, if_toks.subspan(else_start, semi - else_start + 1),
                    if_depth + 1, params, arm_must_return, if_can_break,
                    if_can_continue);
        if (!then_branch || !else_branch)
          return {{}, 0};
        return {make_if_node(if_loc, if_op, std::move(cond),
                             std::move(then_branch), std::move(else_branch)),
                after_else};
      }
      if (after_then == if_toks.size()) {
        if (if_must_return)
          return {{}, 0};
        auto then_branch = self_fn(self_fn, then_toks, if_depth + 1, params,
                                   false, if_can_break, if_can_continue);
        if (!then_branch)
          return {{}, 0};
        return {make_if_node(if_loc, if_op, std::move(cond),
                             std::move(then_branch)),
                after_then};
      }
      if (allow_implicit_else && then_unconditionally_returns) {
        auto then_branch = self_fn(self_fn, then_toks, if_depth + 1, params,
                                   !func_is_void && !allow_deduced,
                                   if_can_break, if_can_continue);
        auto else_branch =
            self_fn(self_fn, if_toks.subspan(after_then), if_depth + 1, params,
                    if_must_return, if_can_break, if_can_continue);
        if (!then_branch || !else_branch)
          return {{}, 0};
        return {make_if_node(if_loc, if_op, std::move(cond),
                             std::move(then_branch), std::move(else_branch)),
                if_toks.size()};
      }
      auto then_branch = self_fn(self_fn, then_toks, if_depth + 1, params,
                                 false, if_can_break, if_can_continue);
      if (!then_branch)
        return {{}, 0};
      return {
          make_if_node(if_loc, if_op, std::move(cond), std::move(then_branch)),
          after_then};
    };
    auto parse_loop_body =
        [&](size_t body_start) -> std::pair<ValuePattern, size_t> {
      if (body_start >= toks.size())
        return {{}, 0};
      if (toks[body_start].is("{")) {
        size_t close_b = find_match(toks, body_start, "{", "}");
        if (close_b >= toks.size())
          return {{}, 0};
        auto body = self_fn(
            self_fn, toks.subspan(body_start + 1, close_b - (body_start + 1)),
            depth + 1, cur_params, false, true, true);
        return {std::move(body), close_b + 1};
      }
      if (toks[body_start].is("if")) {
        auto [body, consumed] =
            parse_if(parse_if, toks.subspan(body_start), depth + 1, cur_params,
                     false, false, true, true);
        return {std::move(body), body_start + consumed};
      }
      size_t semi = find_semi(toks, body_start);
      if (semi >= toks.size())
        return {{}, 0};
      auto body =
          self_fn(self_fn, toks.subspan(body_start, semi - body_start + 1),
                  depth + 1, cur_params, false, true, true);
      return {std::move(body), semi + 1};
    };
    if (toks.front().is("if")) {
      auto if_loc = toks.front().loc;
      auto [if_node, consumed] =
          parse_if(parse_if, toks, depth, cur_params, must_return, true,
                   can_break, can_continue);
      if (!if_node)
        return {};
      if (consumed == toks.size())
        return if_node;
      auto tail = self_fn(self_fn, toks.subspan(consumed), depth + 1,
                          cur_params, must_return, can_break, can_continue);
      if (!tail)
        return {};
      return make_seq_node(if_loc, std::move(if_node), std::move(tail));
    }
    if (toks.front().is("do")) {
      auto do_loc = toks.front().loc;
      auto [loop_body, after_body] = parse_loop_body(1);
      if (!loop_body || after_body + 3 >= toks.size() ||
          !toks[after_body].is("while") || !toks[after_body + 1].is("("))
        return {};
      size_t close_p = find_match(toks, after_body + 1, "(", ")");
      if (close_p >= toks.size() || close_p <= after_body + 2 ||
          close_p + 1 >= toks.size() || !toks[close_p + 1].is(";"))
        return {};
      auto cond = DependentValue::parse(
          ctx, def, toks.subspan(after_body + 2, close_p - (after_body + 2)),
          fields, false, cur_params, allow_this_fields, false, methods,
          allow_this);
      if (!cond)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = do_loc;
      node->op = "do_while";
      node->left = std::move(cond);
      node->right = std::move(loop_body);
      size_t after_do = close_p + 2;
      if (after_do == toks.size())
        return must_return ? nullptr : node;
      auto tail = self_fn(self_fn, toks.subspan(after_do), depth + 1,
                          cur_params, must_return, can_break, can_continue);
      if (!tail)
        return {};
      return make_seq_node(do_loc, std::move(node), std::move(tail));
    }
    if (toks.front().is("switch")) {
      auto sw_loc = toks.front().loc;
      if (toks.size() < 6 || !toks[1].is("("))
        return {};
      size_t close_p = find_match(toks, 1, "(", ")");
      if (close_p >= toks.size() || close_p <= 2 ||
          close_p + 1 >= toks.size() || !toks[close_p + 1].is("{"))
        return {};
      auto cond = DependentValue::parse(
          ctx, def, toks.subspan(2, close_p - 2), fields, false, cur_params,
          allow_this_fields, false, methods, allow_this);
      if (!cond)
        return {};
      size_t close_b = find_match(toks, close_p + 1, "{", "}");
      if (close_b >= toks.size())
        return {};
      auto sw_toks = toks.subspan(close_p + 2, close_b - (close_p + 2));
      if (sw_toks.empty())
        return {};
      vector<ValuePattern> clauses;
      size_t idx = 0;
      while (idx < sw_toks.size()) {
        auto clause_loc = sw_toks[idx].loc;
        ValuePattern case_val;
        if (sw_toks[idx].is("case")) {
          size_t colon = idx + 1;
          int pd = 0, bd = 0, brd = 0, qd = 0;
          while (colon < sw_toks.size()) {
            auto &t = sw_toks[colon];
            if (t.is("("))
              ++pd;
            else if (t.is(")") && pd > 0)
              --pd;
            else if (t.is("["))
              ++bd;
            else if (t.is("]") && bd > 0)
              --bd;
            else if (t.is("{"))
              ++brd;
            else if (t.is("}") && brd > 0)
              --brd;
            else if (!pd && !bd && !brd) {
              if (t.is("?"))
                ++qd;
              else if (t.is(":")) {
                if (qd > 0)
                  --qd;
                else
                  break;
              }
            }
            ++colon;
          }
          if (colon >= sw_toks.size() || colon == idx + 1)
            return {};
          case_val = DependentValue::parse(
              ctx, def, sw_toks.subspan(idx + 1, colon - (idx + 1)), fields,
              false, cur_params, allow_this_fields, false, methods, allow_this);
          if (!case_val)
            return {};
          idx = colon + 1;
        } else if (sw_toks[idx].is("default")) {
          if (idx + 1 >= sw_toks.size() || !sw_toks[idx + 1].is(":"))
            return {};
          idx += 2;
        } else {
          return {};
        }
        size_t end = idx;
        int pd = 0, bd = 0, brd = 0;
        while (end < sw_toks.size()) {
          auto &t = sw_toks[end];
          if (t.is("("))
            ++pd;
          else if (t.is(")") && pd > 0)
            --pd;
          else if (t.is("["))
            ++bd;
          else if (t.is("]") && bd > 0)
            --bd;
          else if (t.is("{"))
            ++brd;
          else if (t.is("}") && brd > 0)
            --brd;
          else if (!pd && !bd && !brd && (t.is("case") || t.is("default")))
            break;
          ++end;
        }
        ValuePattern body;
        if (end > idx) {
          body = self_fn(self_fn, sw_toks.subspan(idx, end - idx), depth + 1,
                         cur_params, false, true, can_continue);
          if (!body)
            return {};
        }
        auto clause = std::make_shared<DependentValue>();
        clause->loc = clause_loc;
        clause->op = case_val ? "case" : "default";
        clause->left = std::move(case_val);
        clause->right = std::move(body);
        clauses.push_back(std::move(clause));
        idx = end;
      }
      if (clauses.empty())
        return {};
      ValuePattern sw_body = clauses.back();
      for (size_t i = clauses.size() - 1; i > 0; --i)
        sw_body = make_seq_node(clauses[i - 1]->loc, clauses[i - 1],
                                std::move(sw_body));
      auto sw_node = std::make_shared<DependentValue>();
      sw_node->loc = sw_loc;
      sw_node->op = "switch";
      sw_node->left = std::move(cond);
      sw_node->right = std::move(sw_body);
      size_t after_sw = close_b + 1;
      if (after_sw == toks.size())
        return must_return ? nullptr : sw_node;
      auto tail = self_fn(self_fn, toks.subspan(after_sw), depth + 1,
                          cur_params, must_return, can_break, can_continue);
      if (!tail)
        return {};
      return make_seq_node(sw_loc, std::move(sw_node), std::move(tail));
    }
    if (toks.front().is("while")) {
      auto while_loc = toks.front().loc;
      if (toks.size() < 4 || !toks[1].is("("))
        return {};
      size_t close_p = find_match(toks, 1, "(", ")");
      if (close_p >= toks.size() || close_p <= 2)
        return {};
      auto cond = DependentValue::parse(
          ctx, def, toks.subspan(2, close_p - 2), fields, false, cur_params,
          allow_this_fields, false, methods, allow_this);
      if (!cond)
        return {};
      auto [loop_body, after_loop] = parse_loop_body(close_p + 1);
      if (!loop_body)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = while_loc;
      node->op = "while";
      node->left = std::move(cond);
      node->right = std::move(loop_body);
      if (after_loop == toks.size())
        return must_return ? nullptr : node;
      auto tail = self_fn(self_fn, toks.subspan(after_loop), depth + 1,
                          cur_params, must_return, can_break, can_continue);
      if (!tail)
        return {};
      return make_seq_node(while_loc, std::move(node), std::move(tail));
    }
    if (toks.front().is("for")) {
      auto for_loc = toks.front().loc;
      if (toks.size() < 5 || !toks[1].is("("))
        return {};
      size_t close_p = find_match(toks, 1, "(", ")");
      if (close_p >= toks.size())
        return {};
      auto header = toks.subspan(2, close_p - 2);
      vector<size_t> semis;
      int pd = 0, bd = 0, brd = 0;
      for (size_t i = 0; i < header.size(); ++i) {
        auto &t = header[i];
        if (t.is("("))
          ++pd;
        else if (t.is(")") && pd > 0)
          --pd;
        else if (t.is("["))
          ++bd;
        else if (t.is("]") && bd > 0)
          --bd;
        else if (t.is("{"))
          ++brd;
        else if (t.is("}") && brd > 0)
          --brd;
        else if (!pd && !bd && !brd && t.is(";"))
          semis.push_back(i);
      }
      if (semis.empty()) {
        size_t colon = header.size();
        int cpd = 0, cbd = 0, cbrd = 0;
        for (size_t i = 0; i < header.size(); ++i) {
          auto &t = header[i];
          if (t.is("("))
            ++cpd;
          else if (t.is(")") && cpd > 0)
            --cpd;
          else if (t.is("["))
            ++cbd;
          else if (t.is("]") && cbd > 0)
            --cbd;
          else if (t.is("{"))
            ++cbrd;
          else if (t.is("}") && cbrd > 0)
            --cbrd;
          else if (!cpd && !cbd && !cbrd && t.is(":")) {
            if (colon != header.size())
              return {};
            colon = i;
          }
        }
        if (colon == 0 || colon + 1 >= header.size())
          return {};
        auto decl_toks = header.subspan(0, colon);
        auto range_toks = header.subspan(colon + 1);
        size_t dpos = 0;
        bool is_const = false;
        if (dpos < decl_toks.size() && decl_toks[dpos].is("const")) {
          is_const = true;
          ++dpos;
        }
        if (decl_toks.size() < dpos + 2)
          return {};
        // Check for range-for structured binding: [const] auto [&|&&] [a, b]
        if (decl_toks[dpos].is("auto")) {
          size_t bpos = dpos + 1;
          bool bconst = is_const;
          if (bpos < decl_toks.size() && decl_toks[bpos].is("const")) {
            if (bconst)
              return {};
            bconst = true;
            ++bpos;
          }
          K bdecl = K::Void;
          if (bpos < decl_toks.size() &&
              (decl_toks[bpos].is("&") || decl_toks[bpos].is("&&"))) {
            bdecl = decl_toks[bpos].is("&&") ? K::RRef : K::Ref;
            ++bpos;
          }
          if (bpos < decl_toks.size() && decl_toks[bpos].is("[")) {
            if (find_match(decl_toks, bpos, "[", "]") != decl_toks.size() - 1)
              return {};
            vector<string> bnames;
            FileSet seen_bind;
            for (size_t i = bpos + 1; i < decl_toks.size() - 1;) {
              auto &nt = decl_toks[i];
              if (!nt.id() || keyword(nt.text))
                return {};
              bool is_placeholder =
                  ctx.opt.dialect.year >= 26 && nt.text == "_";
              if (!is_placeholder) {
                if (!seen_bind.insert(nt.text).second ||
                    std::ranges::find(def.params, nt.text,
                                      &TemplateParam::name) !=
                        def.params.end() ||
                    std::ranges::find(cur_params, nt.text) != cur_params.end())
                  return {};
              }
              bnames.push_back(nt.text);
              ++i;
              if (i == decl_toks.size() - 1)
                break;
              if (!decl_toks[i].is(",") || i + 1 >= decl_toks.size() - 1)
                return {};
              ++i;
            }
            if (bnames.empty())
              return {};
            auto rf_node = std::make_shared<DependentValue>();
            rf_node->loc = for_loc;
            rf_node->op = "range_for";
            rf_node->let_const = bconst;
            rf_node->let_decl = bdecl;
            rf_node->left = DependentValue::parse(
                ctx, def, range_toks, fields, false, cur_params,
                allow_this_fields, false, methods, allow_this);
            if (!rf_node->left)
              return {};
            for (auto &bn : bnames)
              cur_params.push_back(
                  (ctx.opt.dialect.year >= 26 && bn == "_") ? string{} : bn);
            auto [loop_body, after_loop] = parse_loop_body(close_p + 1);
            for (size_t i = 0; i < bnames.size(); ++i)
              cur_params.pop_back();
            if (!loop_body)
              return {};
            rf_node->bind_names = std::move(bnames);
            rf_node->right = std::move(loop_body);
            if (after_loop == toks.size())
              return must_return ? nullptr : rf_node;
            auto tail =
                self_fn(self_fn, toks.subspan(after_loop), depth + 1,
                        cur_params, must_return, can_break, can_continue);
            if (!tail)
              return {};
            return make_seq_node(for_loc, std::move(rf_node), std::move(tail));
          }
        }
        auto &vname_tok = decl_toks.back();
        if (!vname_tok.id() || keyword(vname_tok.text) ||
            std::ranges::find(def.params, vname_tok.text,
                              &TemplateParam::name) != def.params.end() ||
            std::ranges::find(cur_params, vname_tok.text) != cur_params.end())
          return {};
        auto type_toks = decl_toks.subspan(dpos, decl_toks.size() - dpos - 1);
        K decl_kind = K::Void;
        if (type_toks.size() >= 2) {
          if (type_toks.back().is("&")) {
            decl_kind = K::Ref;
            type_toks = type_toks.first(type_toks.size() - 1);
          } else if (type_toks.back().is("&&")) {
            decl_kind = K::RRef;
            type_toks = type_toks.first(type_toks.size() - 1);
          }
        }
        if (type_toks.empty())
          return {};
        auto rf_node = std::make_shared<DependentValue>();
        rf_node->loc = for_loc;
        rf_node->op = "range_for";
        rf_node->field_name = vname_tok.text;
        rf_node->let_const = is_const;
        rf_node->let_decl = decl_kind;
        if (type_toks.size() == 1 && type_toks[0].is("auto")) {
        } else if (!class_name.empty() && type_toks.size() == 1 &&
                   type_toks[0].is(class_name)) {
          rf_node->let_self = true;
        } else if (auto sk = DependentValue::parse_scalar_type(type_toks)) {
          rf_node->cast_kind = *sk;
        } else if (type_toks.size() == 1 && type_toks[0].id()) {
          auto tp = std::ranges::find(def.params, type_toks[0].text,
                                      &TemplateParam::name);
          if (tp == def.params.end() || !tp->type || tp->pack)
            return {};
          rf_node->cast_param = size_t(tp - def.params.begin());
        } else {
          return {};
        }
        rf_node->left = DependentValue::parse(
            ctx, def, range_toks, fields, false, cur_params, allow_this_fields,
            false, methods, allow_this);
        if (!rf_node->left)
          return {};
        cur_params.push_back(vname_tok.text);
        auto [loop_body, after_loop] = parse_loop_body(close_p + 1);
        cur_params.pop_back();
        if (!loop_body)
          return {};
        rf_node->right = std::move(loop_body);
        if (after_loop == toks.size())
          return must_return ? nullptr : rf_node;
        auto tail = self_fn(self_fn, toks.subspan(after_loop), depth + 1,
                            cur_params, must_return, can_break, can_continue);
        if (!tail)
          return {};
        return make_seq_node(for_loc, std::move(rf_node), std::move(tail));
      }
      if (semis.size() != 2)
        return {};
      auto init_toks = header.subspan(0, semis[0]);
      auto cond_toks = header.subspan(semis[0] + 1, semis[1] - (semis[0] + 1));
      auto step_toks = header.subspan(semis[1] + 1);
      std::shared_ptr<DependentValue> init_decl;
      ValuePattern init_expr;
      bool pushed_local = false;
      if (!init_toks.empty()) {
        init_decl = try_parse_local_decl(init_toks, cur_params);
        if (init_decl) {
          cur_params.push_back(init_decl->field_name);
          pushed_local = true;
        } else {
          init_expr = DependentValue::parse(ctx, def, init_toks, fields, false,
                                            cur_params, allow_this_fields, true,
                                            methods, allow_this);
          if (!init_expr)
            return {};
        }
      }
      ValuePattern cond, step;
      if (!cond_toks.empty()) {
        cond = DependentValue::parse(ctx, def, cond_toks, fields, false,
                                     cur_params, allow_this_fields, false,
                                     methods, allow_this);
        if (!cond) {
          if (pushed_local)
            cur_params.pop_back();
          return {};
        }
      }
      if (!step_toks.empty()) {
        step = DependentValue::parse(ctx, def, step_toks, fields, false,
                                     cur_params, allow_this_fields, true,
                                     methods, allow_this);
        if (!step) {
          if (pushed_local)
            cur_params.pop_back();
          return {};
        }
      }
      auto [loop_body, after_loop] = parse_loop_body(close_p + 1);
      if (pushed_local)
        cur_params.pop_back();
      if (!loop_body)
        return {};
      auto for_node = std::make_shared<DependentValue>();
      for_node->loc = for_loc;
      for_node->op = "for";
      for_node->left = std::move(cond);
      for_node->right = std::move(step);
      for_node->third = std::move(loop_body);
      ValuePattern loop_expr = for_node;
      if (init_decl) {
        init_decl->right = std::move(for_node);
        loop_expr = std::move(init_decl);
      } else if (init_expr) {
        loop_expr =
            make_seq_node(for_loc, std::move(init_expr), std::move(for_node));
      }
      if (after_loop == toks.size())
        return must_return ? nullptr : loop_expr;
      auto tail = self_fn(self_fn, toks.subspan(after_loop), depth + 1,
                          cur_params, must_return, can_break, can_continue);
      if (!tail)
        return {};
      return make_seq_node(for_loc, std::move(loop_expr), std::move(tail));
    }
    // Simple local variable declaration or structured binding:
    // [constexpr|const] (auto|scalar|T) x = init; rest...
    size_t lsemi = find_semi(toks, 0);
    if (lsemi < toks.size() && lsemi + 1 < toks.size()) {
      if (auto bnode =
              try_parse_binding_decl(toks.subspan(0, lsemi), cur_params)) {
        for (auto &bn : bnode->bind_names)
          cur_params.push_back(
              (ctx.opt.dialect.year >= 26 && bn == "_") ? string{} : bn);
        bnode->right =
            self_fn(self_fn, toks.subspan(lsemi + 1), depth + 1, cur_params,
                    must_return, can_break, can_continue);
        for (size_t i = 0; i < bnode->bind_names.size(); ++i)
          cur_params.pop_back();
        return bnode->right ? bnode : nullptr;
      }
      if (auto node =
              try_parse_local_decl(toks.subspan(0, lsemi), cur_params)) {
        cur_params.push_back(node->field_name);
        node->right = self_fn(self_fn, toks.subspan(lsemi + 1), depth + 1,
                              cur_params, must_return, can_break, can_continue);
        cur_params.pop_back();
        return node->right ? node : nullptr;
      }
    }
    // Expression statement: expr; [rest...]
    size_t esemi = find_semi(toks, 0);
    if (esemi == 0 || esemi >= toks.size())
      return {};
    auto stmt_toks = toks.subspan(0, esemi);
    auto stmt_expr = DependentValue::parse(ctx, def, stmt_toks, fields, false,
                                           cur_params, allow_this_fields, true,
                                           methods, allow_this, method_pack);
    if (!stmt_expr)
      return {};
    if (esemi + 1 == toks.size()) {
      if (must_return)
        return {};
      auto node = std::make_shared<DependentValue>();
      node->loc = stmt_toks.front().loc;
      node->op = "void_stmt";
      node->left = std::move(stmt_expr);
      return node;
    }
    auto tail = self_fn(self_fn, toks.subspan(esemi + 1), depth + 1, cur_params,
                        must_return, can_break, can_continue);
    if (!tail)
      return {};
    return make_seq_node(stmt_toks.front().loc, std::move(stmt_expr),
                         std::move(tail));
  };
  vector<string> init_params(method_params.begin(), method_params.end());
  return parse_stmt(parse_stmt, body_tokens, 0, init_params,
                    !func_is_void && !allow_deduced, false, false);
}

Result<Expr> DependentValue::substitute(
    Context &ctx, const Template &def, const Scope &scope,
    const vector<TemplateArgument> *bindings, Variable *self, Record *owner,
    const vector<TemplateArgument> *method_bindings,
    const vector<Expr> *method_pack_bindings) const {
  Parser p(ctx, {});
  p.owner = owner;
  p.self = self;
  auto module_prefix_of = [](string_view path) -> string_view {
    if (!path.starts_with("__cf_module_"))
      return {};
    auto end = path.find("::");
    return end == string_view::npos ? string_view{} : path.substr(0, end);
  };
  auto mod_prefix = module_prefix_of(!def.name.empty() ? string_view(def.name)
                                     : owner ? string_view(owner->name)
                                             : string_view{});
  auto form_inner = [&](auto &&self_fn,
                        const DependentValue &node) -> Result<Expr> {
    if (node.is_init)
      return failure("aggregate initializer requires a target type",
                     "E.init.member", node.loc);
    if (node.op == "requires") {
      auto resolve_req_type = [&](const DependentValue::ReqType &rt,
                                  const Loc &rloc) -> Result<Ty> {
        Ty t = nullptr;
        if (rt.type_param) {
          auto index = *rt.type_param;
          if (index >= def.params.size())
            return failure("unbound type template parameter", "E.template",
                           rloc);
          if (bindings && index < bindings->size())
            t = (*bindings)[index].type;
          else if (auto sit = scope.names.find(def.params[index].name);
                   sit != scope.names.end())
            t = sit->second;
        } else if (rt.scalar_type) {
          t = ctx.types[*rt.scalar_type];
        }
        if (!t)
          return failure("unbound type in requirement", "E.template", rloc);
        for (const auto &mem : rt.member_path) {
          auto next = TemplateMatch::member_type(ctx, t, mem, rloc);
          if (!next)
            return next;
          t = *next;
        }
        if (rt.is_const)
          t = ctx.types.qualify(t, true, false);
        if (rt.ref_or_ptr == K::Ptr)
          t = ctx.types.ptr(t);
        else if (rt.ref_or_ptr == K::Ref)
          t = ctx.types.ref(t, false);
        else if (rt.ref_or_ptr == K::RRef)
          t = ctx.types.ref(t, true);
        return t;
      };
      p.scopes = {scope};
      p.ns = def.scope;
      p.template_depth = 1;
      vector<TemplateArgument> local_bindings;
      if (method_bindings)
        local_bindings = *method_bindings;
      for (const auto &rp : node.req_params) {
        auto tr = resolve_req_type(rp.type, rp.loc);
        if (!tr || !*tr || (*tr)->k == K::Void)
          return ctx.literal(node.loc, ctx.types[K::Bool], 0);
        auto *v = ctx.variable(rp.name, *tr, rp.loc, Storage::Parameter);
        v->requirement_parameter = true;
        local_bindings.push_back({nullptr, ctx.use(v, rp.loc)});
      }
      for (const auto &req : node.requirements) {
        if (req.kind == DependentValue::Requirement::Kind::Type) {
          auto tr = resolve_req_type(req.type, req.loc);
          if (!tr)
            return ctx.literal(node.loc, ctx.types[K::Bool], 0);
          continue;
        }
        auto sub = req.expr->substitute(ctx, def, scope, bindings, self, owner,
                                        &local_bindings);
        if (!sub || !*sub)
          return ctx.literal(node.loc, ctx.types[K::Bool], 0);
        if (req.kind == DependentValue::Requirement::Kind::Nested) {
          try {
            auto c = try_constant(ctx, p.boolean(*sub));
            if (!c || !c->bits)
              return ctx.literal(node.loc, ctx.types[K::Bool], 0);
          } catch (const Error &) {
            return ctx.literal(node.loc, ctx.types[K::Bool], 0);
          }
          continue;
        }
        if (!(*sub)->lvalue && !(*sub)->xvalue) {
          try {
            p.complete_class((*sub)->type, req.loc);
          } catch (const Error &) {
            return ctx.literal(node.loc, ctx.types[K::Bool], 0);
          }
        }
        if (req.kind == DependentValue::Requirement::Kind::Compound) {
          if (req.is_noexcept && p.can_throw(*sub))
            return ctx.literal(node.loc, ctx.types[K::Bool], 0);
          if (!req.return_concept.empty()) {
            if (mod_prefix.empty())
              return ctx.literal(node.loc, ctx.types[K::Bool], 0);
            auto full = string(mod_prefix) + "::" + req.return_concept;
            const Template *c = nullptr;
            if (auto it = ctx.generic.find(full); it != ctx.generic.end()) {
              for (auto *t : it->second) {
                if (t->is_concept && !t->owner && !t->partial) {
                  c = t;
                  break;
                }
              }
            }
            if (!c)
              return ctx.literal(node.loc, ctx.types[K::Bool], 0);
            Ty res_t = ((*sub)->lvalue || (*sub)->xvalue)
                           ? ctx.types.ref((*sub)->type, (*sub)->xvalue)
                           : (*sub)->type;
            vector<TemplateArgument> cargs;
            cargs.push_back({res_t});
            for (const auto &a : req.return_concept_args) {
              if (a.type_param) {
                auto index = *a.type_param;
                Ty t = nullptr;
                if (bindings && index < bindings->size())
                  t = (*bindings)[index].type;
                else if (auto sit = scope.names.find(def.params[index].name);
                         sit != scope.names.end())
                  t = sit->second;
                if (!t)
                  return ctx.literal(node.loc, ctx.types[K::Bool], 0);
                cargs.push_back({t});
              } else if (a.scalar_type) {
                cargs.push_back({ctx.types[*a.scalar_type]});
              } else {
                auto val = a.value->substitute(ctx, def, scope, bindings, self,
                                               owner, &local_bindings);
                if (!val)
                  return ctx.literal(node.loc, ctx.types[K::Bool], 0);
                cargs.push_back({(*val)->type, *val});
              }
            }
            try {
              Expr ok =
                  p.apply_variable(*c, req.loc, TemplateArguments(cargs), p, 0);
              auto cv = try_constant(ctx, p.boolean(ok));
              if (!cv || !cv->bits)
                return ctx.literal(node.loc, ctx.types[K::Bool], 0);
            } catch (const Error &) {
              return ctx.literal(node.loc, ctx.types[K::Bool], 0);
            }
          }
        }
      }
      return ctx.literal(node.loc, ctx.types[K::Bool], 1);
    }
    if (node.op == "concept" && !node.concept_name.empty()) {
      if (mod_prefix.empty())
        return failure("unresolved concept '" + node.concept_name + "'",
                       "E.lookup.name", node.loc);
      auto full = string(mod_prefix) + "::" + node.concept_name;
      auto it = ctx.generic.find(full);
      const Template *c = nullptr;
      if (it != ctx.generic.end()) {
        for (auto *t : it->second) {
          if (t->is_concept && !t->owner && !t->partial) {
            c = t;
            break;
          }
        }
      }
      if (!c)
        return failure("unresolved concept '" + node.concept_name + "'",
                       "E.lookup.name", node.loc);
      vector<TemplateArgument> args;
      args.reserve(node.concept_args.size());
      for (auto &a : node.concept_args) {
        if (a.type_param) {
          auto index = *a.type_param;
          if (index >= def.params.size())
            return failure("unbound type template parameter", "E.template",
                           node.loc);
          Ty t = nullptr;
          if (bindings && index < bindings->size())
            t = (*bindings)[index].type;
          else if (auto sit = scope.names.find(def.params[index].name);
                   sit != scope.names.end())
            t = sit->second;
          if (!t)
            return failure("unbound type template parameter", "E.template",
                           node.loc);
          args.push_back({t});
        } else if (a.scalar_type) {
          args.push_back({ctx.types[*a.scalar_type]});
        } else if (a.decltype_expr) {
          auto val = self_fn(self_fn, *a.decltype_expr);
          if (!val)
            return val;
          Expr e = *val;
          Ty t = nullptr;
          if (!e->parenthesized &&
              ((e->kind == N::Name && e->lvalue) || e->kind == N::Field))
            t = e->var->type;
          else if (!e->parenthesized && e->kind == N::Function && e->type)
            t = e->type;
          else if (!e->type)
            return failure("decltype of unresolved overloaded function",
                           "E.type.decltype", node.loc);
          else if (e->lvalue || e->xvalue)
            t = ctx.types.ref(e->type, e->xvalue);
          else
            t = e->type;
          args.push_back({t});
        } else {
          auto val = self_fn(self_fn, *a.value);
          if (!val)
            return val;
          args.push_back({(*val)->type, *val});
        }
      }
      try {
        return p.apply_variable(*c, node.loc, TemplateArguments(args), p, 0);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (node.op == "::" && node.type_query_param && !node.field_name.empty()) {
      auto index = *node.type_query_param;
      if (index >= def.params.size())
        return failure("unbound type template parameter", "E.template",
                       node.loc);
      Ty t = nullptr;
      if (bindings && index < bindings->size())
        t = (*bindings)[index].type;
      else if (auto it = scope.names.find(def.params[index].name);
               it != scope.names.end())
        t = it->second;
      if (!t)
        return failure("unbound type template parameter", "E.template",
                       node.loc);
      try {
        p.complete_class(t, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
      if (!t->object() || t->incomplete())
        return failure("qualified member requires a complete class type",
                       "E.template", node.loc);
      Variable *found = nullptr;
      std::unordered_set<const Record *> visited;
      vector<Record *> queue{t->record};
      visited.insert(t->record);
      for (size_t qi = 0; qi < queue.size(); ++qi) {
        Record *rec = queue[qi];
        auto it = ctx.globals.find(rec->name + "::" + node.field_name);
        if (it != ctx.globals.end()) {
          Variable *v = it->second;
          if (!v->owner || v->storage == Storage::Global ||
              v->storage == Storage::Enumerator) {
            if (found && found != v)
              return failure("ambiguous qualified member '" + node.field_name +
                                 "'",
                             "E.lookup.ambiguous", node.loc);
            found = v;
            continue;
          }
        }
        for (auto *base : rec->bases) {
          if (base && base->type && base->type->record &&
              visited.insert(base->type->record).second)
            queue.push_back(base->type->record);
        }
      }
      if (!found)
        return failure("unresolved qualified member '" + node.field_name + "'",
                       "E.lookup.name", node.loc);
      return ctx.use(found, node.loc);
    }
    if ((node.op == "." || node.op == "->") && node.left &&
        node.is_member_call && !node.callee_name.empty()) {
      auto base = self_fn(self_fn, *node.left);
      if (!base)
        return base;
      Args eval_args;
      eval_args.reserve(node.call_args.size());
      for (auto &a : node.call_args) {
        auto formed_arg = self_fn(self_fn, *a);
        if (!formed_arg)
          return formed_arg;
        eval_args.push_back(*formed_arg);
      }
      try {
        Expr target = *base;
        if (node.op == "->")
          target = p.deref(p.arrow_pointer(target, node.loc), node.loc);
        if (target->type && target->type->object())
          p.complete_class(target->type, node.loc);
        return p.call(p.member(target, node.callee_name, node.loc, false, true),
                      std::move(eval_args), node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                       node.loc);
      }
    }
    if ((node.op == "." || node.op == "->") && node.left &&
        !node.field_name.empty()) {
      auto base = self_fn(self_fn, *node.left);
      if (!base)
        return base;
      try {
        Expr target = *base;
        if (node.op == "->")
          target = p.deref(p.arrow_pointer(target, node.loc), node.loc);
        if (target->type && target->type->object())
          p.complete_class(target->type, node.loc);
        return p.member(target, node.field_name, node.loc, false, true);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                       node.loc);
      }
    }
    if (node.op == "[]" && node.left && node.right) {
      auto base = self_fn(self_fn, *node.left);
      if (!base)
        return base;
      auto idx = self_fn(self_fn, *node.right);
      if (!idx)
        return idx;
      try {
        if ((*base)->type && (*base)->type->object())
          return p.call(p.member(*base, "operator[]", node.loc, false, false),
                        {*idx}, node.loc);
        auto res = p.deref(p.binary("+", *base, *idx, node.loc), node.loc);
        res->text = "[]";
        return res;
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                       node.loc);
      }
    }
    if (node.op == "this") {
      if (!self)
        return failure(
            "invalid use of 'this' outside a non-static member function",
            "E.sema", node.loc);
      return ctx.use(self, node.loc);
    }
    if (!node.field_name.empty()) {
      if (!self || !owner)
        return failure("unresolved member '" + node.field_name +
                           "' in default member initializer",
                       "E.init.member", node.loc);
      try {
        return p.member(p.unary("*", ctx.use(self, node.loc), node.loc),
                        node.field_name, node.loc, false);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                       node.loc);
      }
    }
    if (!node.object_name.empty()) {
      if (mod_prefix.empty())
        return failure("unresolved module object '" + node.object_name + "'",
                       "E.init.member", node.loc);
      auto full = string(mod_prefix) + "::" + node.object_name;
      auto it = ctx.globals.find(full);
      if (it == ctx.globals.end() || it->second->storage != Storage::Global ||
          it->second->is_static || it->second->owner)
        return failure("unresolved module object '" + node.object_name + "'",
                       "E.init.member", node.loc);
      return ctx.use(it->second, node.loc);
    }
    if (!node.callee_name.empty() && node.is_member_call) {
      if (!owner)
        return failure("member call '" + node.callee_name +
                           "' requires a class owner",
                       "E.init.member", node.loc);
      if (self) {
        Args eval_args;
        eval_args.reserve(node.call_args.size());
        for (auto &a : node.call_args) {
          auto formed_arg = self_fn(self_fn, *a);
          if (!formed_arg)
            return formed_arg;
          eval_args.push_back(*formed_arg);
        }
        try {
          Expr obj = p.unary("*", ctx.use(self, node.loc), node.loc);
          return p.call(p.member(obj, node.callee_name, node.loc, false, true),
                        std::move(eval_args), node.loc);
        } catch (const Error &e) {
          return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                         node.loc);
        }
      }
      Args eval_args;
      eval_args.reserve(node.call_args.size());
      for (auto &a : node.call_args) {
        auto formed_arg = self_fn(self_fn, *a);
        if (!formed_arg)
          return formed_arg;
        eval_args.push_back(*formed_arg);
      }
      Overloads cands;
      std::unordered_set<const Record *> visited;
      vector<Record *> queue{owner};
      visited.insert(owner);
      for (size_t qi = 0; qi < queue.size() && cands.empty(); ++qi) {
        Record *rec = queue[qi];
        auto full = rec->name + "::" + node.callee_name;
        if (auto it = ctx.overloads.find(full); it != ctx.overloads.end()) {
          for (auto *cand : it->second)
            if (cand->owner == rec && cand->is_static && !cand->local &&
                !cand->variadic && !cand->is_deleted && !cand->ctor &&
                !cand->dtor)
              cands.push_back(cand);
        }
        if (cands.empty()) {
          for (auto *base : rec->bases)
            if (base && base->type && base->type->record &&
                visited.insert(base->type->record).second)
              queue.push_back(base->type->record);
        }
      }
      if (cands.empty())
        return failure("unresolved member function '" + node.callee_name + "'",
                       "E.init.member", node.loc);
      try {
        auto *f =
            p.resolve(cands, eval_args, nullptr, node.loc, node.callee_name);
        return p.invoke(f, std::move(eval_args), nullptr, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                       node.loc);
      }
    }
    if (!node.callee_name.empty()) {
      if (mod_prefix.empty())
        return failure("unresolved module function '" + node.callee_name + "'",
                       "E.init.member", node.loc);
      auto full = string(mod_prefix) + "::" + node.callee_name;
      Args eval_args;
      eval_args.reserve(node.call_args.size());
      for (auto &a : node.call_args) {
        auto formed_arg = self_fn(self_fn, *a);
        if (!formed_arg)
          return formed_arg;
        eval_args.push_back(*formed_arg);
      }
      if (node.callee_template_args.empty() && !ctx.generic.contains(full)) {
        auto it = ctx.overloads.find(full);
        if (it != ctx.overloads.end() && it->second.size() == 1) {
          auto *f = it->second.front();
          if (f->owner || f->local || f->variadic || f->is_deleted)
            return failure("invalid module function '" + node.callee_name + "'",
                           "E.init.member", node.loc);
          if (f->params.size() != eval_args.size())
            return failure("argument count mismatch calling '" +
                               node.callee_name + "'",
                           "E.init.member", node.loc);
          return p.invoke(f, std::move(eval_args), nullptr, node.loc);
        }
      }
      try {
        Overloads set;
        if (!node.callee_template_args.empty()) {
          vector<TemplateArgument> targs;
          targs.reserve(node.callee_template_args.size());
          for (auto &a : node.callee_template_args) {
            if (a.type_param) {
              auto idx = *a.type_param;
              if (idx >= def.params.size())
                return failure("unbound type template parameter", "E.template",
                               node.loc);
              Ty t = nullptr;
              if (bindings && idx < bindings->size())
                t = (*bindings)[idx].type;
              else if (auto sit = scope.names.find(def.params[idx].name);
                       sit != scope.names.end())
                t = sit->second;
              if (!t)
                return failure("unbound type template parameter", "E.template",
                               node.loc);
              targs.push_back({t});
            } else if (a.scalar_type) {
              targs.push_back({ctx.types[*a.scalar_type]});
            } else {
              auto val = self_fn(self_fn, *a.value);
              if (!val)
                return val;
              targs.push_back({(*val)->type, *val});
            }
          }
          set = p.specialize(full, TemplateArguments(std::move(targs)),
                             eval_args, node.loc);
        } else {
          set = p.functions(full, eval_args, node.loc);
        }
        auto *chosen =
            p.resolve(set, eval_args, nullptr, node.loc, node.callee_name);
        return p.invoke(chosen, std::move(eval_args), nullptr, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.init.member" : e.code,
                       node.loc);
      }
    }
    if (node.op == "fold" && node.fold_pack && node.fold_is_method_pack &&
        node.left) {
      if (!method_pack_bindings)
        return failure("unbound method parameter pack", "E.template.pack",
                       node.loc);
      Expr init_expr = nullptr;
      if (node.right) {
        auto r = self_fn(self_fn, *node.right);
        if (!r)
          return r;
        init_expr = *r;
      }
      if (method_pack_bindings->empty()) {
        if (init_expr)
          return init_expr;
        if (node.fold_op == "&&")
          return ctx.literal(node.loc, ctx.types[K::Bool], 1);
        if (node.fold_op == "||")
          return ctx.literal(node.loc, ctx.types[K::Bool], 0);
        return failure("empty unary fold expression", "E.template.fold",
                       node.loc);
      }
      vector<Expr> elems;
      elems.reserve(method_pack_bindings->size());
      auto mp_idx = *node.fold_pack;
      for (const auto &pe : *method_pack_bindings) {
        vector<TemplateArgument> local_mb;
        if (method_bindings)
          local_mb = *method_bindings;
        if (mp_idx >= local_mb.size())
          local_mb.resize(mp_idx + 1);
        local_mb[mp_idx] = {nullptr, pe};
        auto ev = node.left->substitute(ctx, def, scope, bindings, self, owner,
                                        &local_mb, method_pack_bindings);
        if (!ev)
          return ev;
        elems.push_back(*ev);
      }
      try {
        if (!node.fold_right) {
          Expr acc = init_expr ? init_expr : elems.front();
          size_t start = init_expr ? 0 : 1;
          for (size_t i = start; i < elems.size(); ++i)
            acc = p.binary(node.fold_op, acc, elems[i], node.loc);
          return acc;
        } else {
          Expr acc = init_expr ? init_expr : elems.back();
          size_t count_e = init_expr ? elems.size() : elems.size() - 1;
          for (size_t i = count_e; i > 0; --i)
            acc = p.binary(node.fold_op, elems[i - 1], acc, node.loc);
          return acc;
        }
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (node.op == "fold" && node.fold_pack && node.left) {
      auto p_idx = *node.fold_pack;
      if (p_idx >= def.params.size())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      const auto &param = def.params[p_idx];
      auto pit = scope.packs.find(param.name);
      if (pit == scope.packs.end())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      Expr init_expr = nullptr;
      if (node.right) {
        auto r = self_fn(self_fn, *node.right);
        if (!r)
          return r;
        init_expr = *r;
      }
      const auto &enames = pit->second.names;
      if (enames.empty()) {
        if (init_expr)
          return init_expr;
        if (node.fold_op == "&&")
          return ctx.literal(node.loc, ctx.types[K::Bool], 1);
        if (node.fold_op == "||")
          return ctx.literal(node.loc, ctx.types[K::Bool], 0);
        return failure("empty unary fold expression", "E.template.fold",
                       node.loc);
      }
      vector<Expr> elems;
      elems.reserve(enames.size());
      for (const auto &ename : enames) {
        Scope elem_scope = scope;
        vector<TemplateArgument> elem_bindings;
        if (bindings)
          elem_bindings = *bindings;
        if (param.type) {
          auto nit = scope.names.find(ename);
          if (nit == scope.names.end() || !nit->second)
            return failure("unbound type pack element", "E.template.pack",
                           node.loc);
          elem_scope.names[param.name] = nit->second;
          if (bindings && p_idx < elem_bindings.size())
            elem_bindings[p_idx].type = nit->second;
        } else {
          auto vit = scope.vars.find(ename);
          if (vit == scope.vars.end() || !vit->second || !vit->second->folded)
            return failure("unbound value pack element", "E.template.pack",
                           node.loc);
          elem_scope.vars[param.name] = vit->second;
          if (bindings && p_idx < elem_bindings.size())
            elem_bindings[p_idx].value = vit->second->folded;
        }
        auto ev = node.left->substitute(ctx, def, elem_scope,
                                        bindings ? &elem_bindings : nullptr,
                                        self, owner, method_bindings);
        if (!ev)
          return ev;
        elems.push_back(*ev);
      }
      try {
        if (!node.fold_right) {
          Expr acc = init_expr ? init_expr : elems.front();
          size_t start = init_expr ? 0 : 1;
          for (size_t i = start; i < elems.size(); ++i)
            acc = p.binary(node.fold_op, acc, elems[i], node.loc);
          return acc;
        } else {
          Expr acc = init_expr ? init_expr : elems.back();
          size_t count_e = init_expr ? elems.size() : elems.size() - 1;
          for (size_t i = count_e; i > 0; --i)
            acc = p.binary(node.fold_op, elems[i - 1], acc, node.loc);
          return acc;
        }
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (node.pack_index_param && node.pack_index_is_method && node.left) {
      if (!method_pack_bindings)
        return failure("unbound method parameter pack", "E.template.pack",
                       node.loc);
      auto idx_res = self_fn(self_fn, *node.left);
      if (!idx_res)
        return idx_res;
      auto c = try_constant(ctx, *idx_res);
      if (!c || !(*idx_res)->type || !(*idx_res)->type->plain->integral())
        return failure("pack index must be an integral constant expression",
                       "E.template.pack", node.loc);
      if ((ir::sign((*idx_res)->type->ir_type()) && int64_t(c->bits) < 0) ||
          c->bits >= method_pack_bindings->size())
        return failure("pack index out of range", "E.template.pack", node.loc);
      return (*method_pack_bindings)[c->bits];
    }
    if (node.pack_index_param && node.left) {
      auto p_idx = *node.pack_index_param;
      if (p_idx >= def.params.size())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      auto pit = scope.packs.find(def.params[p_idx].name);
      if (pit == scope.packs.end())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      auto idx_res = self_fn(self_fn, *node.left);
      if (!idx_res)
        return idx_res;
      auto c = try_constant(ctx, *idx_res);
      if (!c || !(*idx_res)->type || !(*idx_res)->type->plain->integral())
        return failure("pack index must be an integral constant expression",
                       "E.template.pack", node.loc);
      if ((ir::sign((*idx_res)->type->ir_type()) && int64_t(c->bits) < 0) ||
          c->bits >= pit->second.names.size())
        return failure("pack index out of range", "E.template.pack", node.loc);
      auto vit = scope.vars.find(pit->second.names[c->bits]);
      if (vit == scope.vars.end() || !vit->second || !vit->second->folded)
        return failure("unbound value pack element", "E.template.pack",
                       node.loc);
      return vit->second->folded;
    }
    if (node.pack_size_method_param) {
      if (!method_pack_bindings)
        return failure("unbound method parameter pack", "E.template.pack",
                       node.loc);
      auto e = ctx.literal(node.loc, ctx.types.size_type(),
                           method_pack_bindings->size());
      e->integer_literal = false;
      return e;
    }
    if (node.pack_size_param) {
      auto index = *node.pack_size_param;
      if (index >= def.params.size())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      auto it = scope.packs.find(def.params[index].name);
      if (it == scope.packs.end())
        return failure("unbound parameter pack", "E.template.pack", node.loc);
      auto e =
          ctx.literal(node.loc, ctx.types.size_type(), it->second.names.size());
      e->integer_literal = false;
      return e;
    }
    if ((node.op == "sizeof" || node.op == "alignof") && node.cast_kind) {
      Ty t = ctx.types[*node.cast_kind];
      auto e = ctx.literal(node.loc, ctx.types.size_type(),
                           node.op == "sizeof" ? t->size() : t->align());
      e->integer_literal = false;
      return e;
    }
    if (node.op == "sizeof-expr" && node.left) {
      auto sub = self_fn(self_fn, *node.left);
      if (!sub)
        return sub;
      Ty t = (*sub)->type;
      if (t && t->ref())
        t = t->elem;
      try {
        p.complete_class(t, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
      if (!t || t->k == K::Void || t->k == K::Fn || t->incomplete())
        return failure("sizeof requires a complete object type", "E.template",
                       node.loc);
      auto e = ctx.literal(node.loc, ctx.types.size_type(), t->size());
      e->integer_literal = false;
      return e;
    }
    if (node.type_query_param) {
      auto index = *node.type_query_param;
      if (index >= def.params.size())
        return failure("unbound type template parameter", "E.template",
                       node.loc);
      auto it = scope.names.find(def.params[index].name);
      if (it == scope.names.end() || !it->second)
        return failure("unbound type template parameter", "E.template",
                       node.loc);
      Ty t = it->second;
      if (t->ref())
        t = t->elem;
      if (node.op == "alignof")
        while (t && t->array())
          t = t->elem;
      try {
        p.complete_class(t, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
      if (!t || t->incomplete())
        return failure(node.op + " requires a complete type", "E.template",
                       node.loc);
      auto e = ctx.literal(node.loc, ctx.types.size_type(),
                           node.op == "sizeof" ? t->size() : t->align());
      e->integer_literal = false;
      return e;
    }
    if (node.method_param) {
      auto index = *node.method_param;
      if (!method_bindings || index >= method_bindings->size() ||
          !(*method_bindings)[index].value)
        return failure("unbound method parameter", "E.template", node.loc);
      return (*method_bindings)[index].value;
    }
    if (node.parameter) {
      auto index = *node.parameter;
      Expr value = nullptr;
      if (bindings) {
        if (index < bindings->size())
          value = (*bindings)[index].value;
      } else {
        auto it = scope.vars.find(def.params[index].name);
        if (it != scope.vars.end())
          value = it->second->folded;
      }
      if (!value)
        return failure("unbound constant template parameter", "E.template",
                       node.loc);
      return value;
    }
    if (!node.left) {
      if (node.literal_kind == K::Enum) {
        if (!node.enum_type)
          return failure("unresolved enumeration constant in template pattern",
                         "E.template", node.loc);
        auto e = ctx.literal(node.loc, node.enum_type, node.literal);
        e->integer_literal = false;
        return e;
      }
      auto e =
          ctx.literal(node.loc, ctx.types[node.literal_kind], node.literal);
      e->integer_literal = node.literal_kind != K::Bool &&
                           node.literal_kind != K::Null &&
                           !DependentValue::real_kind(node.literal_kind);
      return e;
    }
    if (node.op == "decay_copy" && node.left) {
      auto inner = self_fn(self_fn, *node.left);
      if (!inner)
        return inner;
      try {
        Ty target = ctx.types.decay((*inner)->type);
        return p.initialize(target, *inner);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (node.op == "cast" && node.left) {
      auto inner = self_fn(self_fn, *node.left);
      if (!inner)
        return inner;
      Ty target = nullptr;
      if (node.cast_param) {
        auto index = *node.cast_param;
        if (index >= def.params.size())
          return failure("unbound type template parameter", "E.template",
                         node.loc);
        auto it = scope.names.find(def.params[index].name);
        if (it == scope.names.end() || !it->second)
          return failure("unbound type template parameter", "E.template",
                         node.loc);
        target = it->second;
        try {
          p.complete_class(target, node.loc);
        } catch (const Error &e) {
          return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                         node.loc);
        }
        if (target->incomplete() || target->ref() ||
            (!target->scalar() && !target->object()))
          return failure("invalid cast target type", "E.template", node.loc);
      } else if (node.cast_kind == K::Enum) {
        if (!node.enum_type)
          return failure("unresolved enumeration type in cast", "E.template",
                         node.loc);
        target = node.enum_type;
      } else if (node.cast_kind) {
        target = ctx.types[*node.cast_kind];
      } else {
        return failure("invalid cast target type", "E.template", node.loc);
      }
      try {
        return p.named_cast(Token{Kind::Id, "static_cast", node.loc}, *inner,
                            target);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.cast.static" : e.code,
                       node.loc);
      }
    }
    if (node.op == "?:" && node.left && node.right && node.third) {
      auto cond = self_fn(self_fn, *node.left);
      if (!cond)
        return cond;
      auto yes = self_fn(self_fn, *node.right);
      if (!yes)
        return yes;
      auto no = self_fn(self_fn, *node.third);
      if (!no)
        return no;
      try {
        return p.conditional(*cond, *yes, *no, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (DependentValue::assign_op(node.op) && node.left && node.right) {
      auto lhs = self_fn(self_fn, *node.left);
      if (!lhs)
        return lhs;
      auto rhs = self_fn(self_fn, *node.right);
      if (!rhs)
        return rhs;
      try {
        return p.assign(node.op, *lhs, *rhs, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (DependentValue::update_op(node.op) && node.left && !node.right) {
      auto lhs = self_fn(self_fn, *node.left);
      if (!lhs)
        return lhs;
      bool is_post = node.op.starts_with("post");
      string_view sym = (node.op == "++" || node.op == "post++") ? "++" : "--";
      try {
        return p.unary(string(sym), *lhs, node.loc, is_post);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    auto left = self_fn(self_fn, *node.left);
    if (!left)
      return left;
    if (!node.right) {
      try {
        return p.unary(node.op, *left, node.loc);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    auto right = self_fn(self_fn, *node.right);
    if (!right)
      return right;
    try {
      return p.binary(node.op, *left, *right, node.loc);
    } catch (const Error &e) {
      return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                     node.loc);
    }
  };
  auto form = [&](auto &&self_fn, const DependentValue &node) -> Result<Expr> {
    auto res = form_inner(self_fn, node);
    if (res && *res && node.parenthesized)
      (*res)->parenthesized = true;
    return res;
  };
  return form(form, *this);
}
} // namespace cf::front
