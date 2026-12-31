#include "front/constraints.hpp"
#include "front/dependent.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <cctype>
#include <climits>

namespace cf::front {
namespace {
// A template template parameter has no qualified entity name while its
// head is parsed. Its lexical scope still identifies the owning module.
string_view value_module(const Template &def, const Record *owner = nullptr) {
  auto prefix = [](string_view path) {
    return path.starts_with("__cf_module_") ? path.substr(0, path.find("::"))
                                            : string_view{};
  };
  auto name = prefix(def.name);
  if (name.empty() && owner)
    name = prefix(owner->name);
  return name.empty() ? prefix(def.scope) : name;
}
} // namespace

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

// Keep the field envelope used by existing declaration images. Empty
// lists have no expression. A single unbraced clause in T x{v} can be
// represented by v alone. Nested and designated clauses retain their list.
Json DependentValue::member_initializer() const {
  Json init{{"brace", direct_init}};
  if (is_init && elements.empty())
    init["value_init"] = true;
  else if (direct_init && elements.size() == 1 && !designated() &&
           !elements.front().value->is_init)
    init["expression"] = elements.front().value->json();
  else
    init["expression"] = json(true);
  return init;
}

std::optional<DependentValue::LocalType>
DependentValue::LocalType::parse(const Template &def, std::span<const Token> ts,
                                 PackExpansion *expansion) {
  DependentValue::LocalType rt;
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
    auto tp = std::ranges::find(def.params, ts[0].text, &TemplateParam::name);
    if (tp != def.params.end() && tp->type && (!tp->pack || expansion) &&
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
      if (tp->pack)
        expansion->add(*rt.type_param);
      return rt;
    }
  }
  if (auto sk = DependentValue::parse_scalar_type(ts); sk && *sk != K::Null) {
    rt.scalar_type = *sk;
    return rt;
  }
  return {};
}

Json DependentValue::LocalType::json() const {
  Json tr;
  if (type_param) {
    tr["kind"] = "type-parameter";
    tr["index"] = int(*type_param);
  } else {
    tr["kind"] = "scalar";
    tr["type"] = scalar_name(*scalar_type);
  }
  if (!member_path.empty()) {
    Json::Array ms;
    for (const auto &m : member_path)
      ms.emplace_back(m);
    tr["members"] = std::move(ms);
  }
  if (is_const)
    tr["const"] = true;
  if (ref_or_ptr != K::Void)
    tr["ref"] = ref_or_ptr == K::Ptr   ? "pointer"
                : ref_or_ptr == K::Ref ? "lvalue"
                                       : "rvalue";
  return tr;
}

Json DependentValue::json(bool field_initializer) const {
  auto site = loc;
  site.site = 0;
  Json result{{"location", site.json()}};
  // Keep each component separate in the image. An unqualified member
  // keeps its original string representation.
  auto member_name = [](const string &name) -> Json {
    if (!name.contains("::"))
      return name;
    Json::Array path;
    size_t start = 0;
    for (;;) {
      auto end = name.find("::", start);
      path.emplace_back(name.substr(start, end - start));
      if (end == string::npos)
        return path;
      start = end + 2;
    }
  };
  auto local_type = [&] {
    if (let_self)
      result["self"] = true;
    else if (cast_param)
      result["index"] = int(*cast_param);
    else if (cast_kind)
      result["type"] = scalar_name(*cast_kind);
    else if (type_query)
      result["target"] = type_image(type_query);
  };
  if (lambda) {
    result["kind"] = "lambda";
    if (lambda->enclosing_types)
      result["enclosing_types"] = int(lambda->enclosing_types);
    Json::Array head;
    for (auto &name : lambda->template_parameters)
      head.emplace_back(name);
    result["template_parameters"] = std::move(head);
    result["capture_default"] = lambda->capture_default;
    if (lambda->captures_this)
      result["host"] = lambda->copy_this ? "copy" : "pointer";
    Json::Array captures;
    for (size_t i = 0; i < lambda->captures.size(); ++i) {
      auto &cap = lambda->captures[i];
      auto loc = cap.loc;
      loc.site = 0;
      captures.emplace_back(Json{{"name", cap.name},
                                 {"location", loc.json()},
                                 {"ref", cap.by_ref},
                                 {"initialized", cap.initialized},
                                 {"value", call_args[i]->json()}});
    }
    result["captures"] = std::move(captures);
    Json::Array parameters;
    for (auto &param : lambda->parameters) {
      auto loc = param.loc;
      loc.site = 0;
      parameters.emplace_back(Json{{"name", param.name},
                                   {"location", loc.json()},
                                   {"type", param.type.json()}});
    }
    result["parameters"] = std::move(parameters);
    if (type_query)
      result["result"] = type_image(type_query).at("pattern");
    else if (lambda->result)
      result["result"] = lambda->result->json();
    else
      result["deduced_result"] =
          lambda->deduced_result == DeducedType::DecltypeAuto ? "decltype(auto)"
                                                              : "auto";
    result["static"] = lambda->is_static;
    result["mutable"] = lambda->is_mutable;
    result["consteval"] = lambda->is_consteval;
    result["noexcept"] = lambda->is_noexcept;
    if (right)
      result["condition"] = right->json();
    result["body"] = left->json();
  } else if (op == "invoke") {
    result["kind"] = "invoke";
    result["target"] = left->json();
    Json::Array args;
    for (auto &arg : call_args)
      args.push_back(arg->json());
    result["arguments"] = std::move(args);
  } else if (is_destruction()) {
    result["kind"] = op == ".~" ? "dot-destroy" : "arrow-destroy";
    result["object"] = left->json();
    result["qualified"] = qualified_destroy;
    if (type_query)
      result["type"] = type_image(type_query);
    else
      result["index"] = int(*type_query_param);
  } else if (op == "::" && (type_query_param || type_query) &&
             !field_name.empty()) {
    result["kind"] = "type-member";
    if (type_query)
      result["type"] = type_image(type_query);
    else
      result["index"] = int(*type_query_param);
    result["name"] = field_name;
  } else if (op == "requires") {
    Json::Array ps;
    for (const auto &rp : req_params) {
      auto rloc = rp.loc;
      rloc.site = 0;
      ps.push_back({{"name", rp.name},
                    {"location", rloc.json()},
                    {"type", rp.type_pattern ? type_image(rp.type_pattern)
                                             : rp.type.json()}});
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
        rr["type"] =
            req.type_pattern ? type_image(req.type_pattern) : req.type.json();
      } else if (req.kind == Requirement::Kind::Nested) {
        rr["kind"] = "nested";
        rr["expression"] = req.expr->json();
      } else {
        rr["kind"] = "compound";
        rr["expression"] = req.expr->json();
        if (req.is_noexcept)
          rr["noexcept"] = true;
        if (!req.return_concept.empty()) {
          if (req.return_concept.parameter)
            rr["concept_parameter"] = int64_t(*req.return_concept.parameter);
          else
            rr["concept"] = req.return_concept.name;
          Json::Array cargs;
          for (const auto &a : req.return_concept_args)
            cargs.push_back(a.json());
          rr["concept_args"] = std::move(cargs);
        }
      }
      rs.push_back(std::move(rr));
    }
    result["kind"] = "requires";
    result["parameters"] = std::move(ps);
    result["requirements"] = std::move(rs);
  } else if (op == "template-id" && !value_template.empty()) {
    Json::Array args;
    for (auto &a : value_arguments)
      args.push_back(a.json());
    result["kind"] = value_template.kind == TemplateKind::Variable
                         ? "variable-template-id"
                         : "concept-id";
    if (value_template.parameter)
      result["parameter"] = int64_t(*value_template.parameter);
    else
      result["name"] = value_template.name;
    result["arguments"] = std::move(args);
  } else if ((op == "." || op == "->") && left && is_member_call &&
             !callee_name.empty()) {
    Json::Array args;
    for (auto &a : call_args)
      args.push_back(a->json());
    result["kind"] = op == "." ? "dot-call" : "arrow-call";
    result["object"] = left->json();
    result["callee"] = member_name(callee_name);
    result["arguments"] = std::move(args);
  } else if ((op == "." || op == "->") && left && !field_name.empty()) {
    result["kind"] = op == "." ? "member" : "arrow";
    result["object"] = left->json();
    result["name"] = member_name(field_name);
  } else if (expansion && left) {
    result["kind"] = op;
    auto describe = [](Json &out, PackExpansion::Slot slot) {
      out["pack"] = int(slot.index);
      if (slot.method)
        out["method_pack"] = true;
    };
    if (expansion->slots.size() == 1) {
      describe(result, expansion->slots.front());
    } else {
      Json::Array packs;
      for (auto slot : expansion->slots)
        describe(packs.emplace_back(), slot);
      result["packs"] = std::move(packs);
    }
    result["pattern"] = left->json();
    if (op == "fold") {
      result["operator"] = fold_op;
      result["right_fold"] = fold_right;
      if (right)
        result["init"] = right->json();
    }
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
  } else if (op == "local-alias" && type_query && right) {
    result["kind"] = op;
    result["name"] = field_name;
    result["target"] = type_image(type_query);
    result["body"] = right->json();
  } else if (type_query && (op == "sizeof" || op == "alignof")) {
    result["kind"] = op + "-type";
    result["type"] = type_image(type_query);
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
  } else if ((op == "let" || op == "let_constexpr") && right &&
             !field_name.empty()) {
    result["kind"] = op == "let_constexpr" ? "let-constexpr" : "let";
    result["name"] = field_name;
    local_type();
    if (let_const)
      result["const"] = true;
    if (let_decl == K::Ref)
      result["decl"] = "lvalue";
    else if (let_decl == K::RRef)
      result["decl"] = "rvalue";
    else if (let_decl == K::Ptr)
      result["decl"] = "ptr";
    if (left)
      result["init"] = left->json();
    else if (call_args.empty())
      result["default"] = true;
    else {
      Json::Array arguments;
      for (auto &arg : call_args)
        arguments.push_back(arg->json());
      result["arguments"] = std::move(arguments);
    }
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
      local_type();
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
  } else if (string_bytes) {
    result["kind"] = "string-literal";
    result["type"] = integral_name(literal_kind);
    result["bytes"] = hex_bytes(*string_bytes);
  } else if (!object_name.empty()) {
    result["kind"] = "object";
    result["name"] = object_name;
  } else if (is_init) {
    Json::Array elems;
    for (auto &e : elements) {
      if (e.designator.empty()) {
        elems.push_back(e.value->json());
        continue;
      }
      auto name_loc = e.loc;
      name_loc.site = 0;
      elems.push_back(Json{{"name", e.designator},
                           {"location", name_loc.json()},
                           {"value", e.value->json()}});
    }
    result["kind"] = designated() ? "designated-init" : "init";
    if (direct_init && !field_initializer)
      result["direct"] = true;
    result["elements"] = std::move(elems);
  } else if (op == "function-id") {
    result["kind"] = "function-id";
    result["name"] = callee_name;
    result["overload"] = int64_t(callee_index);
  } else if (!callee_name.empty()) {
    Json::Array args;
    for (auto &a : call_args)
      args.push_back(a->json());
    result["kind"] = is_member_call ? "member-call" : "call";
    result["callee"] = callee_name;
    if (callee_index)
      result["overload"] = int64_t(callee_index);
    if (call_lookup != CallLookup::Qualified)
      result["unqualified"] = true;
    if (call_lookup == CallLookup::AdlOnly)
      result["adl_only"] = true;
    if (!callee_paths.empty())
      result["lookup_paths"] =
          Json::Array(callee_paths.begin(), callee_paths.end());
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
  } else if (!left && op.empty()) {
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
    } else if (!is_character && literal_kind == K::Int &&
               literal <= uint64_t(INT32_MAX)) {
      result["kind"] = "integer";
      result["value"] = int(literal);
    } else {
      result["kind"] = is_character ? "character" : "integer";
      result["type"] = integral_name(literal_kind);
      result["value"] = signed_kind(literal_kind) ? to_string(int64_t(literal))
                                                  : to_string(literal);
    }
  } else if (op == "decay_copy" && left) {
    result["kind"] = "decay-copy";
    result["value"] = left->json();
  } else if (op == "cast" && (functional_cast || left)) {
    result["kind"] = "cast";
    if (functional_cast)
      result["functional"] = true;
    if (type_query)
      result["target"] = type_image(type_query);
    else if (cast_param)
      result["index"] = int(*cast_param);
    else if (cast_kind == K::Enum)
      result["enum_type"] = enum_name;
    else if (cast_kind == K::Void)
      result["type"] = "void";
    else
      result["type"] = scalar_name(*cast_kind);
    if (left)
      result["value"] = left->json();
    else {
      Json::Array args;
      for (auto &a : call_args)
        args.push_back(a->json());
      result["arguments"] = std::move(args);
    }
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
  if (callee_template_args) {
    Json::Array targs;
    for (auto &a : *callee_template_args)
      targs.push_back(a.json());
    result["template_args"] = std::move(targs);
  }
  if (parenthesized)
    result["parenthesized"] = true;
  return result;
}

bool DependentValue::fold_operator(string_view op) {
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
    if (t->qualified_function())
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
  if (param.value_pattern)
    return true;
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

bool DependentValue::resolve_value_name(Parser &parser, const string &spelling,
                                        const Loc &loc, string &name) {
  if (!spelling.contains("::"))
    name = spelling;
  else {
    // Resolve namespace aliases one component at a time, including
    // qualifiers found through a using-directive.
    size_t first = spelling.starts_with("::") ? 2 : 0;
    name = spelling.substr(0, first);
    for (;;) {
      auto end = spelling.find("::", first);
      name += spelling.substr(first, end - first);
      if (end == string::npos)
        break;
      if (parser.resolve_qualifier(name, loc))
        return false;
      name += "::";
      first = end + 2;
    }
  }
  return !parser.lookup(name);
}

bool DependentValue::bind_call(Context &ctx, const Template &def,
                               string_view mod_prefix, const string &spelling) {
  if (mod_prefix.empty())
    return false;
  Parser parser(ctx, {});
  parser.ns = def.scope;
  if (!def.body.empty())
    parser.semantic_epoch = def.body.front().lookup_epoch;
  bool simple = !spelling.contains("::");
  string name;
  if (!resolve_value_name(parser, spelling, loc, name))
    return false;
  // Stop at the first scope containing a declaration, exactly as in
  // Parser::named. A scalar overload in a parent scope can be hidden by
  // an overload set or a template in the nearer namespace.
  auto paths = parser.function_paths(name);
  if (paths.empty()) {
    if (!simple || def.params.empty() || def.kind() != TemplateKind::Function ||
        def.owner || def.friend_class || spelling == unqualified(def.name) ||
        keyword(spelling) || parser.lookup_type(spelling))
      return false;
    // An empty ordinary lookup result is a binding too. Reopening the
    // name at instantiation could introduce an unrelated overload.
    callee_name = spelling;
    call_lookup = CallLookup::AdlOnly;
    return true;
  }
  auto prefix = string(mod_prefix) + "::";
  auto callable = [](auto *t) {
    return t->kind() == TemplateKind::Function && !t->owner && !t->guide &&
           !t->constructor;
  };
  for (auto &path : paths) {
    if (!path.starts_with(prefix))
      return false;
    if (auto it = ctx.generic.find(path);
        it != ctx.generic.end() && std::ranges::none_of(it->second, callable))
      return false;
    path.erase(0, prefix.size());
  }
  if (paths.size() == 1)
    callee_name = std::move(paths.front());
  else {
    callee_name = spelling.starts_with("::") ? spelling.substr(2) : spelling;
    callee_paths = std::move(paths);
  }
  call_lookup = simple ? CallLookup::Unqualified : CallLookup::Qualified;
  return true;
}

std::span<const TemplateParam> DependentValue::lookup_value_template(
    Context &ctx, const Template &def, string_view mod_prefix,
    const string &spelling, ValueTemplateRef &resolved, size_t arity,
    PackExpansion *expansion, bool allow_variable) {
  if (mod_prefix.empty())
    return {};
  // A parameter hides a provider declaration with the same spelling.
  // Its own head supplies the defaults seen at this use.
  auto param = std::ranges::find(def.params, spelling, &TemplateParam::name);
  if (param != def.params.end()) {
    if (param->template_kind != TemplateKind::Concept ||
        (param->pack && !expansion) || !param->template_params ||
        param->template_params->empty())
      return {};
    if (arity != std::dynamic_extent) {
      auto signature = param->parameter_head(def.loc);
      signature.is_concept = true;
      if (!TemplateMatch::resolved_arguments(signature, arity))
        return {};
    }
    resolved.parameter = size_t(param - def.params.begin());
    if (param->pack)
      expansion->add(*resolved.parameter);
    return *param->template_params;
  }
  Parser parser(ctx, {});
  parser.ns = def.scope;
  if (!def.body.empty())
    parser.semantic_epoch = def.body.front().lookup_epoch;
  string name;
  if (!resolve_value_name(parser, spelling, def.loc, name))
    return {};
  const Template *found = nullptr;
  auto prefix = string(mod_prefix) + "::";
  // Lookup must stop at the nearest declaration before filtering by
  // template kind. Consider each declaration introduced by a using.
  for (auto &path : parser.function_paths(name)) {
    if (!path.starts_with(prefix))
      return {};
    auto it = ctx.generic.find(path);
    if (it == ctx.generic.end())
      continue;
    for (auto *t : it->second) {
      if (t->owner || t->partial || t->params.empty())
        continue;
      if (t->kind() == TemplateKind::Variable) {
        if (!allow_variable || !t->var_pattern)
          return {};
      } else if (!t->is_concept || !t->constraint_expr) {
        return {};
      }
      if (arity != std::dynamic_extent &&
          !TemplateMatch::resolved_arguments(*t, arity))
        continue;
      if (found && found != t)
        return {};
      found = t;
    }
  }
  if (!found)
    return {};
  resolved.name = string(ModuleVisibility::relative(found->name));
  resolved.kind = found->kind();
  return found->params;
}

Expr DependentValue::parse_literal(Context &ctx, const Token &token) {
  if (token.kind == Kind::Character) {
    // A suffix requires lookup of a literal operator at the original site.
    if (!token.text.ends_with('\''))
      return nullptr;
    return Parser(ctx, {token}).primary();
  }
  Parser parser(ctx, {});
  auto expr = parser.number(token);
  return expr && expr->type && expr->type->real() ? expr : nullptr;
}

namespace {
// A direct alias of a parameter or scalar uses the same compact
// representation as its defining type. Keep declarators in type_use.
std::optional<DependentValue::LocalType>
compact_alias(const Template &def, const ValueScope &names,
              std::span<const Token> tokens) {
  if (tokens.empty())
    return {};
  bool typename_specifier = tokens.front().is("typename");
  if (typename_specifier)
    tokens = tokens.subspan(1);
  auto n = names.current_qualifier(def, tokens);
  if (tokens.size() != n + 1 || !tokens[n].id() || (typename_specifier && !n))
    return {};
  auto t = n ? names.member_alias(tokens[n].text)
             : names.type_alias(def, tokens[n].text);
  if (!t || !t->layers.empty() || t->cv != DependentType::Cv{} ||
      !t->member_path.empty() || t->pack_index)
    return {};
  if (t->parameter)
    return DependentValue::LocalType{t->parameter};
  if (t->fixed && t->fixed->k != K::Null &&
      !DependentValue::scalar_name(t->fixed->k).empty())
    return DependentValue::LocalType{std::nullopt, t->fixed->k};
  return {};
}

struct ValueReader : ValueScope {
  using LocalType = DependentValue::LocalType;
  Context &ctx;
  const Template &def;
  std::span<const Token> input;
  bool allow_assign = false;
  size_t count = 0;
  size_t nodes = 0;

  std::optional<LocalType> local_type(std::span<const Token> tokens,
                                      PackExpansion *active = nullptr) const {
    if (auto type = compact_alias(def, *this, tokens))
      return type;
    return LocalType::parse(def, tokens, active);
  }

  // A dependent class/alias application must keep its template arguments
  // and the identity of the template until substitution.
  DependentValue::TypePattern type_use(std::span<const Token> tokens,
                                       string_view prefix,
                                       const TemplateParam *slot = nullptr,
                                       bool query = false, bool named = false) {
    bool is_template = slot && slot->template_params;
    if (type_depth >= 16 || prefix.empty() || tokens.empty() ||
        (!query && !is_template && !type_alias(def, tokens.front().text) &&
         std::ranges::find(tokens, "<", &Token::text) == tokens.end()))
      return {};
    try {
      auto type = is_template ? TemplateMatch::template_reference(
                                    ctx, def, *slot, tokens, def.params.size())
                              : DependentType::parse(ctx, def, tokens, 0, {},
                                                     expansion, false, this);
      if (!type)
        return {};
      if (!is_template && !type->nested && !type->ttp_param) {
        // A raw parameter and a scalar have compact forms. A qualified,
        // indirect or array type needs the full declarator.
        if (!query || (type->self_type && !type->member_path.empty()) ||
            (!type->self_type && !type->parameter && !type->fixed &&
             !type->decltype_expr) ||
            (type->pack_index && ctx.opt.dialect.year < 26) ||
            (!(named && type->fixed &&
               (type->fixed->object() ||
                !DependentValue::scalar_name(type->fixed->k).empty())) &&
             !type->self_type && !type->pack_index && !type->decltype_expr &&
             type->layers.empty() && type->member_path.empty() &&
             type->cv == DependentType::Cv{}))
          return {};
      }
      return DependentValue::bind_type(ctx, prefix, std::move(*type),
                                       is_template, class_head);
    } catch (const Error &) {
      // A use that cannot be represented still has source replay.
      return {};
    }
  }

  bool type_argument(std::span<const Token> tokens, string_view prefix,
                     vector<DependentValue::TemplateOperand> &out,
                     const TemplateParam *slot = nullptr) {
    DependentValue::TemplateOperand arg;
    arg.pattern = type_use(tokens, prefix, slot);
    if (!arg.pattern)
      return false;
    out.push_back(std::move(arg));
    return true;
  }

  // Use the same angle and grouping rules as ordinary template-ids.
  // A less-than comparison can reach this point speculatively.
  vector<Tokens> arguments(std::span<const Token> &tail) {
    try {
      return TemplateMatch::take_arguments(ctx, tail);
    } catch (const Error &) {
      return {};
    }
  }

  // Look for a simple or qualified type specifier before consuming the
  // arguments. Otherwise this can still be a call or a comparison.
  std::span<const Token> conversion_name(std::span<const Token> source) {
    size_t i = source.front().is("typename") ? 1 : 0;
    if (i < source.size() && source[i].is("::"))
      ++i;
    else if (i < source.size()) {
      auto &name = source[i].text;
      if (std::ranges::find(method_params, name) != method_params.end() ||
          std::ranges::find(fields, name) != fields.end() ||
          std::ranges::find(methods, name) != methods.end())
        return {};
    }
    for (;;) {
      if (i == source.size() || !source[i].id())
        return {};
      ++i;
      if (i < source.size() && source[i].is("<")) {
        auto tail = source.subspan(i);
        arguments(tail);
        if (tail.size() == source.size() - i)
          return {};
        i = source.size() - tail.size();
      }
      if (i == source.size())
        return {};
      if (source[i].is("(") || source[i].is("{"))
        return source.first(i);
      if (!source[i++].is("::"))
        return {};
    }
  }

  bool conversion_target(DependentValue &node, std::span<const Token> target,
                         bool functional) {
    if (target.empty())
      return false;
    auto tp = target.size() == 1 && target[0].id()
                  ? std::ranges::find(def.params, target[0].text,
                                      &TemplateParam::name)
                  : def.params.end();
    if (tp != def.params.end()) {
      if (!tp->type || tp->template_params)
        return false;
      auto slot = size_t(tp - def.params.begin());
      if (tp->pack && !record_pack(slot))
        return false;
      node.cast_param = slot;
    } else if (auto alias = compact_alias(def, *this, target)) {
      node.cast_param = alias->type_param;
      node.cast_kind = alias->scalar_type;
    } else if (target.size() == 1 && target.front().is("void")) {
      node.cast_kind = K::Void;
    } else if (auto sk = DependentValue::parse_scalar_type(target)) {
      node.cast_kind = *sk;
    } else if (auto use =
                   type_use(target, value_module(def), nullptr, true, true)) {
      auto &t = DependentValue::pattern_type(use);
      if (functional && target.size() > 1 && !t.member_path.empty() &&
          !target.front().is("typename"))
        return false;
      if (t.fixed && t.fixed->k != K::Null && t.layers.empty() &&
          t.cv == DependentType::Cv{} &&
          !DependentValue::scalar_name(t.fixed->k).empty())
        node.cast_kind = t.fixed->k;
      else
        node.type_query = std::move(use);
    } else {
      if (functional)
        return false;
      auto t = DependentValue::lookup_enum_type(ctx, def, target, node.loc);
      if (!t)
        return false;
      node.cast_kind = K::Enum;
      node.enum_type = t;
      node.enum_name = string(ModuleVisibility::relative(t->name));
    }
    node.op = "cast";
    node.functional_cast = functional;
    return true;
  }

  bool concept_argument(std::span<const Token> tokens, string_view prefix,
                        vector<DependentValue::TemplateOperand> &out) {
    bool spread = tokens.size() > 1 && tokens.back().is("...");
    if (spread)
      tokens = tokens.first(tokens.size() - 1);
    if (tokens.empty() || tokens.size() % 2 == 0)
      return false;
    string spelling;
    for (size_t i = 0; i < tokens.size(); ++i) {
      if (i % 2 ? !tokens[i].is("::") : !tokens[i].id())
        return false;
      spelling += tokens[i].text;
    }
    DependentValue::TemplateOperand arg;
    PackExpansion use;
    auto head = DependentValue::lookup_value_template(
        ctx, def, prefix, spelling, arg.concept_ref, std::dynamic_extent,
        spread ? &use : expansion);
    if (head.empty() || (spread && use.empty()))
      return false;
    arg.expansion = std::move(use);
    out.push_back(std::move(arg));
    return true;
  }

  bool record_pack(size_t index, bool is_method = false) {
    if (!expansion)
      return false;
    expansion->add(index, is_method);
    return true;
  }

  bool decltype_argument(std::span<const Token> as, unsigned depth,
                         vector<DependentValue::TemplateOperand> &out) {
    if (as.size() < 4 || !as[0].is("decltype") || !as[1].is("(") ||
        !as.back().is(")") || (as.size() == 4 && as[2].is("auto")))
      return false;
    auto val = parse_sub(as.subspan(2, as.size() - 3), depth);
    if (!val)
      return false;
    out.push_back({std::nullopt, std::move(val), true});
    return true;
  }

  // A bound head determines the argument kind. A dependent function
  // can have an unknown head, in which case the syntax decides.
  bool template_argument(std::span<const Token> as, string_view prefix,
                         unsigned depth, const TemplateParam *slot,
                         vector<DependentValue::TemplateOperand> &out) {
    if (as.empty())
      return false;
    if (slot && slot->template_params)
      return type_argument(as, prefix, out, slot);
    if (!slot || slot->type) {
      if (as.size() == 1 && as[0].id()) {
        auto tp =
            std::ranges::find(def.params, as[0].text, &TemplateParam::name);
        if (tp != def.params.end() && tp->type) {
          auto index = size_t(tp - def.params.begin());
          if (tp->template_params || (tp->pack && !record_pack(index)))
            return false;
          out.push_back({LocalType{index}});
          return true;
        }
      }
      if (decltype_argument(as, depth, out) || type_argument(as, prefix, out))
        return true;
      // A known type slot admits a qualified type. Otherwise T::member
      // without 'typename' denotes an expression here.
      if (auto type = local_type(as, expansion);
          type &&
          (slot || type->member_path.empty() || as.front().is("typename"))) {
        out.push_back({std::move(type)});
        return true;
      }
      if (auto t = type_use(as, prefix, nullptr, true);
          t &&
          (slot || DependentValue::pattern_type(t).member_path.empty() ||
           as.front().is("typename") || type_alias(def, as.front().text))) {
        out.emplace_back().pattern = std::move(t);
        return true;
      }
      if (slot)
        return false;
    }
    auto val = parse_sub(as, depth);
    if (!val)
      return false;
    out.push_back({std::nullopt, std::move(val)});
    return true;
  }

  bool template_arguments(const vector<Tokens> &args, unsigned depth,
                          vector<DependentValue::TemplateOperand> &out,
                          std::span<const TemplateParam> head = {},
                          size_t implicit = 0) {
    if (args.size() > 16)
      return false;
    auto prefix = value_module(def);
    for (auto &arg : args) {
      std::span<const Token> as(arg);
      const TemplateParam *slot =
          head.empty()
              ? nullptr
              : &head[std::min(implicit + out.size(), head.size() - 1)];
      bool spread = !as.empty() && as.back().is("...");
      if (slot && spread && !slot->pack)
        return false;
      if (slot && slot->template_kind == TemplateKind::Concept) {
        if (!concept_argument(as, prefix, out))
          return false;
        continue;
      }
      // An ellipsis here owns the uses of packs in this argument only.
      // A nested expansion cannot provide a pack for an enclosing fold.
      PackExpansion use;
      auto outer = expansion;
      if (spread) {
        expansion = &use;
        as = as.first(as.size() - 1);
      }
      bool ok = template_argument(as, prefix, depth, slot, out);
      expansion = outer;
      if (!ok || (spread && use.empty()))
        return false;
      if (spread)
        out.back().expansion = std::move(use);
    }
    return true;
  }

  // An ellipsis after a call argument binds the packs in that argument.
  // Otherwise pass its unexpanded uses up to the enclosing pattern.
  bool call_arguments(vector<ValuePattern> &args, unsigned depth) {
    if (!input.empty() && !input.front().is(")")) {
      for (;;) {
        if (args.size() >= 16)
          return false;
        PackExpansion use;
        auto outer = std::exchange(expansion, &use);
        // [expr.call] An argument is an initializer-clause. Keep braces
        // until overload resolution supplies the parameter type.
        auto arg = !input.empty() && input.front().is("{")
                       ? initializer(depth + 1)
                       : conditional(depth + 1);
        expansion = outer;
        if (!arg)
          return false;
        if (!input.empty() && input.front().is("...")) {
          if (use.empty() || ++nodes > 512)
            return false;
          auto spread = std::make_shared<DependentValue>();
          spread->op = "pack-expansion";
          spread->loc = next().loc;
          spread->expansion = std::make_shared<PackExpansion>(std::move(use));
          spread->left = std::move(arg);
          arg = std::move(spread);
        } else {
          for (auto slot : use.slots)
            if (!record_pack(slot.index, slot.method))
              return false;
        }
        args.push_back(std::move(arg));
        if (input.empty() || !input.front().is(","))
          break;
        next();
      }
    }
    return !input.empty() && next().is(")");
  }

  ValuePattern parse_sub(std::span<const Token> sub, unsigned depth,
                         PackExpansion *fold = nullptr) {
    auto r = *this;
    r.input = sub;
    if (fold) {
      r.expansion = fold;
      r.allow_assign = false;
    }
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

  // input begins with the ellipsis of a pack-index-expression or a
  // pack-index-specifier. Leave it untouched until the whole use is known.
  std::optional<size_t> index_end() const {
    int bd = 1, pd = 0, brd = 0;
    for (size_t i = 2; i < input.size(); ++i) {
      auto &t = input[i];
      if (t.is("["))
        ++bd;
      else if (t.is("]")) {
        if (--bd == 0) {
          if (i > 2 && !pd && !brd)
            return i;
          return {};
        }
      } else if (t.is("("))
        ++pd;
      else if (t.is(")") && pd > 0)
        --pd;
      else if (t.is("{"))
        ++brd;
      else if (t.is("}") && brd > 0)
        --brd;
    }
    return {};
  }

  bool indexed_value(DependentValue &node, size_t slot, unsigned depth,
                     bool method = false) {
    auto end = index_end();
    if (!end)
      return false;
    node.left = parse_sub(input.subspan(2, *end - 2), depth);
    if (!node.left)
      return false;
    input = input.subspan(*end + 1);
    node.op = "pack-index";
    node.pack_index_param = slot;
    node.pack_index_is_method = method;
    return true;
  }

  bool qualified_member(DependentValue &node, std::span<const Token> source,
                        std::span<const Token> rest) {
    // Bind the whole nested-name-specifier at definition time.
    // Only the final member is looked up in the formed type.
    if (rest.size() < 2 || !rest.front().is("::"))
      return false;
    while (rest.size() >= 4 && rest[1].id() && rest[2].is("::"))
      rest = rest.subspan(2);
    if (!rest[1].id() || keyword(rest[1].text))
      return false;
    auto qualifier = source.first(source.size() - rest.size());
    if (auto alias = compact_alias(def, *this, qualifier);
        alias && alias->type_param)
      node.type_query_param = alias->type_param;
    else {
      node.type_query = type_use(qualifier, value_module(def), nullptr, true);
      if (!node.type_query)
        return false;
    }
    node.op = "::";
    node.field_name = rest[1].text;
    input = rest.subspan(2);
    return true;
  }

  // Bind a destructor template-id as a type in the defining module. An
  // explicit qualifier suppresses virtual dispatch. Different spellings
  // on the two sides of :: still need separate lookup and source replay.
  ValuePattern destruction(const ValuePattern &object) {
    if (input.size() < 5 || (!input[0].is(".") && !input[0].is("->")) ||
        (!input[1].is("~") && !input[2].is("::") && !input[2].is("<")))
      return {};
    auto rest = input.subspan(1);
    auto name = [&]() -> std::span<const Token> {
      if (rest.empty() || !rest[0].id() || keyword(rest[0].text))
        return {};
      auto start = rest;
      rest = rest.subspan(1);
      if (!rest.empty() && rest[0].is("<"))
        arguments(rest);
      return start.first(start.size() - rest.size());
    };
    std::span<const Token> qualifier;
    if (!rest[0].is("~")) {
      qualifier = name();
      if (qualifier.empty() || rest.size() < 5 || !rest[0].is("::") ||
          !rest[1].is("~"))
        return {};
      rest = rest.subspan(1);
    }
    rest = rest.subspan(1);
    auto id = name();
    if (id.empty() || rest.size() < 2 || !rest[0].is("(") || !rest[1].is(")") ||
        (!qualifier.empty() &&
         !std::ranges::equal(id, qualifier, [](const Token &a, const Token &b) {
           return a.text == b.text;
         })))
      return {};
    auto node = std::make_shared<DependentValue>();
    node->loc = id[0].loc;
    node->op = input[0].is(".") ? ".~" : "->~";
    node->left = object;
    node->qualified_destroy = !qualifier.empty();
    if (id.size() == 1) {
      auto p = std::ranges::find(def.params, id[0].text, &TemplateParam::name);
      if (p == def.params.end() || !p->type || p->template_params ||
          (p->pack && !record_pack(size_t(p - def.params.begin()))))
        return {};
      node->type_query_param = size_t(p - def.params.begin());
    } else {
      node->type_query = type_use(id, value_module(def));
      if (!node->type_query)
        return {};
    }
    input = rest.subspan(2);
    return node;
  }

  ValuePattern primary(unsigned depth, bool address = false) {
    // Bound both the expression stack and the serialized operator tree.
    if (input.empty() || depth >= 64 || ++count > 64 || ++nodes > 512)
      return {};
    auto source = input;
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
        else if (pd == 1 && !bd && !brd) {
          if (t.is("<"))
            ++ad;
          else if (t.is(">") && ad > 0)
            --ad;
          else if (t.is(">>") && ad >= 2)
            ad -= 2;
        }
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
        // Keep the expansion pattern on the left of the semantic node
        // regardless of the written direction. A binary fold has exactly
        // one operand containing an unexpanded pack.
        if (inner.size() >= 3 && (di == 0 || di + 1 == inner.size())) {
          bool right = di != 0;
          const auto &op = inner[right ? di - 1 : 1];
          if (!DependentValue::fold_operator(op.text))
            return {};
          auto operand = right ? inner.first(di - 1) : inner.subspan(2);
          PackExpansion use;
          fold_node->left = parse_sub(operand, depth, &use);
          if (!fold_node->left || use.empty())
            return {};
          fold_node->expansion = std::make_shared<PackExpansion>(std::move(use));
          fold_node->fold_op = op.text;
          fold_node->fold_right = right;
          input = after;
          return fold_node;
        }
        if (di >= 2 && di + 2 < inner.size() &&
            inner[di - 1].text == inner[di + 1].text &&
            DependentValue::fold_operator(inner[di - 1].text)) {
          PackExpansion left, right;
          auto lhs = parse_sub(inner.first(di - 1), depth, &left);
          auto rhs = parse_sub(inner.subspan(di + 2), depth, &right);
          if (!lhs || !rhs || left.empty() == right.empty())
            return {};
          fold_node->fold_op = inner[di - 1].text;
          fold_node->fold_right = !left.empty();
          if (left.empty()) {
            std::swap(lhs, rhs);
            std::swap(left, right);
          }
          fold_node->expansion = std::make_shared<PackExpansion>(std::move(left));
          fold_node->left = std::move(lhs);
          fold_node->right = std::move(rhs);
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
      node->left = primary(depth + 1, token.is("&"));
      return node->left ? node : nullptr;
    } else {
      node = std::make_shared<DependentValue>();
      node->loc = token.loc;
    }
    if (token.is("[") && allow_lambda) {
      result = DependentValue::parse_lambda(ctx, def, input, *this, token.loc);
      if (!result)
        return {};
    } else if (!token.is("(") && (token.is("true") || token.is("false"))) {
      node->literal_kind = K::Bool;
      node->literal = token.is("true") ? 1 : 0;
    } else if (token.is("requires") && !input.empty() &&
               (input.front().is("(") || input.front().is("{"))) {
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
            else if (!p2 && t.is(">>") && a2 >= 2)
              a2 -= 2;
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
          auto type = part.first(part.size() - 1);
          DependentValue::LocalParameter param{name_tok.text, name_tok.loc};
          if (auto rt = local_type(type))
            param.type = std::move(*rt);
          else if (auto use = type_use(type, value_module(def), nullptr, true))
            param.type_pattern = std::move(use);
          else
            return {};
          node->req_params.push_back(std::move(param));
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
        auto r = *this;
        r.method_params = extended_params;
        r.input = sub;
        r.allow_assign = false;
        auto v = r.conditional(depth + 1);
        count = r.count;
        nodes = r.nodes;
        return (v && r.input.empty()) ? v : nullptr;
      };
      auto mod_prefix = value_module(def);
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
          req.kind = DependentValue::Requirement::Kind::Type;
          auto name = rspan.subspan(1);
          req.type_pattern = type_use(name, mod_prefix);
          if (req.type_pattern) {
            auto &type = DependentValue::pattern_type(req.type_pattern);
            if (!type.layers.empty() || type.cv != DependentType::Cv{})
              return {};
          } else {
            auto rt = local_type(name);
            if (!rt || (!rt->type_param && !rt->scalar_type))
              return {};
            req.type = std::move(*rt);
          }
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
            vector<Tokens> extra_args;
            auto rest = rspan.subspan(tail);
            if (!rest.empty() && rest.front().is("<"))
              extra_args = arguments(rest);
            if (!rest.empty() || extra_args.size() > 16)
              return {};
            auto head = DependentValue::lookup_value_template(
                ctx, def, mod_prefix, cname, req.return_concept,
                1 + extra_args.size(), expansion);
            if (!type_concept_head(head))
              return {};
            // The return-type constraint supplies its first type implicitly.
            // Extra arguments can refer to requirement-local parameters.
            auto reader = *this;
            reader.method_params = extended_params;
            reader.allow_assign = false;
            if (!reader.template_arguments(extra_args, depth,
                                           req.return_concept_args, head, 1))
              return {};
            count = reader.count;
            nodes = reader.nodes;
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
      auto method_pack = std::ranges::find_if(method_packs, [&](size_t i) {
        return i < method_params.size() && input[2].text == method_params[i];
      });
      if (method_pack != method_packs.end()) {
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
      if (auto alias = compact_alias(def, *this, inner)) {
        input = after;
        node->op = token.text;
        node->type_query_param = alias->type_param;
        node->cast_kind = alias->scalar_type;
        return node;
      }
      if (auto sk = DependentValue::parse_scalar_type(inner);
          sk && *sk != K::Null) {
        input = after;
        node->op = token.text;
        node->cast_kind = *sk;
        return node;
      }
      if (auto type = type_use(inner, value_module(def), nullptr, true)) {
        // A dependent member after :: can name a value in sizeof.
        // Only a type-id can be the operand of alignof.
        if (token.is("alignof") || inner.front().is("typename") ||
            type_alias(def, inner.front().text) ||
            DependentValue::pattern_type(type).member_path.empty()) {
          input = after;
          node->op = token.text;
          node->type_query = std::move(type);
          return node;
        }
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
    } else if (token.is("this") && allow_this && input.size() >= 2 &&
               input[0].is("->") && input[1].id() &&
               (input.size() < 3 || !input[2].is("::"))) {
      next();
      auto &member = next();
      if (!input.empty() && input.front().is("(")) {
        next();
        vector<ValuePattern> parsed_args;
        if (!call_arguments(parsed_args, depth))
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
      // The target is a type-id. Use the ordinary angle parser so that
      // nested applications, decltype and grouped declarators stay whole.
      auto targets = arguments(input);
      if (targets.size() != 1 || targets.front().empty())
        return {};
      if (!conversion_target(*node, targets.front(), false))
        return {};
      if (input.empty() || !next().is("("))
        return {};
      node->left = conditional(depth + 1);
      if (!node->left || input.empty() || !next().is(")"))
        return {};
    } else if (token.id() || token.is("::")) {
      if (auto target = conversion_name(source);
          conversion_target(*node, target, true)) {
        input = source.subspan(target.size());
        if (input.front().is("{")) {
          node->left = initializer(depth + 1, true);
          if (!node->left)
            return {};
        } else {
          next();
          if (!call_arguments(node->call_args, depth))
            return {};
          // Preserve the single-operand representation of older interfaces.
          if (node->call_args.size() == 1 &&
              !node->call_args.front()->is_init &&
              node->call_args.front()->op != "pack-expansion") {
            node->left = std::move(node->call_args.front());
            node->call_args.clear();
          }
        }
      } else {
        auto mp = (input.empty() || !input.front().is("::"))
                      ? std::ranges::find(method_params, token.text)
                      : method_params.end();
        auto qualifier = current_qualifier(def, source);
        if (qualifier && source[qualifier].id() &&
            std::ranges::find(static_members, source[qualifier].text) !=
                static_members.end() &&
            std::ranges::find(fields, source[qualifier].text) != fields.end()) {
          // Preserve a class binding even if a local or a parameter has
          // the same name. A qualified non-static field can instead form
          // a member pointer, so do not rewrite it as an object access.
          node->field_name = source[qualifier].text;
          input = source.subspan(qualifier + 1);
        } else if (qualifier && source.size() > qualifier + 1 &&
                   source[qualifier + 1].is("(") && !allow_this_fields &&
                   std::ranges::find(methods, source[qualifier].text) !=
                       methods.end()) {
          // With no inherited virtual candidates, this is the same
          // member call even if a parameter hides its unqualified name.
          node->is_member_call = true;
          node->callee_name = source[qualifier].text;
          input = source.subspan(qualifier + 2);
          if (!call_arguments(node->call_args, depth))
            return {};
        } else if (qualifier && source[qualifier].id() &&
                   (address ||
                    std::ranges::find(fields, source[qualifier].text) !=
                        fields.end())) {
          if (!qualified_member(*node, source, source.subspan(qualifier - 1)))
            return {};
        } else if (qualifier && source.size() > qualifier + 2 &&
                   source[qualifier + 1].is("::") &&
                   member_alias(source[qualifier].text)) {
          if (!qualified_member(*node, source, source.subspan(qualifier + 1)))
            return {};
        } else if (mp != method_params.end()) {
          size_t mp_idx = size_t(mp - method_params.begin());
          if (std::ranges::find(method_packs, mp_idx) != method_packs.end()) {
            if (input.size() >= 3 && input[0].is("...") && input[1].is("[")) {
              if (!indexed_value(*node, mp_idx, depth, true))
                return {};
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
          if (p != def.params.end() && p->pack && input.size() >= 3 &&
              input[0].is("...") && input[1].is("[")) {
            if (p->type) {
              auto end = index_end();
              if (!end ||
                  !qualified_member(*node, source, input.subspan(*end + 1)))
                return {};
            } else if (!DependentValue::supported(*p) ||
                       !indexed_value(*node, size_t(p - def.params.begin()),
                                      depth))
              return {};
          } else if (type_alias(def, token.text) && input.size() >= 2 &&
                     input[0].is("::") && input[1].id() &&
                     !keyword(input[1].text)) {
            if (!qualified_member(*node, source, input))
              return {};
          } else if (p != def.params.end() && p->type && input.size() >= 2 &&
                     input[0].is("::") && input[1].id() &&
                     !keyword(input[1].text)) {
            if (input.size() > 2 && input[2].is("::")) {
              if (!qualified_member(*node, source, input))
                return {};
            } else {
              auto slot = size_t(p - def.params.begin());
              if (p->pack && !record_pack(slot))
                return {};
              node->op = "::";
              node->type_query_param = slot;
              node->field_name = input[1].text;
              input = input.subspan(2);
            }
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
            if (token.is("::")) {
              if (input.empty() || !input.front().id())
                return {};
              spelling += next().text;
            }
            while (input.size() >= 2 && input[0].is("::") && input[1].id()) {
              next();
              spelling += "::" + next().text;
            }
            auto mod_prefix = value_module(def);
            bool parsed_id = false;
            if (!input.empty() && input.front().is("<") &&
                !mod_prefix.empty()) {
              auto saved_input = input;
              auto saved_count = count;
              auto saved_nodes = nodes;
              auto rest = input;
              auto args = arguments(rest);
              if (rest.size() < input.size() && rest.size() >= 2 &&
                  rest.front().is("::")) {
                if (!qualified_member(*node, source, rest))
                  return {};
                parsed_id = true;
              } else if (rest.size() < input.size() && args.size() <= 16) {
                DependentValue::ValueTemplateRef ref;
                auto head = DependentValue::lookup_value_template(
                    ctx, def, mod_prefix, spelling, ref, args.size(), expansion,
                    true);
                if (!head.empty()) {
                  vector<DependentValue::TemplateOperand> operands;
                  if (!template_arguments(args, depth, operands, head))
                    return {};
                  input = rest;
                  node->op = "template-id";
                  node->value_template = std::move(ref);
                  node->value_arguments = std::move(operands);
                  parsed_id = true;
                } else if (!rest.empty() && rest.front().is("(")) {
                  vector<DependentValue::TemplateOperand> parsed_targs;
                  if (template_arguments(args, depth, parsed_targs)) {
                    input = rest.subspan(1);
                    vector<ValuePattern> parsed_args;
                    if (call_arguments(parsed_args, depth) &&
                        node->bind_call(ctx, def, mod_prefix, spelling)) {
                      node->callee_template_args = std::move(parsed_targs);
                      node->call_args = std::move(parsed_args);
                      parsed_id = true;
                    }
                  }
                }
              }
              if (!parsed_id) {
                input = saved_input;
                count = saved_count;
                nodes = saved_nodes;
              }
            }
            if (parsed_id) {
              // handled above
            } else if (!input.empty() && input.front().is("(") &&
                       (!methods.empty() || !mod_prefix.empty())) {
              next();
              vector<ValuePattern> parsed_args;
              if (!call_arguments(parsed_args, depth))
                return {};
              if (!spelling.contains("::") &&
                  std::ranges::find(methods, spelling) != methods.end()) {
                node->is_member_call = true;
                node->callee_name = spelling;
              } else if (!node->bind_call(ctx, def, mod_prefix, spelling)) {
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
    } else if (token.kind == Kind::Number || token.kind == Kind::Character) {
      bool hex = token.text.starts_with("0x") || token.text.starts_with("0X");
      // A floating literal has a decimal point or an exponent. The
      // final F in 0xFF and F32 in 0xF32 are hexadecimal digits.
      bool is_float =
          token.text.find_first_of(hex ? ".pP" : ".eE") != string::npos;
      if (token.kind == Kind::Character || is_float) {
        try {
          auto expr = DependentValue::parse_literal(ctx, token);
          if (!expr)
            return {};
          node->is_character = token.kind == Kind::Character;
          node->literal_kind = expr->type->k;
          node->literal = expr->bits;
        } catch (const Error &) {
          return {};
        }
      } else {
        // Reuse the compiler's own integer literal parser so bases, suffixes,
        // digit separators, and C++23 size suffixes agree with expressions.
        try {
          auto parsed =
              integer_literal(token, ctx.opt.dialect, ctx.opt.ms_extensions);
          auto type = ctx.types.integer(parsed, token.loc);
          node->literal_kind = type->k;
          node->literal = parsed.value;
        } catch (const Error &) {
          return {};
        }
      }
    } else if (!token.is("("))
      return {};
    // Make an enclosing-object access explicit. Captured variables
    // themselves remain ordinary fields of the closure.
    if (!result && lambda_this && node->op.empty() &&
        (node->is_member_call ||
         (!node->field_name.empty() &&
          (token.is("this") ||
           std::ranges::find(captures, node->field_name) == captures.end())))) {
      auto host = std::make_shared<DependentValue>();
      host->loc = token.loc;
      host->op = "this";
      node->op = "->";
      node->left = std::move(host);
    }
    if (!result)
      result = std::move(node);
    while (result && !input.empty()) {
      if (auto call = destruction(result)) {
        if (++nodes > 512)
          return {};
        result = std::move(call);
      } else if ((input.front().is(".") || input.front().is("->")) &&
                 input.size() >= 2 && input[1].id() &&
                 (input[1].is("template") || !keyword(input[1].text))) {
        if (++nodes > 512)
          return {};
        auto &op_tok = next();
        string member;
        bool explicit_id = false;
        for (unsigned i = 0;; ++i) {
          if (i == 32 || input.empty())
            return {};
          explicit_id = input.front().is("template");
          if (explicit_id)
            next();
          if (input.empty() || !input.front().id() ||
              keyword(input.front().text))
            return {};
          member += next().text;
          if (explicit_id) {
            if (input.empty() || !input.front().is("<"))
              return {};
            break;
          }
          if (input.empty() || !input.front().is("::"))
            break;
          next();
          member += "::";
        }
        auto next_node = std::make_shared<DependentValue>();
        next_node->loc = op_tok.loc;
        next_node->op = op_tok.text;
        next_node->left = std::move(result);
        if (explicit_id) {
          auto args = arguments(input);
          if (input.empty() || !input.front().is("(") ||
              !template_arguments(args, depth,
                                  next_node->callee_template_args.emplace()))
            return {};
        }
        if (!input.empty() && input.front().is("(")) {
          next();
          vector<ValuePattern> parsed_args;
          if (!call_arguments(parsed_args, depth))
            return {};
          next_node->is_member_call = true;
          next_node->callee_name = std::move(member);
          next_node->call_args = std::move(parsed_args);
        } else {
          next_node->field_name = std::move(member);
        }
        result = std::move(next_node);
      } else if (input.front().is("(") && allow_lambda) {
        if (++nodes > 512)
          return {};
        auto call = std::make_shared<DependentValue>();
        call->loc = next().loc;
        call->op = "invoke";
        call->left = std::move(result);
        if (!call_arguments(call->call_args, depth))
          return {};
        result = std::move(call);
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

  ValuePattern initializer(unsigned depth, bool direct = false) {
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
    node->direct_init = direct;
    ++nodes;
    bool designated = !input.empty() && input.front().is(".");
    while (!input.empty() && !input.front().is("}")) {
      if (node->elements.size() >= 256 || input.front().is(".") != designated)
        return {};
      DependentValue::InitClause clause;
      bool direct_member = false;
      if (designated) {
        next();
        if (input.size() < 2 || !input.front().id() ||
            keyword(input.front().text))
          return {};
        auto &name = next();
        clause.designator = name.text;
        clause.loc = name.loc;
        direct_member = input.front().is("{");
        if (!direct_member && !next().is("="))
          return {};
      }
      clause.value = initializer(depth + 1, direct_member);
      if (!clause.value)
        return {};
      node->elements.push_back(std::move(clause));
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

DelayedBody ValueSubstitution::defer(ValuePattern value, int depth) const {
  return {{},    {scope}, definition.scope, owner,
          depth, false,   &definition,      std::move(value)};
}

Expr ValueSubstitution::expression(const DependentValue &node) const {
  return require_input(node.substitute(*this));
}

Expr ValueSubstitution::initializer(const DependentValue &node) const {
  if (!node.is_init)
    return expression(node);
  Args clauses;
  clauses.reserve(node.elements.size());
  for (const auto &clause : node.elements) {
    auto value = initializer(*clause.value);
    if (!clause.designator.empty()) {
      value =
          ctx.make(N::Init, clause.loc, nullptr, {value}, clause.designator);
      value->bits = clause.value->direct_init;
    }
    clauses.push_back(value);
  }
  return ctx.make(N::Init, node.loc, nullptr, std::move(clauses),
                  node.designated() ? "designated" : "");
}

// [dcl.fct.default] Do not wait for a call to reject a use of a
// function parameter as a value. A type query or requirement may refer
// to the same slot without evaluating it.
const DependentValue *DependentValue::evaluated_parameter() const {
  if (op == "sizeof-expr" || op == "requires")
    return nullptr;
  if (method_param || pack_index_is_method)
    return this;
  for (auto &clause : elements)
    if (auto use = clause.value->evaluated_parameter())
      return use;
  for (auto &arg : call_args)
    if (auto use = arg->evaluated_parameter())
      return use;
  for (auto child : {left.get(), right.get(), third.get()})
    if (child)
      if (auto use = child->evaluated_parameter())
        return use;
  return nullptr;
}

ValuePattern DependentValue::parse(Context &ctx, const Template &def,
                                   std::span<const Token> tokens,
                                   ValueForm form, ValueScope names) {
  ValueReader reader{names, ctx, def, tokens,
                     form == ValueForm::Assignment || names.in_function};
  ValuePattern value;
  if ((form == ValueForm::CopyInit || form == ValueForm::DirectInit) &&
      !tokens.empty() && tokens.front().is("{"))
    value = reader.initializer(0, form == ValueForm::DirectInit);
  else
    value = reader.allow_assign ? reader.assign_expr(0) : reader.conditional(0);
  return reader.input.empty() ? value : nullptr;
}

ValuePattern
DependentValue::parse_return_body(Context &ctx, const Template &def,
                                  std::span<const Token> body_tokens,
                                  const BodyContext &body) {
  vector<DependentClass::Alias> aliases(body.names.block_aliases.begin(),
                                        body.names.block_aliases.end());
  auto local_scope = [&](std::span<const string> params) {
    auto names = body.names;
    names.method_params = params;
    names.block_aliases = aliases;
    names.allow_lambda = true;
    names.in_function = true;
    return names;
  };
  auto parse_value = [&](std::span<const Token> tokens,
                         std::span<const string> params,
                         ValueForm form = ValueForm::Expression) {
    return DependentValue::parse(ctx, def, tokens, form, local_scope(params));
  };
  auto class_name = body.class_name;
  auto self_name = body.returns_self ? class_name : string_view{};
  // A local or range declaration can bind a type in the provider and
  // still depend on both template and function parameters.
  auto local_specifier = [&](DependentValue &node,
                             std::span<const Token> tokens,
                             const vector<string> &params) {
    auto names = local_scope(params);
    if (tokens.size() == 1 && tokens[0].is("auto"))
      return true;
    if (!class_name.empty() && tokens.size() == 1 && tokens[0].is(class_name)) {
      node.let_self = true;
    } else if (auto alias = compact_alias(def, names, tokens)) {
      node.cast_param = alias->type_param;
      node.cast_kind = alias->scalar_type;
    } else if (auto sk = DependentValue::parse_scalar_type(tokens)) {
      node.cast_kind = *sk;
    } else {
      if (tokens.size() == 1 && tokens[0].id()) {
        auto tp =
            std::ranges::find(def.params, tokens[0].text, &TemplateParam::name);
        if (tp != def.params.end()) {
          if (!tp->type || tp->pack || tp->template_params)
            return false;
          node.cast_param = size_t(tp - def.params.begin());
          return true;
        }
      }
      ValueReader reader{names, ctx, def, {}};
      auto target =
          reader.type_use(tokens, value_module(def), nullptr, true, true);
      if (!target)
        return false;
      // A dependent qualified-id in a block declaration still needs
      // typename. Do not infer a declaration from a multiplication.
      auto &type = DependentValue::pattern_type(target);
      if (!type.member_path.empty() && tokens.size() > 1 &&
          !tokens.front().is("typename"))
        return false;
      node.type_query = std::move(target);
    }
    return true;
  };
  bool allow_deduced = body.allow_deduced;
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
  const bool func_is_void = body.allow_void;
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
    auto init = parse_value(init_toks, cur_params, ValueForm::CopyInit);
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
    size_t eq = pos;
    for (; eq < decl_toks.size(); ++eq) {
      if (decl_toks[eq].is("decltype") && eq + 1 < decl_toks.size() &&
          decl_toks[eq + 1].is("(")) {
        eq = find_match(decl_toks, eq + 1, "(", ")");
        if (eq >= decl_toks.size())
          return {};
      } else if (decl_toks[eq].is("=") || decl_toks[eq].is("{") ||
                 decl_toks[eq].is("("))
        break;
    }
    if (eq < pos + 2 || (eq < decl_toks.size() && eq + 1 == decl_toks.size()) ||
        !decl_toks[eq - 1].id() || keyword(decl_toks[eq - 1].text))
      return {};
    auto &name_tok = decl_toks[eq - 1];
    if (std::ranges::find(def.params, name_tok.text, &TemplateParam::name) !=
            def.params.end() ||
        std::ranges::find(cur_params, name_tok.text) != cur_params.end() ||
        std::ranges::find(aliases, name_tok.text,
                          &DependentClass::Alias::name) != aliases.end())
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
    if (!local_specifier(*node, type_toks, cur_params))
      return {};
    bool typed = node->let_self || node->cast_kind || node->cast_param ||
                 node->type_query;
    if (eq == decl_toks.size())
      return typed ? node : nullptr;
    if (decl_toks[eq].is("(")) {
      ValueReader reader{local_scope(cur_params), ctx, def,
                         decl_toks.subspan(eq + 1), true};
      // Empty parentheses declare a function.
      if (!typed || !reader.call_arguments(node->call_args, 0) ||
          node->call_args.empty() || !reader.input.empty())
        return {};
      return node;
    }
    bool direct = decl_toks[eq].is("{");
    auto init_toks = decl_toks.subspan(eq + !direct);
    node->left = parse_value(init_toks, cur_params,
                             !typed   ? ValueForm::Expression
                             : direct ? ValueForm::DirectInit
                                      : ValueForm::CopyInit);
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
      bool direct = !self_name.empty() && expr_toks.size() >= 3 &&
                    expr_toks.front().is(self_name) && expr_toks[1].is("{") &&
                    expr_toks.back().is("}");
      if (direct)
        expr_toks = expr_toks.subspan(1);
      return parse_value(expr_toks, cur_params,
                         direct ? ValueForm::DirectInit : ValueForm::CopyInit);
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
        cond = parse_value(cond_toks, params);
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
      auto cond = parse_value(
          toks.subspan(after_body + 2, close_p - (after_body + 2)), cur_params);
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
      auto cond = parse_value(toks.subspan(2, close_p - 2), cur_params);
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
          case_val = parse_value(sw_toks.subspan(idx + 1, colon - (idx + 1)),
                                 cur_params);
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
      auto cond = parse_value(toks.subspan(2, close_p - 2), cur_params);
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
            rf_node->left = parse_value(range_toks, cur_params);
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
        if (!local_specifier(*rf_node, type_toks, cur_params))
          return {};
        rf_node->left = parse_value(range_toks, cur_params);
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
          init_expr = parse_value(init_toks, cur_params, ValueForm::Assignment);
          if (!init_expr)
            return {};
        }
      }
      ValuePattern cond, step;
      if (!cond_toks.empty()) {
        cond = parse_value(cond_toks, cur_params);
        if (!cond) {
          if (pushed_local)
            cur_params.pop_back();
          return {};
        }
      }
      if (!step_toks.empty()) {
        step = parse_value(step_toks, cur_params, ValueForm::Assignment);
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
    // Each declaration governs only the remaining statements of this block.
    size_t lsemi = find_semi(toks, 0);
    if (lsemi < toks.size() && lsemi + 1 < toks.size()) {
      // An alias adds a spelling without consuming a value slot. Keep the
      // declaration in the tree even if the remainder never names it.
      // Substitution of the type-id can itself be ill-formed.
      if (toks.front().is("using") && lsemi >= 4 && toks[1].id() &&
          !keyword(toks[1].text) && toks[2].is("=")) {
        auto prefix = value_module(def);
        auto &name = toks[1];
        if (prefix.empty() ||
            std::ranges::find(def.params, name.text, &TemplateParam::name) !=
                def.params.end() ||
            std::ranges::find(cur_params, name.text) != cur_params.end() ||
            std::ranges::find(aliases, name.text,
                              &DependentClass::Alias::name) != aliases.end())
          return {};
        auto scope = local_scope(cur_params);
        auto node = std::make_shared<DependentValue>();
        node->loc = name.loc;
        node->field_name = name.text;
        node->op = "local-alias";
        try {
          auto type =
              DependentType::parse(ctx, def, toks.subspan(3, lsemi - 3), 0, {},
                                   scope.expansion, false, &scope);
          if (!type)
            return {};
          node->type_query = DependentValue::bind_type(ctx, prefix, *type,
                                                       false, scope.class_head);
          aliases.push_back({name.text, name.loc, std::move(*type)});
        } catch (const Error &) {
          return {};
        }
        node->right = self_fn(self_fn, toks.subspan(lsemi + 1), depth + 1,
                              cur_params, must_return, can_break, can_continue);
        aliases.pop_back();
        return node->right ? node : nullptr;
      }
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
    auto stmt_expr = parse_value(stmt_toks, cur_params, ValueForm::Assignment);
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
  auto params = body.names.method_params;
  vector<string> init_params(params.begin(), params.end());
  return parse_stmt(parse_stmt, body_tokens, 0, init_params,
                    !func_is_void && !allow_deduced, false, false);
}

Result<Expr>
DependentValue::substitute(Context &ctx, const Template &def,
                           const Scope &scope,
                           const vector<TemplateArgument> *bindings) const {
  ValueSubstitution env{ctx, def, scope};
  env.bindings = bindings;
  return substitute(env);
}

Result<Expr> DependentValue::substitute(const ValueSubstitution &env) const {
  const auto &[ctx, def, scope, self, owner, method_bindings, arguments,
               bindings, unevaluated, enclosing_function, specialization,
               block_types] = env;
  auto function_pack = [&](size_t index) {
    return arguments ? arguments->expansion(index) : nullptr;
  };
  Parser p(ctx, {});
  p.unevaluated = unevaluated;
  p.owner = owner ? owner
                  : (scope.parameter_owner ? scope.parameter_owner
                                           : (def.friend_class ? def.friend_class
                                                               : def.owner));
  p.fn = enclosing_function;
  p.self = self;
  p.ns = def.scope;
  if (!def.body.empty())
    p.semantic_epoch = def.body.front().lookup_epoch;
  auto bound_type = [&](size_t index, const Loc &loc,
                        bool as_template = false) -> Ty {
    if (bindings && index < bindings->size())
      return (*bindings)[index].type;
    if (index >= def.params.size())
      return nullptr;
    return TemplateMatch::bound_type(ctx, scope, def.params[index].name, loc,
                                     as_template);
  };
  auto mod_prefix = value_module(def, owner);
  auto form_inner = [&](auto &&self_fn,
                        const DependentValue &node) -> Result<Expr> {
    if (node.is_init)
      return failure("aggregate initializer requires a target type",
                     "E.init.member", node.loc);
    auto call_arguments = [&](Args &out) -> Result<void> {
      out.reserve(node.call_args.size());
      for (auto &arg : node.call_args) {
        if (arg->op == "pack-expansion") {
          if (auto result = env.expand(*arg, out); !result)
            return result;
        } else if (arg->is_init) {
          try {
            out.push_back(env.initializer(*arg));
          } catch (const Error &e) {
            return std::unexpected(e);
          }
        } else {
          auto value = self_fn(self_fn, *arg);
          if (!value)
            return std::unexpected(value.error());
          out.push_back(*value);
        }
      }
      return {};
    };
    if (node.lambda || node.op == "invoke") {
      try {
        if (node.lambda)
          return node.instantiate_lambda(env);
        auto target = self_fn(self_fn, *node.left);
        if (!target)
          return target;
        Args args;
        if (auto result = call_arguments(args); !result)
          return std::unexpected(result.error());
        return p.call(*target, std::move(args), node.loc);
      } catch (const Error &e) {
        return std::unexpected(e);
      }
    }
    auto resolve_type = [&](const LocalType &rt,
                            const Loc &where) -> Result<Ty> {
      Ty t = rt.type_param ? bound_type(*rt.type_param, where)
                           : ctx.types[*rt.scalar_type];
      if (!t)
        return failure("unbound type in template argument", "E.template",
                       where);
      for (const auto &mem : rt.member_path) {
        auto next = TemplateMatch::member_type(ctx, t, mem, where, &p);
        if (!next)
          return next;
        t = *next;
      }
      if (rt.is_const)
        t = ctx.types.qualify(t, true, false);
      if (rt.ref_or_ptr != K::Void)
        return ctx.types.indirect(t, rt.ref_or_ptr, where);
      return t;
    };
    auto resolve_value_template = [&](const ValueTemplateRef &ref,
                                      const Loc &where) -> Template * {
      if (ref.parameter) {
        auto t = bound_type(*ref.parameter, where, true);
        return t && t->deduction && t->deduction->is_concept ? t->deduction
                                                             : nullptr;
      }
      if (!mod_prefix.empty()) {
        auto it = ctx.generic.find(string(mod_prefix) + "::" + ref.name);
        if (it != ctx.generic.end())
          for (auto *t : it->second)
            if (t->kind() == ref.kind && !t->owner && !t->partial)
              return t;
      }
      return nullptr;
    };
    auto apply_value_template =
        [&](const ValueTemplateRef &ref, const Loc &where,
            vector<TemplateArgument> &args) -> Result<Expr> {
      try {
        auto *c = resolve_value_template(ref, where);
        if (!c)
          return failure((ref.kind == TemplateKind::Variable
                              ? "unresolved variable template '"
                              : "unresolved concept '") +
                             ref.name + "'",
                         "E.lookup.name", where);
        if (ref.parameter) {
          auto values = TemplateMatch::resolve_head(
              ctx, def.params[*ref.parameter], args, where, &scope);
          if (!values)
            return std::unexpected(values.error());
          args = std::move(*values);
        }
        return p.apply_variable(*c, where, TemplateArguments(args), p, 0);
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code, where);
      }
    };
    auto form_type = [&](const TypePattern &pattern,
                         const vector<TemplateArgument> *locals = nullptr) {
      auto operand = env;
      if (locals)
        operand.parameters = locals;
      return pattern_type(pattern).substitute(operand, p);
    };
    auto query_type = [&](const DependentValue &id) -> Result<Ty> {
      if (id.type_query)
        return form_type(id.type_query);
      auto t = bound_type(*id.type_query_param, id.loc);
      if (!t)
        return failure("unbound type template parameter", "E.template", id.loc);
      return t;
    };
    auto form_argument = [&](const TemplateOperand &a, const Loc &where,
                             const vector<TemplateArgument> *locals =
                                 nullptr) -> Result<TemplateArgument> {
      if (!a.concept_ref.empty()) {
        auto *c = resolve_value_template(a.concept_ref, where);
        if (!c)
          return failure("unresolved concept template argument",
                         "E.lookup.name", where);
        return TemplateArgument{c->placeholder(ctx.types)};
      }
      if (a.pattern) {
        auto t = form_type(a.pattern, locals);
        if (!t)
          return std::unexpected(t.error());
        return TemplateArgument{*t};
      }
      if (a.type) {
        auto t = resolve_type(*a.type, where);
        if (!t)
          return std::unexpected(t.error());
        return TemplateArgument{*t};
      }
      auto operand = env;
      if (locals)
        operand.parameters = locals;
      if (a.is_decltype)
        operand.unevaluated = true;
      auto value = locals || a.is_decltype ? a.expression->substitute(operand)
                                           : self_fn(self_fn, *a.expression);
      if (!value)
        return std::unexpected(value.error());
      Expr e = *value;
      if (!a.is_decltype)
        return TemplateArgument{e->type, e};
      auto dt = ctx.types.decltype_of(e, where);
      if (!dt)
        return std::unexpected(dt.error());
      return TemplateArgument{*dt};
    };
    // An ellipsis in a template-id expands at this argument list, not at
    // an enclosing fold. An empty pack contributes no arguments.
    auto append_arguments =
        [&](vector<TemplateArgument> &args,
            const vector<TemplateOperand> &pattern, const Loc &where,
            const vector<TemplateArgument> *locals = nullptr) -> Result<void> {
      for (auto &a : pattern) {
        if (a.expansion.empty()) {
          auto arg = form_argument(a, where, locals);
          if (!arg)
            return std::unexpected(arg.error());
          args.push_back(*arg);
          continue;
        }
        if (a.concept_ref.empty()) {
          auto source = env;
          if (locals)
            source.parameters = locals;
          auto result = source.expand(a, where, p, args);
          if (!result)
            return result;
          continue;
        }
        auto index = *a.concept_ref.parameter;
        auto it = scope.packs.find(def.params[index].name);
        if (it == scope.packs.end() || !it->second.type)
          return failure("unbound concept parameter pack", "E.template.pack",
                         where);
        for (auto &name : it->second.names) {
          auto t = TemplateMatch::bound_type(ctx, scope, name, where, true);
          if (!t || !t->deduction || !t->deduction->is_concept)
            return failure("invalid concept pack element", "E.template.pack",
                           where);
          args.push_back({t});
        }
      }
      return {};
    };
    if (node.op == "requires") {
      p.scopes = {scope};
      p.ns = def.scope;
      p.template_depth = 1;
      vector<TemplateArgument> local_bindings;
      if (method_bindings)
        local_bindings = *method_bindings;
      for (const auto &rp : node.req_params) {
        auto tr = rp.type_pattern ? form_type(rp.type_pattern)
                                  : resolve_type(rp.type, rp.loc);
        if (!tr || !*tr || (*tr)->k == K::Void)
          return ctx.literal(node.loc, ctx.types[K::Bool], 0);
        // [expr.prim.req] Local parameters undergo the adjustments of
        // function parameters, including array and function decay.
        auto t = *tr;
        if (t->array() || t->k == K::Fn)
          t = ctx.types.decay(t);
        auto *v = ctx.variable(rp.name, t, rp.loc, Storage::Parameter);
        v->requirement_parameter = true;
        local_bindings.push_back({nullptr, ctx.use(v, rp.loc)});
      }
      for (const auto &req : node.requirements) {
        if (req.kind == DependentValue::Requirement::Kind::Type) {
          auto tr = req.type_pattern ? form_type(req.type_pattern)
                                     : resolve_type(req.type, req.loc);
          if (!tr || !*tr)
            return ctx.literal(node.loc, ctx.types[K::Bool], 0);
          continue;
        }
        auto requirement = env;
        requirement.parameters = &local_bindings;
        requirement.unevaluated =
            req.kind != DependentValue::Requirement::Kind::Nested;
        auto sub = req.expr->substitute(requirement);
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
            Ty res_t = ((*sub)->lvalue || (*sub)->xvalue)
                           ? ctx.types.ref((*sub)->type, (*sub)->xvalue)
                           : (*sub)->type;
            vector<TemplateArgument> cargs;
            cargs.push_back({res_t});
            if (!append_arguments(cargs, req.return_concept_args, req.loc,
                                  &local_bindings))
              return ctx.literal(node.loc, ctx.types[K::Bool], 0);
            try {
              auto ok =
                  apply_value_template(req.return_concept, req.loc, cargs);
              if (!ok)
                return ctx.literal(node.loc, ctx.types[K::Bool], 0);
              auto cv = try_constant(ctx, p.boolean(*ok));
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
    if (node.op == "template-id" && !node.value_template.empty()) {
      vector<TemplateArgument> args;
      args.reserve(node.value_arguments.size());
      if (auto added = append_arguments(args, node.value_arguments, node.loc);
          !added)
        return std::unexpected(added.error());
      return apply_value_template(node.value_template, node.loc, args);
    }
    // [expr.unary.op] Only the unparenthesized qualified-id can form a
    // pointer to member. Resolve it before ordinary value lookup, which
    // would require an object for a non-static field.
    bool address = node.op == "&" && !node.right && node.left &&
                   !node.left->parenthesized && node.left->op == "::";
    auto &id = address ? *node.left : node;
    if (id.op == "::" && (id.type_query_param || id.type_query) &&
        !id.field_name.empty()) {
      auto formed = query_type(id);
      if (!formed)
        return std::unexpected(formed.error());
      auto t = *formed;
      try {
        // [basic.lookup.qual] A dependent type can name an enumeration.
        // Its enumerators use ordinary qualified lookup, with no implicit
        // object or pointer-to-member interpretation.
        if (t->object())
          p.complete_class(t, id.loc);
        auto record = t->object() ? t->record : nullptr;
        if ((!record && t->k != K::Enum) || t->incomplete())
          return failure(
              "qualified member requires a complete class or enum type",
              "E.lookup.name", id.loc);
        if (record && address)
          if (auto member = p.member_address(t, id.field_name, node.loc))
            return member;
        auto name = "::" + t->plain->name + "::" + id.field_name;
        if (record && self && p.owner && p.owner->offset_to(record, false) >= 0)
          if (auto parent = p.member_owner(record, id.field_name, id.loc);
              parent && parent->field(id.field_name))
            return p.member(ctx.use(self, id.loc), name, id.loc, true, false,
                            nullptr, t);
        auto value = p.named(name, id.loc, record);
        return address ? p.unary("&", value, node.loc) : value;
      } catch (const Error &e) {
        return std::unexpected(e);
      }
    }
    if (node.is_destruction()) {
      auto object = self_fn(self_fn, *node.left);
      if (!object)
        return object;
      auto type = query_type(node);
      if (!type)
        return std::unexpected(type.error());
      try {
        auto operand = *object;
        if (node.op == "->~")
          operand = p.deref(p.arrow_pointer(operand, node.loc), node.loc);
        if (operand->type && operand->type->object())
          p.complete_class(operand->type, node.loc);
        return p.destructor_call(operand, *type,
                                 node.qualified_destroy ? *type : nullptr,
                                 node.loc, node.loc);
      } catch (const Error &e) {
        return std::unexpected(e);
      }
    }
    auto select_member = [&](Expr target, const string &id,
                             bool read_arguments) {
      if (node.op == "->")
        target = p.deref(p.arrow_pointer(target, node.loc), node.loc);
      if (target->type && target->type->object())
        p.complete_class(target->type, node.loc);
      if (!id.contains("::") || !target->type || !target->type->object())
        return p.member(target, id, node.loc, false, read_arguments);

      string name;
      Ty qualifier = nullptr;
      {
        p.scopes.push_back(scope);
        struct Leave {
          Parser &parser;
          ~Leave() { parser.leave(); }
        } leave{p};
        size_t start = 0;
        for (;;) {
          auto end = id.find("::", start);
          name += id.substr(start, end - start);
          if (end == string::npos)
            break;
          qualifier = start ? nullptr
                            : p.bind_member_qualifier(target->type->record,
                                                      name, node.loc);
          if (!qualifier) {
            p.require_type_access(name, node.loc);
            qualifier = p.resolve_qualifier(name, node.loc);
          }
          name += "::";
          start = end + 2;
        }
      }
      return p.member(target, name, node.loc, false, read_arguments, nullptr,
                      qualifier);
    };
    if ((node.op == "." || node.op == "->") && node.left &&
        node.is_member_call && !node.callee_name.empty()) {
      auto base = self_fn(self_fn, *node.left);
      if (!base)
        return base;
      Args eval_args;
      if (auto result = call_arguments(eval_args); !result)
        return std::unexpected(result.error());
      try {
        auto callee = select_member(*base, node.callee_name, false);
        vector<TemplateArgument> resolved;
        if (node.callee_template_args) {
          auto r =
              append_arguments(resolved, *node.callee_template_args, node.loc);
          if (!r)
            return std::unexpected(r.error());
        }
        return p.call(callee, std::move(eval_args), node.loc,
                      node.callee_template_args ? &resolved : nullptr);
      } catch (const Error &e) {
        // A call may instantiate a different body. Keep its diagnostic
        // and instantiation notes at the original point of failure.
        return std::unexpected(e);
      }
    }
    if ((node.op == "." || node.op == "->") && node.left &&
        !node.field_name.empty()) {
      auto base = self_fn(self_fn, *node.left);
      if (!base)
        return base;
      try {
        return select_member(*base, node.field_name, true);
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
        return std::unexpected(e);
      }
    }
    if (node.op == "this") {
      if (!self)
        return failure(
            "invalid use of 'this' outside a non-static member function",
            "E.sema", node.loc);
      if (owner && owner->lambda)
        return p.lambda_host(node.loc, false);
      return ctx.use(self, node.loc);
    }
    if (!node.field_name.empty()) {
      // A static member may be used before there is an object. Resolve it
      // in this specialization and instantiate its initializer only on use.
      if (owner) {
        auto it = ctx.globals.find(owner->name + "::" + node.field_name);
        if (it != ctx.globals.end() && it->second->owner == owner)
          return ctx.use(p.require_static(it->second, node.loc), node.loc);
      }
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
    if (node.string_bytes) {
      auto elem = ctx.types.qualify(ctx.types[node.literal_kind], true);
      auto &bytes = *node.string_bytes;
      size_t width = elem->size();
      if (!width || bytes.size() % width ||
          !bytes.ends_with(string(width, '\0')))
        return failure("invalid string literal in module interface",
                       "E.module.image", node.loc);
      return ctx.string_node(node.loc, elem, bytes);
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
        if (auto result = call_arguments(eval_args); !result)
          return std::unexpected(result.error());
        try {
          Expr obj = p.unary("*", ctx.use(self, node.loc), node.loc);
          return p.call(p.member(obj, node.callee_name, node.loc, false, true),
                        std::move(eval_args), node.loc);
        } catch (const Error &e) {
          return std::unexpected(e);
        }
      }
      Args eval_args;
      if (auto result = call_arguments(eval_args); !result)
        return std::unexpected(result.error());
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
        return p.invoke(f, std::move(eval_args), nullptr, node.loc, nullptr,
                        nullptr, owner);
      } catch (const Error &e) {
        return std::unexpected(e);
      }
    }
    if (!node.callee_name.empty()) {
      if (mod_prefix.empty())
        return failure("unresolved module function '" + node.callee_name + "'",
                       "E.init.member", node.loc);
      bool adl_only = node.call_lookup == CallLookup::AdlOnly;
      auto &paths = node.callee_paths;
      auto prefix = string(mod_prefix) + "::";
      auto full = adl_only ? node.callee_name
                           : prefix + (paths.empty() ? node.callee_name
                                                     : paths.front());
      Args eval_args;
      if (auto result = call_arguments(eval_args); !result)
        return std::unexpected(result.error());
      try {
        // Ordinary lookup is bound in the defining module. Only an
        // unqualified call can add candidates from associated namespaces.
        auto callee = ctx.make(N::Function, node.loc, nullptr, {}, full);
        if (node.callee_index) {
          // The provider already performed overload resolution here.
          // Never add candidates from a later declaration or an importer.
          if (node.callee_template_args) {
            auto set = ModuleVisibility::local_templates(ctx, full);
            if (node.callee_index > set.size())
              return failure("unknown template overload", "E.module.image",
                             node.loc);
            auto *selected = set[node.callee_index - 1];
            auto &params = selected->params;
            auto &args = *node.callee_template_args;
            bool pack = !params.empty() && params.back().pack;
            if (params.empty() || (pack ? args.size() + 1 < params.size()
                                        : args.size() != params.size()))
              return failure("invalid resolved template argument count",
                             "E.module.image", node.loc);
            for (size_t i = 0; i < args.size(); ++i) {
              auto &param = params[std::min(i, params.size() - 1)];
              if (param.template_params ||
                  (param.pack && &param != &params.back()) ||
                  param.type == bool(args[i].expression))
                return failure("invalid resolved template argument",
                               "E.module.image", node.loc);
            }
            p.pinned_templates[callee] = selected;
          } else {
            auto set = ModuleVisibility::local_functions(ctx, full);
            if (node.callee_index > set.size())
              return failure("unknown function overload", "E.module.image",
                             node.loc);
            auto *f = set[node.callee_index - 1];
            if (node.op == "function-id") {
              if (f->is_deleted || f->owner || f->local || f->function_template)
                return failure("invalid function binding", "E.module.image",
                               node.loc);
              return p.resolved_address(callee, f);
            }
            p.block_calls[callee].functions.push_back(f);
            p.block_calls[callee].parameters[f] = f->params;
          }
        }
        if (node.call_lookup != CallLookup::Qualified)
          p.unqualified_calls.insert(callee);
        if (adl_only)
          p.block_calls[callee] = {};
        if (paths.size() > 1) {
          auto &extra = p.additional_sets[callee];
          for (size_t i = 1; i < paths.size(); ++i)
            extra.push_back(prefix + paths[i]);
        }
        vector<TemplateArgument> targs;
        if (node.callee_template_args) {
          auto r =
              append_arguments(targs, *node.callee_template_args, node.loc);
          if (!r)
            return std::unexpected(r.error());
          for (auto &arg : *node.callee_template_args) {
            if ((arg.pattern && pattern_type(arg.pattern).dependent(def)) ||
                (arg.type && arg.type->type_param) ||
                (arg.expression &&
                 std::ranges::any_of(arg.expression->canonical_tokens(def),
                                     &Token::dependent_component))) {
              callee->type_dependence = TypeDependence::Dependent;
              break;
            }
          }
        }
        return p.call(callee, std::move(eval_args), node.loc,
                      node.callee_template_args ? &targs : nullptr);
      } catch (const Error &e) {
        return std::unexpected(e);
      }
    }
    if (node.op == "fold" && node.expansion && node.left) {
      Expr init = nullptr;
      if (node.right) {
        auto result = self_fn(self_fn, *node.right);
        if (!result)
          return result;
        init = *result;
      }
      Args elems;
      if (auto result = env.expand(node, elems); !result)
        return std::unexpected(result.error());
      try {
        if (elems.empty()) {
          if (init)
            return init;
          if (node.fold_op == "&&" || node.fold_op == "||")
            return ctx.literal(node.loc, ctx.types[K::Bool], node.fold_op == "&&");
          if (node.fold_op == ",")
            return p.convert(ctx.literal(node.loc, ctx.types[K::Int], 0),
                             ctx.types[K::Void], Parser::Conversion::Explicit);
          return failure("empty unary fold expression", "E.template.fold",
                         node.loc);
        }
        if (!node.fold_right) {
          Expr acc = init ? init : elems.front();
          for (size_t i = init ? 0 : 1; i < elems.size(); ++i)
            acc = p.binary(node.fold_op, acc, elems[i], node.loc);
          return acc;
        }
        Expr acc = init ? init : elems.back();
        for (size_t i = elems.size() - size_t(!init); i > 0; --i)
          acc = p.binary(node.fold_op, elems[i - 1], acc, node.loc);
        return acc;
      } catch (const Error &e) {
        return failure(e.what(), e.code.empty() ? "E.template" : e.code,
                       node.loc);
      }
    }
    if (node.pack_index_param && node.pack_index_is_method && node.left) {
      auto method_pack_bindings = function_pack(*node.pack_index_param);
      if (!method_pack_bindings)
        return failure("unbound method parameter pack", "E.template.pack",
                       node.loc);
      auto idx_res = self_fn(self_fn, *node.left);
      if (!idx_res)
        return idx_res;
      auto pos = Parser::checked_pack_index(
          ctx, *idx_res, method_pack_bindings->size(), node.loc, &p);
      if (!pos)
        return std::unexpected(pos.error());
      return (*method_pack_bindings)[*pos];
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
      auto pos = Parser::checked_pack_index(
          ctx, *idx_res, pit->second.names.size(), node.loc, &p);
      if (!pos)
        return std::unexpected(pos.error());
      auto vit = scope.vars.find(pit->second.names[*pos]);
      if (vit == scope.vars.end() || !vit->second || !vit->second->folded)
        return failure("unbound value pack element", "E.template.pack",
                       node.loc);
      return vit->second->folded;
    }
    if (node.pack_size_method_param) {
      auto method_pack_bindings = function_pack(*node.pack_size_method_param);
      if (!method_pack_bindings)
        return failure("unbound method parameter pack", "E.template.pack",
                       node.loc);
      auto e = ctx.literal(node.loc, ctx.types.size_type(),
                           method_pack_bindings->size());
      e->integer_literal = false;
      e->type_dependence = TypeDependence::Independent;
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
      e->type_dependence = TypeDependence::Independent;
      return e;
    }
    if ((node.op == "sizeof" || node.op == "alignof") && node.cast_kind) {
      Ty t = ctx.types[*node.cast_kind];
      auto e = ctx.literal(node.loc, ctx.types.size_type(),
                           node.op == "sizeof" ? t->size() : t->align());
      e->integer_literal = false;
      e->type_dependence = TypeDependence::Independent;
      return e;
    }
    if (node.op == "sizeof-expr" && node.left) {
      auto operand = env;
      operand.unevaluated = true;
      auto sub = node.left->substitute(operand);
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
      e->type_dependence = TypeDependence::Independent;
      return e;
    }
    if ((node.type_query_param || node.type_query) && node.op != "cast") {
      auto formed = query_type(node);
      if (!formed)
        return std::unexpected(formed.error());
      auto t = *formed;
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
      if (!t || t->k == K::Void || t->k == K::Fn || t->incomplete())
        return failure(node.op + " requires a complete object type",
                       "E.template", node.loc);
      auto e = ctx.literal(node.loc, ctx.types.size_type(),
                           node.op == "sizeof" ? t->size() : t->align());
      e->integer_literal = false;
      e->type_dependence = TypeDependence::Independent;
      return e;
    }
    if (node.method_param) {
      auto index = *node.method_param;
      if (!method_bindings || index >= method_bindings->size() ||
          !(*method_bindings)[index].value)
        return failure("unbound method parameter", "E.template", node.loc);
      auto value = (*method_bindings)[index].value;
      // The binding describes the declaration, while conversions and other
      // diagnostics belong to this use. Keep the other uses independent.
      if (value->kind == N::Name && value->var) {
        value = &ctx.nodes.emplace_back(*value);
        value->loc = node.loc;
      }
      return value;
    }
    if (node.parameter) {
      auto index = *node.parameter;
      Expr value = nullptr;
      if (bindings) {
        if (index < bindings->size())
          value = (*bindings)[index].value;
      } else {
        if (index >= def.params.size())
          return failure("unbound constant template parameter", "E.template",
                         node.loc);
        const auto &name = def.params[index].name;
        if (scope.parameter_owner && p.hiding_member(scope, name, &node.loc)) {
          p.scopes.back() = scope;
          return p.named(name, node.loc);
        }
        auto it = scope.vars.find(name);
        if (it != scope.vars.end())
          value = it->second->folded;
      }
      if (!value)
        return failure("unbound constant template parameter", "E.template",
                       node.loc);
      return value;
    }
    if (!node.left && node.op.empty()) {
      if (node.literal_kind == K::Enum) {
        if (!node.enum_type)
          return failure("unresolved enumeration constant in template pattern",
                         "E.template", node.loc);
        auto e = ctx.literal(node.loc, node.enum_type, node.literal);
        e->integer_literal = false;
        e->type_dependence = TypeDependence::Independent;
        return e;
      }
      auto e =
          ctx.literal(node.loc, ctx.types[node.literal_kind], node.literal);
      e->integer_literal = !node.is_character && node.literal_kind >= K::Int &&
                           node.literal_kind <= K::ULLong;
      // Literal type and null pointer constant status are independent.
      e->type_dependence = TypeDependence::Independent;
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
    if (node.op == "cast" && (node.functional_cast || node.left)) {
      Ty target = nullptr;
      if (node.type_query) {
        auto formed = form_type(node.type_query);
        if (!formed)
          return std::unexpected(formed.error());
        target = *formed;
      } else if (node.cast_param) {
        auto index = *node.cast_param;
        if (index >= def.params.size())
          return failure("unbound type template parameter", "E.template",
                         node.loc);
        target = bound_type(index, node.loc);
        if (!target)
          return failure("unbound type template parameter", "E.template",
                         node.loc);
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
        if (!target->ref() && target->k != K::Void) {
          p.complete_class(target, node.loc);
          // Functional conversions use the ordinary initializer, including
          // its diagnostics at the opening brace for an incomplete class.
          if (!node.functional_cast &&
              (target->incomplete() ||
               (!target->scalar() && !target->object())))
            return failure("invalid cast target type", "E.template", node.loc);
        }
        Expr inner = nullptr;
        Expr result;
        if (node.functional_cast) {
          p.require_destructor(target, node.loc);
          Args args;
          Expr braces = nullptr;
          if (node.left && node.left->is_init) {
            braces = env.initializer(*node.left);
          } else if (node.left) {
            auto value = self_fn(self_fn, *node.left);
            if (!value)
              return value;
            args.push_back(*value);
          } else if (auto expanded = call_arguments(args); !expanded)
            return std::unexpected(expanded.error());
          if (args.size() == 1)
            inner = args.front();
          else if (braces && braces->children.size() == 1)
            inner = braces->children.front();
          result = p.functional_conversion(target, node.loc, std::move(args),
                                           braces);
        } else {
          auto value = self_fn(self_fn, *node.left);
          if (!value)
            return value;
          inner = *value;
          result = p.named_cast(Token{Kind::Id, "static_cast", node.loc}, inner,
                                target);
        }
        // A no-op cast can share the node of an argument used again
        // elsewhere in the body. Only the cast has the target dependence.
        if (result == inner)
          result = &ctx.nodes.emplace_back(*result);
        result->type_dependence =
            node.cast_param || (node.type_query &&
                                pattern_type(node.type_query).dependent(def))
                ? TypeDependence::Dependent
                : TypeDependence::Independent;
        return result;
      } catch (const Error &e) {
        if (node.functional_cast)
          return std::unexpected(e);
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
