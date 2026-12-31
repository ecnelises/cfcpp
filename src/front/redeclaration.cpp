#include "front/constraints.hpp"
#include "front/lexical.hpp"
#include "front/match.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <ranges>

namespace cf::front {
// A saved declaration already has balanced groups. Include the entire
// explicit-specifier or attribute group when scanning its leading tokens.
size_t specifier_end(std::span<const Token> body, size_t start) {
  size_t i = start;
  if (body[i].is("explicit")) {
    if (++i == body.size() || !body[i].is("("))
      return i;
  } else if (!body[i].is("[") || i + 1 == body.size() || !body[i + 1].is("["))
    return i + 1;
  auto open = body[i].text;
  auto close = open == "(" ? ")" : "]";
  int depth = 0;
  do {
    auto &t = body[i++];
    depth += int(t.is(open)) - int(t.is(close));
  } while (i < body.size() && depth);
  return i;
}

Tokens::iterator parameter_default(Tokens &form) {
  TemplateNesting nesting;
  for (size_t i = 0; i < form.size(); ++i) {
    if (nesting.top_level() && form[i].is("="))
      return form.begin() + i;
    nesting.advance(form[i], std::span(form).first(i));
  }
  return form.end();
}

// Deduce and compare parameter types without attribute tokens. Keep the
// original declaration for instantiation, including any annotations.
Loc strip_parameter_attributes(Tokens &form) {
  Loc indeterminate;
  int depth = 0;
  for (size_t i = 0; i + 1 < form.size();) {
    if (form[i].is("[") && form[i + 1].is("[")) {
      auto end = specifier_end(form, i);
      if (!depth && end > i + 4 && !form[i + 2].is("using")) {
        int nesting = 0;
        for (size_t j = i + 2; j + 2 < end; ++j) {
          auto &t = form[j];
          if (!nesting && (j == i + 2 || form[j - 1].is(",")) &&
              t.is("indeterminate") && !form[j + 1].is("::"))
            indeterminate = t.loc;
          if (t.is("(") || t.is("[") || t.is("{"))
            ++nesting;
          if (t.is(")") || t.is("]") || t.is("}"))
            --nesting;
        }
      }
      form.erase(form.begin() + i, form.begin() + end);
      continue;
    }
    auto &t = form[i++];
    if (!depth && t.is("="))
      break;
    depth += int(t.is("(") || t.is("[")) - int(t.is(")") || t.is("]"));
  }
  return indeterminate;
}

// An identifier following a complete type names a parameter. Do not strip
// the last component of a qualified type, or the sole name in "const T".
size_t parameter_id(std::span<const Token> form) {
  bool type = false;
  int depth = 0;
  for (size_t i = 0; i < form.size(); ++i) {
    auto &t = form[i];
    if (!depth && t.is("="))
      break;
    if (!depth && t.id() && !t.object_qualifier() && !keyword(t.text) &&
        (!i || !form[i - 1].is("::")) &&
        (i + 1 == form.size() || form[i + 1].is("[") || form[i + 1].is("(") ||
         form[i + 1].is("=")) &&
        type)
      return i;
    if (!depth && t.id() && !t.object_qualifier() && !t.is("this") &&
        !t.is("typename") && !t.is("class") && !t.is("struct") &&
        !t.is("enum") && !t.is("union"))
      type = true;
    if (t.is("(") || t.is("<") || t.is("["))
      ++depth;
    if (depth && (t.is(")") || t.is(">") || t.is("]")))
      --depth;
    if (t.is(">>"))
      depth = std::max(0, depth - 2);
    // A pointer or reference to a function or array has a parenthesized
    // declarator. Do not interpret the operand of decltype(*p) as one.
    if (depth == 1 && i >= 2 && i + 1 < form.size() && form[i + 1].is(")") &&
        t.id() && !t.object_qualifier() && !keyword(t.text)) {
      auto p = i;
      if (form[p - 1].is("..."))
        --p;
      while (p && form[p - 1].object_qualifier())
        --p;
      if (p >= 2 &&
          (form[p - 1].is("*") || form[p - 1].is("&") ||
           form[p - 1].is("&&")) &&
          (form[p - 2].is("(") || form[p - 2].is("::")) &&
          !(p >= 3 && form[p - 3].is("decltype")))
        return i;
    }
  }
  return form.size();
}

namespace {
// [temp.over.link] Preserve the dependent token sequence. Two templates
// which happen to substitute to the same function type are still distinct.
// Names of template and function parameters denote positions in the list.
using Names = Map<string>;

// A member template has two or more template heads. Compare and mangle
// the enclosing parameters by depth and position, even when their types
// coincide. Keep their spellings for lookup in each declaration.
Names enclosing_parameters(const Template &def) {
  Names names;
  size_t depth = 0;
  for (const auto &scope : def.environment) {
    if (!scope.parameter_head)
      continue;
    const auto &params = scope.parameter_head->params;
    auto prefix = "$C" + to_string(depth++) + ".";
    for (size_t i = 0; i < params.size(); ++i)
      names[params[i].name] = prefix + to_string(i);
  }
  return names;
}

void bind_enclosing_parameters(const Template &def, NormalizedArguments &args) {
  for (auto &scope : def.environment)
    if (auto head = scope.parameter_head)
      for (auto &param : head->params)
        args.parameter_type(param);
  for (auto &[name, slot] : enclosing_parameters(def)) {
    Token id{Kind::Id, slot, def.loc};
    id.template_parameter = true;
    args.tokens[name] = {std::move(id)};
  }
}

Names renamed(const Names &from, const Names &to) {
  Names result;
  for (auto &[name, index] : from)
    for (auto &[id, position] : to)
      if (position == index) {
        result[name] = id;
        break;
      }
  return result;
}

// A name selected through a qualifier is not a template parameter.
bool selector(const Token &token) {
  return token.is("::") || token.is(".") || token.is("->");
}

// [temp.constr.atomic] Only parameters with fixed mappings can take
// part in constant evaluation. A positional name denotes the surrounding
// template even when its caller supplies the corresponding concrete type.
bool fixed_scope(Scope &scope, const Template &head,
                 std::span<const Token> tokens,
                 const NormalizedArguments &source) {
  bool qualified = false;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &tok = tokens[i];
    if (tok.is("...")) {
      // A sizeof... query on a bound enclosing pack has a fixed value,
      // even in a member template. An expansion or a query on this head's
      // own symbolic pack must remain dependent.
      if (!i || !tokens[i - 1].is("sizeof") || i + 3 >= tokens.size() ||
          !tokens[i + 1].is("(") || !tokens[i + 2].id() ||
          !tokens[i + 3].is(")"))
        return false;
      auto &id = tokens[i + 2].text;
      if (source.packs.contains(id) ||
          std::ranges::none_of(head.environment, [&](const Scope &outer) {
            return outer.packs.contains(id);
          }))
        return false;
    }
    if (!qualified && tok.id()) {
      auto slot =
          std::ranges::find(head.params, tok.text, &TemplateParam::name);
      if (slot != head.params.end() || source.tokens.contains(tok.text)) {
        if (auto it = source.constants.find(tok.text);
            it != source.constants.end())
          scope.vars[tok.text] = it->second;
        else if (auto type = source.types.find(tok.text);
                 type != source.types.end()) {
          if (slot != head.params.end())
            scope.bind_type(*slot, tok.text, type->second);
          else
            scope.names[tok.text] = type->second;
        } else
          return false;
      }
    }
    qualified = selector(tok) || (qualified && tok.is("template"));
  }
  return true;
}

string key(std::span<const Token> tokens, const Names &names) {
  string value;
  bool qualified = false;
  for (auto &token : tokens) {
    auto it = names.find(token.text);
    value += qualified || it == names.end() ? token.text : it->second;
    value += ' ';
    qualified = selector(token) || (qualified && token.is("template"));
  }
  return value;
}
string parameter_key(const TemplateParam &p, const Names &names) {
  return p.value_type ? p.value_type->name + " " : key(p.declared, names);
}

// The first parameter of an inner head is distinct from the first
// parameter of every enclosing head, including in their constraints.
string parameter_slot(size_t depth, size_t index) {
  return depth ? "$T" + to_string(depth) + "." + to_string(index)
               : "$T" + to_string(index);
}

string nested_constraint(const TemplateParam &param, const Names &names,
                         bool semantic) {
  if (!semantic || !param.template_constraint_expr)
    return key(param.template_constraint, names);
  auto head = param.parameter_head({});
  auto &context = head.constraint_context ? *head.constraint_context : head;
  return key(head.constraint_expr->canonical_tokens(context), names);
}

bool equivalent(const vector<TemplateParam> &a, const vector<TemplateParam> &b,
                Names &left, Names &right, size_t depth = 0,
                const Parser *parser = nullptr, const Template *first = nullptr,
                const Template *second = nullptr) {
  if (a.size() != b.size())
    return false;
  for (size_t i = 0; i < a.size(); ++i) {
    auto &x = a[i];
    auto &y = b[i];
    if (x.pack != y.pack || x.type != y.type ||
        x.template_kind != y.template_kind ||
        bool(x.template_params) != bool(y.template_params))
      return false;
    if (!x.type && parameter_key(x, left) != parameter_key(y, right)) {
      auto lhs = canonical_value_type(x, parser, first, left);
      if (!lhs || lhs != canonical_value_type(y, parser, second, right))
        return false;
    }
    if (x.template_params) {
      auto nested_left = left, nested_right = right;
      bool semantic =
          (x.template_constraint.empty() && x.template_constraint_expr) ||
          (y.template_constraint.empty() && y.template_constraint_expr);
      if (!equivalent(*x.template_params, *y.template_params, nested_left,
                      nested_right, depth + 1, parser, first, second) ||
          nested_constraint(x, nested_left, semantic) !=
              nested_constraint(y, nested_right, semantic))
        return false;
    }
    left[x.name] = right[y.name] = parameter_slot(depth, i);
  }
  return true;
}

// [basic.link, temp.over.link] Keep the written form for two source
// declarations. For a declaration-only import compare the bound operands
// on both sides, without its synthetic grouping parentheses.
bool matching_heads(const Template &a, const Template &b, Names &left,
                    Names &right, const Parser *parser) {
  if (!equivalent(a.params, b.params, left, right, 0, parser, &a, &b))
    return false;
  if ((a.semantic_constraint || b.semantic_constraint) && a.constraint_expr &&
      b.constraint_expr)
    return key(a.constraint_expr->canonical_tokens(a), left) ==
           key(b.constraint_expr->canonical_tokens(b), right);
  return key(a.constraint, left) == key(b.constraint, right);
}

struct Signature {
  string value, constant, exception;
  Tokens exception_tokens;
  string constraint_key, conversion_key, tail_key;
  string trailing_requires_key;
  Tokens result_tokens;
  vector<Tokens> param_tokens;
  vector<string> param_keys;
  Tokens object_param;
  bool is_const = false, is_volatile = false;
  string ref_qual;
  Tokens member_specifiers;
  bool vector_call = false;
  size_t name_at = 0;
  vector<size_t> starts;
  vector<Loc> indeterminate;
  vector<size_t> ends;
  vector<Tokens> defaults;
  Names names;
  size_t contract_at = 0;
  Tokens contracts;
};

// A function template can acquire a definition before any specialization
// is formed. Retain the predicates independently of correspondence and
// translate the first declaration's parameter names into the definition.
size_t contract_suffix(Signature &sig, std::span<const Token> body,
                       size_t suffix, size_t stop) {
  auto begin = stop;
  auto group_start = [&](size_t &i, string_view open, string_view close) {
    int nesting = 0;
    do {
      auto &t = body[--i];
      nesting += int(t.is(close)) - int(t.is(open));
    } while (i > suffix && nesting);
  };
  vector<Tokens> sequence;
  while (begin > suffix && body[begin - 1].is(")")) {
    auto i = begin;
    group_start(i, "(", ")");
    auto open = i;
    while (i > suffix && body[i - 1].is("]"))
      group_start(i, "[", "]");
    if (i <= suffix || !(body[i - 1].is("pre") || body[i - 1].is("post")))
      break;
    --i;
    auto &clause = sequence.emplace_back();
    clause.push_back(body[i]);
    clause.push_back(body[open]);
    size_t first = open + 1;
    string result;
    if (body[i].is("post") && first < begin && body[first].id()) {
      auto colon = first + 1;
      while (colon < begin && body[colon].is("[")) {
        int depth = 0;
        do {
          auto &t = body[colon++];
          depth += int(t.is("[")) - int(t.is("]"));
        } while (depth && colon < begin);
      }
      if (colon < begin && body[colon].is(":")) {
        clause.push_back(body[first]);
        result = body[first].text;
        clause.back().text = "$R";
        clause.push_back(body[colon]);
        first = colon + 1;
      }
    }
    for (auto j = first; j < begin; ++j) {
      auto &t = clause.emplace_back(body[j]);
      auto &before = body[j - 1];
      if (!t.id() || before.is(".") || before.is("->") || before.is("::"))
        continue;
      if (t.text == result)
        t.text = "$R";
      else if (auto it = sig.names.find(t.text); it != sig.names.end())
        t.text = it->second;
    }
    begin = i;
  }
  sig.contract_at = begin;
  for (auto &clause : sequence | std::views::reverse)
    sig.contracts.insert(sig.contracts.end(), clause.begin(), clause.end());
  return begin;
}

std::optional<Signature> signature(const Template &def, Names mapping,
                                   bool skip_object = false,
                                   Context *semantic = nullptr) {
  auto name = unqualified(def.name);
  auto body = std::span(def.body);
  auto width = 1 + def.conversion_type.size();
  Signature result;
  result.names = std::move(mapping);
  auto &names = result.names;
  // Rebuilding an imported declaration inserts grouping parentheses.
  // Compare bound predicates on both sides of that boundary, even if
  // the new definition has a body outside the declaration image subset.
  vector<string> parameters;
  vector<size_t> packs;
  auto predicate = [&](std::span<const Token> tokens, ValuePattern pattern) {
    if (semantic && !tokens.empty()) {
      if (!pattern)
        pattern = DependentValue::parse(
            *semantic, def, tokens, ValueForm::Expression,
            {.method_params = parameters, .method_packs = packs});
      if (pattern)
        return key(pattern->canonical_tokens(def), names);
    }
    return key(tokens, names);
  };
  result.constraint_key = predicate(def.constraint, def.constraint_expr);
  result.value = result.constraint_key + "|";
  Tokens leading_type;
  size_t i = 0;
  while (i + width < body.size() &&
         !(body[i].is(name) && body[i + width].is("("))) {
    auto &t = body[i];
    auto next = specifier_end(body, i);
    if (t.is("constexpr") || t.is("consteval"))
      result.constant = t.text;
    else if (t.is("__vectorcall") && i + 1 + width < body.size() &&
             body[i + 1].is(name) && body[i + 1 + width].is("("))
      result.vector_call = true;
    else if (def.owner && (t.is("static") || t.is("explicit")))
      result.member_specifiers.insert(result.member_specifiers.end(),
                                      body.begin() + i, body.begin() + next);
    else if (!t.is("inline") && !t.is("extern") && !t.is("friend") &&
             !(next > i + 1 && t.is("[")))
      leading_type.insert(leading_type.end(), body.begin() + i,
                          body.begin() + next);
    i = next;
  }
  result.name_at = i;
  auto result_type = key(leading_type, names);
  result.result_tokens = leading_type;
  auto open = i + width;
  if (open >= body.size())
    return {};
  result.conversion_key = key(body.subspan(i + 1, width - 1), names);
  result.value += "$F " + result.conversion_key;
  int depth = 1;
  auto end = open;
  while (++end < body.size()) {
    depth += int(body[end].is("(")) - int(body[end].is(")"));
    if (!depth)
      break;
  }
  if (depth || end + 1 >= body.size())
    return {};
  auto offset = open + 1;
  auto params = split_arguments(
      Tokens(def.body.begin() + offset, def.body.begin() + end));
  for (size_t pi = 0; pi < params.size(); ++pi) {
    auto &param = params[pi];
    auto eq = parameter_default(param);
    result.starts.push_back(offset);
    result.ends.push_back(offset + (eq - param.begin()));
    offset += param.size() + 1;
    result.defaults.emplace_back(eq, param.end());
    param.erase(eq, param.end());
    result.indeterminate.push_back(strip_parameter_attributes(param));
    size_t id = parameter_id(param);
    if (semantic) {
      if (std::ranges::find(param, "...", &Token::text) != param.end())
        packs.push_back(pi);
      parameters.push_back(id == param.size() ? string{} : param[id].text);
    }
    if (id != param.size()) {
      if (!(skip_object && pi == 0))
        names[param[id].text] = "$A" + to_string(result.param_keys.size() + 1);
      param.erase(param.begin() + id);
    }
    auto pkey = key(param, names);
    if (skip_object && pi == 0)
      result.object_param = param;
    else {
      result.param_tokens.push_back(param);
      result.param_keys.push_back(pkey);
      result.value += "|" + pkey;
    }
  }
  auto stop = body.size() - 1;
  if (body.back().is("}")) {
    depth = 1;
    while (stop && depth) {
      auto &t = body[--stop];
      depth += int(t.is("}")) - int(t.is("{"));
    }
  } else if (stop >= 2 && body[stop - 2].is("="))
    stop -= 2;
  // A constructor's mem-initializer-list is part of the definition,
  // outside the signature used for redeclaration matching.
  if (def.constructor) {
    int nesting = 0;
    for (size_t i = end + 1; i < stop; ++i) {
      nesting += int(body[i].is("(")) - int(body[i].is(")"));
      if (!nesting && body[i].is(":")) {
        stop = i;
        break;
      }
    }
  }
  // In a function-try-block the protected statement and the handlers
  // are part of the definition only.
  for (auto i = end + 1; i < stop; ++i)
    if (body[i].is("try")) {
      stop = i;
      break;
    }
  if (stop <= end)
    return {};
  size_t suffix = end + 1;
  while (suffix < stop &&
         (body[suffix].is("const") || body[suffix].is("volatile") ||
          body[suffix].is("&") || body[suffix].is("&&"))) {
    if (body[suffix].is("const"))
      result.is_const = true;
    else if (body[suffix].is("volatile"))
      result.is_volatile = true;
    else
      result.ref_qual = body[suffix].text;
    result.value += key(body.subspan(suffix, 1), names);
    ++suffix;
  }
  if (suffix < stop && body[suffix].is("noexcept")) {
    ++suffix;
    result.exception = "true ";
    if (suffix < stop && body[suffix].is("(")) {
      size_t first = ++suffix;
      depth = 1;
      for (; suffix < stop && depth; ++suffix)
        depth += int(body[suffix].is("(")) - int(body[suffix].is(")"));
      if (depth)
        return {};
      result.exception_tokens.assign(body.begin() + first,
                                     body.begin() + suffix - 1);
      result.exception = predicate(
          result.exception_tokens,
          def.func_pattern ? def.func_pattern->noexcept_expr : nullptr);
      if (result.exception == "false ")
        result.exception.clear();
    }
  }
  stop = contract_suffix(result, body, suffix, stop);
  // [temp.over.link] A declared result can precede the name or follow
  // the parameter list. Keep the trailing requires-clause separate.
  if (result_type == "auto " && suffix < stop && body[suffix].is("->")) {
    auto first = ++suffix;
    int nesting = 0;
    while (suffix < stop && (nesting || !body[suffix].is("requires"))) {
      auto &token = body[suffix++];
      nesting += int(token.is("(") || token.is("[") || token.is("{")) -
                 int(token.is(")") || token.is("]") || token.is("}"));
    }
    result.result_tokens.assign(body.begin() + first, body.begin() + suffix);
    result_type = key(result.result_tokens, names);
  }
  auto tail = body.subspan(suffix, stop - suffix);
  if (semantic && !tail.empty() && tail.front().is("requires"))
    result.trailing_requires_key =
        "requires " +
        predicate(tail.subspan(1), def.func_pattern
                                       ? def.func_pattern->trailing_constraint
                                       : nullptr);
  else
    result.trailing_requires_key = key(tail, names);
  result.tail_key = ")" + result.trailing_requires_key + "$R " + result_type;
  result.value += result.tail_key;
  return result;
}

void replace_tokens(Tokens &target, const Map<Tokens> &replacements) {
  Tokens out;
  bool qualified = false;
  for (auto &token : target) {
    if (!qualified && token.id()) {
      if (auto it = replacements.find(token.text); it != replacements.end()) {
        out.insert(out.end(), it->second.begin(), it->second.end());
        qualified = false;
        continue;
      }
    }
    out.push_back(token);
    qualified = selector(token) || (qualified && token.is("template"));
  }
  target = std::move(out);
}

// [dcl.decl], [dcl.typedef] Locate the missing declarator-id in a
// normalized type-id. An alias composes at that position. For example,
// P = T[3] gives T(*)[3] for P*, and T(*[2])[3] for P*[2].
using Spelling = std::span<const Token>;

bool indirect_declarator(Spelling tokens) {
  if (tokens.empty())
    return false;
  if (tokens.front().is("*") || tokens.front().is("&") ||
      tokens.front().is("&&"))
    return true;
  // A nested-name-specifier followed by * is a member pointer. In
  // particular, (T C::*) is a parameter list, (C::*) a declarator.
  TemplateNesting nesting;
  bool component = false;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (nesting.top_level()) {
      if (t.is("*"))
        return i && tokens[i - 1].is("::");
      if (t.is("::"))
        component = false;
      else if (t.id() && !component)
        component = true;
      else if (!t.is("<") || !component)
        break;
    }
    nesting.advance(t, tokens.first(i));
  }
  return false;
}

struct DeclaratorSite {
  size_t position;
  size_t qualifiers;
  bool reference;
  bool suffix;
  bool function;
};

DeclaratorSite declarator_site(Spelling tokens) {
  TemplateNesting nesting;
  size_t cv = 0;
  bool reference = false;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (nesting.top_level()) {
      if (t.is("(") && !(i && tokens[i - 1].is("decltype"))) {
        if (indirect_declarator(tokens.subspan(i + 1)))
          continue;
        return {i, cv, reference, true, true};
      }
      if (t.is("[") || t.is(")"))
        return {i, cv, reference, t.is("["), false};
      if (t.is("*"))
        cv = i + 1;
      if (t.is("&") || t.is("&&"))
        reference = true;
    }
    nesting.advance(t, tokens.first(i));
  }
  return {tokens.size(), cv, reference, false, false};
}

void compose_declarator(Tokens &type, Tokens declarator,
                        const DeclaratorSite &site, const Loc &loc) {
  if (site.suffix && indirect_declarator(declarator)) {
    declarator.insert(declarator.begin(), Token{Kind::Punct, "(", loc});
    declarator.push_back({Kind::Punct, ")", loc});
  }
  type.insert(type.begin() + site.position, declarator.begin(),
              declarator.end());
}

Tokens type_to_tokens(Ty type, const Loc &loc) {
  Tokens out;
  if (!type)
    return out;
  if (type->array() || type->ptr() || type->ref() || type->member() ||
      type->k == K::Fn) {
    out = type_to_tokens(type->elem, loc);
    Tokens part;
    if (type->array()) {
      part.push_back({Kind::Punct, "[", loc});
      if (type->count > 0)
        part.push_back({Kind::Number, to_string(type->count), loc});
      part.push_back({Kind::Punct, "]", loc});
    } else if (type->k == K::Fn) {
      part.push_back({Kind::Punct, "(", loc});
      for (auto arg : type->params) {
        if (part.size() > 1)
          part.push_back({Kind::Punct, ",", loc});
        auto param = type_to_tokens(arg, loc);
        part.insert(part.end(), param.begin(), param.end());
      }
      if (type->variadic) {
        if (part.size() > 1)
          part.push_back({Kind::Punct, ",", loc});
        part.push_back({Kind::Punct, "...", loc});
      }
      part.push_back({Kind::Punct, ")", loc});
      if (type->function_const)
        part.push_back({Kind::Id, "const", loc});
      if (type->function_volatile)
        part.push_back({Kind::Id, "volatile", loc});
      if (type->function_ref != K::Void)
        part.push_back(
            {Kind::Punct, type->function_ref == K::Ref ? "&" : "&&", loc});
      if (type->no_throw)
        part.push_back({Kind::Id, "noexcept", loc});
      if (type->vector_call)
        part.insert(part.begin(), Token{Kind::Id, "__vectorcall", loc});
    } else if (type->ref()) {
      part.push_back({Kind::Punct, type->k == K::RRef ? "&&" : "&", loc});
    } else {
      if (type->member()) {
        part = type_to_tokens(type->record->type, loc);
        part.push_back({Kind::Punct, "::", loc});
      }
      part.push_back({Kind::Punct, "*", loc});
      if (type->is_const)
        part.push_back({Kind::Id, "const", loc});
      if (type->is_volatile)
        part.push_back({Kind::Id, "volatile", loc});
      if (type->is_unaligned)
        part.push_back({Kind::Id, "__unaligned", loc});
    }
    compose_declarator(out, std::move(part), declarator_site(out), loc);
    return out;
  }
  if (type->is_const)
    out.push_back({Kind::Id, "const", loc});
  if (type->is_volatile)
    out.push_back({Kind::Id, "volatile", loc});
  if (type->is_unaligned)
    out.push_back({Kind::Id, "__unaligned", loc});
  auto name = string_view(type->plain->name);
  size_t pos = 0;
  while (pos < name.size()) {
    while (pos < name.size() && name[pos] == ' ')
      ++pos;
    if (pos >= name.size())
      break;
    if (name.substr(pos, 2) == "::") {
      out.push_back({Kind::Punct, "::", loc});
      pos += 2;
      continue;
    }
    size_t start = pos;
    while (pos < name.size() && name[pos] != ' ' && name.substr(pos, 2) != "::")
      ++pos;
    out.push_back({Kind::Id, string(name.substr(start, pos - start)), loc});
  }
  return out;
}

Tokens apply_cv(Tokens tokens, bool add_c, bool add_v, bool add_u,
                const Loc &loc) {
  if ((!add_c && !add_v && !add_u) || tokens.empty())
    return tokens;
  auto site = declarator_site(tokens);
  if (site.reference || site.function)
    return tokens;
  size_t i = site.qualifiers;
  // The pointee, result type and parameter types retain their own cv.
  // Qualifying an array qualifies its elements.
  auto insert = [&](string_view qualifier, bool requested) {
    if (i < tokens.size() && tokens[i].is(qualifier))
      ++i;
    else if (requested) {
      tokens.insert(tokens.begin() + i,
                    Token{Kind::Id, string(qualifier), loc});
      ++i;
    }
  };
  insert("const", add_c);
  insert("volatile", add_v);
  insert("__unaligned", add_u);
  return tokens;
}

Tokens collapse_refs_and_cv(Tokens tokens) {
  Tokens result;
  bool base = true, c = false, v = false, u = false;
  TemplateNesting nesting;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (base && nesting.top_level()) {
      if (t.object_qualifier()) {
        c |= t.is("const");
        v |= t.is("volatile");
        u |= t.is("__unaligned");
        continue;
      }
      if (t.is("*") || t.is("&") || t.is("&&") || t.is("[") ||
          (t.is("(") && (result.empty() || !result.back().is("decltype"))))
        base = false;
    }
    if (base)
      nesting.advance(t, result);
    if ((t.is("&") || t.is("&&")) && !result.empty() &&
        (result.back().is("&") || result.back().is("&&"))) {
      if (t.is("&"))
        result.back().text = "&";
      continue;
    }
    if (t.is("const") && !result.empty() && result.back().is("volatile"))
      result.insert(result.end() - 1, std::move(t));
    else
      result.push_back(std::move(t));
  }
  if (result.empty())
    return result;
  auto loc = result.front().loc;
  if (u)
    result.insert(result.begin(), Token{Kind::Id, "__unaligned", loc});
  if (v)
    result.insert(result.begin(), Token{Kind::Id, "volatile", loc});
  if (c)
    result.insert(result.begin(), Token{Kind::Id, "const", loc});
  return result;
}

Tokens template_id(Tokens name, const vector<Tokens> &args, const Loc &loc) {
  name.push_back({Kind::Punct, "<", loc});
  bool first = true;
  for (auto &arg : args) {
    if (!first)
      name.push_back({Kind::Punct, ",", loc});
    first = false;
    name.insert(name.end(), arg.begin(), arg.end());
  }
  name.push_back({Kind::Punct, ">", loc});
  return name;
}

const NormalizedArguments::Instance *
current_instance(const NormalizedArguments &args, const Tokens &type) {
  for (auto &instance : args.enclosing)
    if (std::ranges::equal(instance.type, type, {}, &Token::text, &Token::text))
      return &instance;
  return nullptr;
}

const Template *injected_template(const NormalizedArguments &args,
                                  const string &name) {
  auto it = args.tokens.find(name);
  if (it == args.tokens.end())
    return nullptr;
  auto current = current_instance(args, it->second);
  auto primary = current ? current->record->primary_template : nullptr;
  return primary && unqualified(primary->name) == name ? primary : nullptr;
}

// [temp.dep.type] An injected name denotes the primary with the arguments
// of its own head, or the pattern of the enclosing partial specialization.
void inject_class(const Parser &parser, const Template &def,
                  const Record &record, NormalizedArguments &args,
                  const ClassMembers *members = nullptr) {
  Tokens type;
  string name;
  if (auto primary = record.primary_template) {
    auto scope = std::ranges::find_if(def.environment, [&](const Scope &s) {
      auto head = s.parameter_head;
      if (!head)
        return false;
      if (head == primary || (head->partial && head->name == primary->name))
        return true;
      // A separately defined nested class carries the definition's
      // outer head, which may use entirely new parameter names.
      return members && head->record &&
             std::ranges::any_of(members->definitions,
                                 [&](const MemberDefinition &item) {
                                   return item.head == head;
                                 });
    });
    if (scope == def.environment.end())
      return;
    auto &head = *scope->parameter_head;
    name = unqualified(primary->name);
    vector<Tokens> actual;
    if (head.partial) {
      if (head.pattern.empty())
        return;
      NormalizedArguments slots;
      TemplateMatch::Normalizer normalize{parser, head, primary, slots};
      for (auto &pattern : head.pattern) {
        auto i = actual.size();
        auto slot = i < primary->params.size() ? &primary->params[i] : nullptr;
        normalize.append(pattern, args, slot, actual);
      }
    } else {
      for (auto &param : head.params) {
        if (param.pack)
          if (auto pack = args.packs.find(param.name);
              pack != args.packs.end()) {
            actual.insert(actual.end(), pack->second.begin(),
                          pack->second.end());
            continue;
          }
        auto pos = args.tokens.find(param.name);
        if (pos == args.tokens.end())
          return;
        if (!param.type && args.constants.contains(param.name)) {
          NormalizedArguments slots;
          TemplateMatch::Normalizer normalize{parser, head, primary, slots};
          actual.push_back(normalize.project({{Kind::Id, param.name, def.loc}},
                                             args, &param));
        } else {
          actual.push_back(pos->second);
          if (param.pack)
            actual.back().push_back({Kind::Punct, "...", def.loc});
        }
      }
    }
    type = template_id({{Kind::Id, primary->name, def.loc}}, actual, def.loc);
  } else {
    if (args.enclosing.empty() ||
        args.enclosing.back().record != record.enclosing)
      return;
    auto &parent = args.enclosing.back();
    name = unqualified(record.name);
    type = parent.type;
    type.push_back({Kind::Punct, "::", def.loc});
    type.push_back({Kind::Id, name, def.loc});
    parent.members[name] = type;
  }
  args.tokens[name] = type;
  args.enclosing.push_back({&record, std::move(type), {}});
}

bool depends_on_binding(Spelling tokens, const NormalizedArguments &args) {
  bool qualified = false;
  for (auto &token : tokens) {
    if (!qualified && args.tokens.contains(token.text) &&
        !args.constants.contains(token.text))
      return true;
    qualified = selector(token) || (qualified && token.is("template"));
  }
  return false;
}

bool match_owner_type(const Tokens &raw_obj, const Record *owner, bool &out_c,
                      bool &out_v, string &out_ref) {
  auto obj = raw_obj;
  if (obj.empty() || !obj.front().is("this"))
    return false;
  obj.erase(obj.begin());
  out_ref.clear();
  if (!obj.empty() && (obj.back().is("&") || obj.back().is("&&"))) {
    out_ref = obj.back().text;
    obj.pop_back();
  }
  out_c = out_v = false;
  Tokens base;
  int angle = 0, paren = 0;
  for (auto &t : obj) {
    if (t.is("<"))
      ++angle;
    else if (t.is(">") && angle > 0)
      --angle;
    else if (t.is(">>") && angle > 0)
      angle = std::max(0, angle - 2);
    else if (t.is("("))
      ++paren;
    else if (t.is(")") && paren > 0)
      --paren;
    if (!angle && !paren && t.is("const"))
      out_c = true;
    else if (!angle && !paren && t.is("volatile"))
      out_v = true;
    else
      base.push_back(t);
  }
  if (base.empty())
    return false;
  size_t last_sep = base.size();
  angle = 0;
  for (size_t i = 0; i < base.size(); ++i) {
    if (base[i].is("<"))
      ++angle;
    else if (base[i].is(">") && angle > 0)
      --angle;
    else if (base[i].is(">>") && angle > 0)
      angle = std::max(0, angle - 2);
    else if (!angle && base[i].is("::"))
      last_sep = i;
  }
  Tokens type_name(last_sep == base.size() ? base.begin()
                                           : base.begin() + last_sep + 1,
                   base.end());
  if (type_name.empty())
    return false;
  auto owner_name = unqualified(owner->name);
  auto lt = owner_name.find('<');
  string_view owner_base = lt == string::npos
                               ? string_view(owner_name)
                               : string_view(owner_name).substr(0, lt);
  return type_name.front().text == owner_base ||
         (owner->primary_template &&
          type_name.front().text == unqualified(owner->primary_template->name));
}
} // namespace

// [temp.dep.type] Resolve a qualified variable using its whole
// symbolic qualifier. Different written template-ids can select the same
// concrete record without designating the current instantiation.
Tokens Parser::member_variables(const Template &def, Tokens tokens,
                                const NormalizedArguments &args,
                                unsigned depth) const {
  if (depth >= 16 || args.enclosing.empty() ||
      std::ranges::find(tokens, "::", &Token::text) == tokens.end())
    return tokens;
  Parser input(ctx, std::move(tokens));
  Tokens out;
  while (!input.done()) {
    auto start = input.pos;
    if (start) {
      auto &prev = input.tokens[start - 1];
      if (selector(prev) ||
          (input.is("::") && (prev.id() || prev.is(">") || prev.is(">>")))) {
        out.push_back(input.pop());
        continue;
      }
    }
    size_t i = size_t(input.is("::"));
    while (input.peek(i).id()) {
      ++i;
      if (input.is("<", i))
        i = input.following_scope(i);
      if (!i || !input.is("::", i) || !input.peek(i + 1).id())
        break;
      auto &id = input.peek(i + 1);
      if (std::ranges::any_of(args.enclosing, [&](const auto &scope) {
            return scope.variables.contains(id.text);
          })) {
        Tokens prefix(input.tokens.begin() + start,
                      input.tokens.begin() + start + i);
        try {
          auto type =
              normalize_template_type(def, std::move(prefix), depth + 1, &args);
          if (auto instance = current_instance(args, type)) {
            auto at = instance->variables.find(id.text);
            if (at != instance->variables.end()) {
              out.push_back({Kind::Id, at->second, id.loc});
              input.pos += i + 2;
              break;
            }
          }
        } catch (const Error &) {
          // A comparison can also start with an identifier and '<'.
          break;
        }
      }
      ++i;
    }
    if (input.pos == start)
      out.push_back(input.pop());
  }
  return out;
}

// [temp.dep.constexpr] A type operand is composed at its declarator-id,
// including cv qualifiers and layers on an alias. For sizeof on a variable
// a fixed declared type suffices even when the initializer is dependent.
Tokens Parser::value_operands(const Template &def, Tokens tokens,
                              const NormalizedArguments &args, unsigned depth,
                              bool project) const {
  if (depth >= 16 || std::ranges::none_of(tokens, [](auto &t) {
        return t.is("sizeof") || t.is("alignof");
      })) {
    if (project)
      replace_tokens(tokens, args.tokens);
    return tokens;
  }
  Parser input(ctx, std::move(tokens));
  Tokens out;
  size_t begin = 0;
  auto emit = [&](size_t end) {
    Tokens part(input.tokens.begin() + begin, input.tokens.begin() + end);
    if (project)
      replace_tokens(part, args.tokens);
    out.insert(out.end(), part.begin(), part.end());
  };
  // For arithmetic on values of known type, let the ordinary expression
  // parser handle promotions in an unevaluated context. Do not install
  // the actual template arguments or invent a constant for an array bound.
  auto expression_type = [&](Spelling operand, bool grouped) -> Ty {
    if (args.object_types.empty() || operand.empty())
      return nullptr;
    Scope scope;
    for (auto &t : operand) {
      if (!t.id() || keyword(t.text))
        continue;
      auto at = args.object_types.find(t.text);
      if (at == args.object_types.end() || !at->second->scalar())
        return nullptr;
      if (!scope.vars.contains(t.text))
        scope.vars[t.text] =
            ctx.variable(t.text, at->second, t.loc, Storage::Parameter);
    }
    if (scope.vars.empty())
      return nullptr;
    Parser probe(ctx, Tokens(operand.begin(), operand.end()));
    probe.scopes.push_back(std::move(scope));
    probe.unevaluated = 1;
    probe.template_depth = template_depth + 1;
    auto expr = grouped ? probe.expression() : probe.prefix();
    if (!expr || !expr->type || expr->bit_field() || (grouped && !probe.done()))
      return nullptr;
    if (!grouped)
      input.pos += probe.pos;
    return expr->type;
  };
  while (!input.done()) {
    auto op = input.pop();
    if ((!op.is("sizeof") && !op.is("alignof")) || input.is("..."))
      continue;
    auto first = input.pos;
    Tokens type;
    try {
      if (!input.is("(")) {
        auto known =
            expression_type(Spelling(input.tokens).subspan(first), false);
        if (!known)
          continue;
        type = type_to_tokens(known, op.loc);
      } else {
        auto operand = input.group("(", ")");
        if (operand.empty())
          continue;
        // A previous default may already supply a complete bound type.
        // Its normalized spelling can contain converted argument keys that
        // are unsuitable for parsing as C++ (for instance an array bound).
        // Prefer the original operand whenever its bindings are all fixed.
        if (!project) {
          Scope bindings;
          if (fixed_scope(bindings, def, operand, args))
            continue;
        }
        auto id = Spelling(operand);
        while (id.size() >= 3 && id.front().is("(") && id.back().is(")"))
          id = id.subspan(1, id.size() - 2);
        if (id.size() == 1) {
          auto at = args.object_types.find(id.front().text);
          if (at != args.object_types.end())
            type = type_to_tokens(at->second, op.loc);
        }
        if (type.empty()) {
          Parser probe(ctx, operand);
          probe.scopes = def.environment;
          probe.owner = def.owner;
          probe.ns = def.scope;
          auto param = std::ranges::find(def.params, operand.front().text,
                                         &TemplateParam::name);
          if (op.is("sizeof") &&
              !(param != def.params.end() ? param->type : probe.type_start())) {
            auto known = expression_type(operand, true);
            if (!known)
              continue;
            type = type_to_tokens(known, op.loc);
          } else {
            type = normalize_template_type(def, std::move(operand), depth + 1,
                                           &args);
            // Preserve dependent syntax in the original scope until projection.
            if (!project &&
                std::ranges::any_of(type, &Token::template_parameter))
              continue;
          }
        }
      }
    } catch (const Error &) {
      // An operand can require bindings only available at satisfaction.
      continue;
    }
    emit(first);
    out.push_back({Kind::Punct, "(", op.loc});
    out.insert(out.end(), type.begin(), type.end());
    out.push_back({Kind::Punct, ")", op.loc});
    begin = input.pos;
  }
  emit(input.tokens.size());
  return out;
}

// [temp.constr.atomic] Use the same enclosing positions as declaration
// matching. Substituting X<int>::T as int here would order overloads
// differently for different specializations of X.
void Parser::enclosing_mappings(const Template &def, NormalizedArguments &args,
                                std::span<const Token> signature) const {
  if (!def.owner)
    return;
  bind_enclosing_parameters(def, args);
  if (args.tokens.empty())
    return;

  // Follow references in constraints and signatures back to earlier
  // declarations, then compose only the required mappings in declaration order.
  FileSet names;
  auto collect = [&](std::span<const Token> tokens) {
    for (auto &t : tokens)
      if (t.id())
        names.insert(t.text);
  };
  collect(def.constraint);
  collect(def.trailing);
  collect(signature);
  vector<const Record *> owners;
  for (auto *r = def.owner; r; r = r->enclosing) {
    owners.push_back(r);
    auto saved = ctx.declarations.member_patterns.find(r);
    if (saved == ctx.declarations.member_patterns.end())
      continue;
    auto &members = saved->second;
    for (auto i = members.size(); i > 0; --i)
      if (names.contains(members[i - 1].name)) {
        collect(members[i - 1].type);
        collect(members[i - 1].initializer);
      }
  }

  size_t count = 0;
  std::ranges::reverse(owners);
  for (auto *r : owners) {
    auto classes = ctx.class_members.find(r->primary_template);
    inject_class(*this, def, *r, args,
                 classes == ctx.class_members.end() ? nullptr
                                                    : &classes->second);
    auto saved = ctx.declarations.member_patterns.find(r);
    if (saved == ctx.declarations.member_patterns.end())
      continue;
    for (auto &member : saved->second) {
      auto &name = member.name;
      if (!names.contains(name))
        continue;
      auto current =
          !args.enclosing.empty() && args.enclosing.back().record == r
              ? &args.enclosing.back()
              : nullptr;
      bool dependent = depends_on_binding(member.type, args);
      if (auto *var = member.variable) {
        // [temp.dep.constexpr] A dependent initializer makes the name a
        // value-dependent expression. It does not make its mapping equal
        // to that of the initializer or to its concrete value.
        auto init = member_variables(def, member.initializer, args, 0);
        // [expr.prim.lambda.closure] A closure declared in the current
        // instantiation is a dependent class, even for a captureless
        // lambda whose body never names an enclosing parameter. Look for
        // its body before rewriting sizeof operands, ignoring subscripts.
        bool closure =
            std::ranges::find(init, "[", &Token::text) != init.end() &&
            std::ranges::find(init, "{", &Token::text) != init.end() &&
            LexicalUses(init).has_lambda;
        init = value_operands(def, std::move(init), args, 0, false);
        bool value_dependent = dependent || closure || init.empty() ||
                               depends_on_binding(init, args);
        if (value_dependent &&
            std::ranges::find(member.type, "auto", &Token::text) !=
                member.type.end())
          dependent = true;
        string scope = current ? key(current->type, {}) : r->name;
        auto symbol = "$member(" + scope + "::" + name + ")";
        if (current)
          current->variables[name] = symbol;
        auto bind = [&](const string &id) {
          Token token{Kind::Id, symbol, def.loc};
          token.template_parameter = value_dependent;
          args.tokens[id] = {std::move(token)};
          if (value_dependent)
            args.constants.erase(id);
          else
            args.constants[id] = var;
          if (dependent)
            args.object_types.erase(id);
          else
            args.object_types[id] = var->type;
        };
        bind(name);
        bind(symbol);
        continue;
      }
      args.constants.erase(name);
      args.object_types.erase(name);
      Tokens mapped;
      if (dependent) {
        mapped = normalize_template_type(def, member.type, 0, &args);
        args.tokens[name] = mapped;
      } else {
        args.tokens.erase(name);
        auto fixed = ctx.names.find(r->name + "::" + name);
        if (fixed == ctx.names.end())
          continue;
        mapped = type_to_tokens(fixed->second, def.loc);
      }
      count += mapped.size();
      if (count > 1000000)
        diagnostic(def.loc, "constraint alias expansion limit exceeded",
                   "E.constraint.complexity");
      if (current)
        current->members[name] = std::move(mapped);
    }
  }
}

void rename_parameters(Tokens &tokens, const Map<string> &renames) {
  bool qualified = false;
  for (auto &token : tokens) {
    if (!qualified && token.id())
      if (auto it = renames.find(token.text); it != renames.end())
        token.text = it->second;
    qualified = selector(token) || (qualified && token.is("template"));
  }
}

// [temp.over.link] Use the same positional names and declarator as
// redeclaration matching. Parameter names, defaults, definition order
// and file coordinates must not participate in external linkage.
std::optional<string> template_identity(const Template &def) {
  string out;
  auto add = [&](const string &value) {
    out += to_string(value.size()) + ":" + value;
  };
  auto head = [&](auto &&visit, const vector<TemplateParam> &params,
                  Names &names, size_t depth) -> void {
    out += '<';
    for (size_t i = 0; i < params.size(); ++i) {
      const auto &p = params[i];
      out += p.type ? 'T' : 'V';
      if (p.pack)
        out += '*';
      add(parameter_key(p, names));
      if (p.template_params) {
        out += to_string(int(p.template_kind));
        auto inner = names;
        visit(visit, *p.template_params, inner, depth + 1);
        add(key(p.template_constraint, inner));
      }
      names[p.name] = parameter_slot(depth, i);
    }
    out += '>';
  };
  auto names = enclosing_parameters(def);
  head(head, def.params, names, 0);
  if (def.kind() != TemplateKind::Function) {
    // Primary class and variable templates cannot be overloaded. A
    // partial specialization also needs its pattern and constraints.
    if (!def.partial)
      return string{};
    add(key(def.constraint, names));
    for (const auto &argument : def.pattern)
      add(key(argument, names));
    return out;
  }
  auto pattern = signature(def, std::move(names));
  if (!pattern)
    return {};
  out += pattern->value;
  if (def.friend_class && std::ranges::any_of(def.environment, [](auto &s) {
        return s.parameter_head != nullptr;
      }))
    out += "@" + def.friend_class->name;
  return out;
}

bool TemplateMatch::Normalizer::fixed_input(
    Parser &input, const NormalizedArguments &source) const {
  Scope scope;
  if (!fixed_scope(scope, head, input.tokens, source))
    return false;
  input.ns = head.scope;
  input.owner = head.owner;
  input.scopes = head.environment;
  input.template_depth = parser.template_depth + 1;
  if (!scope.vars.empty() || !scope.names.empty())
    input.scopes.push_back(std::move(scope));
  return true;
}

// Retain the actual type alongside its canonical spelling. A spelling may
// already contain converted value keys, which are not type-id syntax.
Ty TemplateMatch::Normalizer::fixed_type(const Tokens &tokens,
                                         const NormalizedArguments &source,
                                         const TemplateParam &param) const {
  if (tokens.empty())
    return nullptr;
  try {
    Parser input(parser.ctx, tokens);
    if (!fixed_input(input, source))
      return nullptr;
    auto type = input.template_argument(param);
    return input.done() ? type : nullptr;
  } catch (const Error &) {
    return nullptr;
  }
}

// [temp.type] Convert fixed arguments as for a specialization. An auto
// parameter retains the deduced type. Do not evaluate a dependent argument
// against the concrete bindings at the call site.
std::optional<Token>
TemplateMatch::Normalizer::constant(const Tokens &tokens,
                                    const NormalizedArguments &source,
                                    const TemplateParam &param) const {
  if (tokens.empty() || (!param.value_type && param.declared.empty()))
    return {};
  try {
    Parser input(parser.ctx, tokens);
    if (!fixed_input(input, source))
      return {};
    auto expr = input.expression();
    if (!input.done() || !expr->type)
      return {};
    Parser binding(parser.ctx, {});
    binding.template_depth = input.template_depth;
    // A declared type can depend on earlier arguments too. Form its
    // bindings in the target's head, separately from the argument's scope.
    auto &owner = param.value_context ? *param.value_context : *target;
    if (!fixed_scope(binding.scopes.emplace_back(), owner, param.declared,
                     mapped))
      return {};
    string key;
    TemplateMatch{binding, *target}.bind_value(param, param.name, expr,
                                               tokens.front().loc, key);
    auto value = binding.scopes.back().vars.at(param.name);
    if (param.pack)
      mapped.constant_packs[param.name].push_back(value);
    else
      mapped.constants[param.name] = value;
    return Token{Kind::Id, "$value(" + key + ")", tokens.front().loc};
  } catch (const Error &) {
    // An isolated expression may need more bindings. Satisfaction checks
    // it separately, so preserve its dependent spelling below.
    return {};
  }
}

Tokens TemplateMatch::Normalizer::project(const Tokens &tokens,
                                          const NormalizedArguments &source,
                                          const TemplateParam *param) const {
  if (param && param->type && param->template_kind == TemplateKind::Type) {
    auto type = fixed_type(tokens, source, *param);
    if (param->pack)
      mapped.type_packs[param->name].push_back(type);
    else if (type)
      mapped.types[param->name] = type;
  }
  if (!param || (param->type && !param->template_params))
    return parser.normalize_template_type(head, tokens, depth, &source);
  Tokens result;
  if (!param->type) {
    mapped.parameter_type(*param);
    auto expression = parser.member_variables(head, tokens, source, depth);
    if (!source.enclosing.empty() || !source.object_types.empty())
      expression = parser.value_operands(head, std::move(expression), source,
                                         depth, false);
    if (auto value = constant(expression, source, *param))
      return {std::move(*value)};
    if (param->pack)
      mapped.constant_packs[param->name].push_back(nullptr);
    // Composition substitutes expression trees. Keep an operand grouped
    // when it is inserted into an enclosing arithmetic expression.
    if (expression.size() > 1 && !expression.back().is("...")) {
      auto expr = DependentValue::parse(parser.ctx, head, expression);
      if (expr && expr->right &&
          (expr->op == "?:" || DependentValue::operation(expr->op, false)))
        result = expr->canonical_tokens(head);
    }
    if (result.empty())
      result = std::move(expression);
    return parser.value_operands(head, std::move(result), source, depth, true);
  } else if (param->template_kind == TemplateKind::Type && !tokens.empty()) {
    // [temp.local] As a template template argument an injected-class-name
    // denotes the template itself.
    if (tokens.size() == 1)
      if (auto primary = injected_template(source, tokens.front().text))
        return {{Kind::Id, primary->name, tokens.front().loc}};
    if (!source.tokens.contains(tokens.front().text)) {
      auto ref = TemplateMatch::template_reference(parser.ctx, head, *param,
                                                   tokens, head.params.size());
      if (ref && ref->fixed)
        return {{Kind::Id, ref->fixed->deduction->name, tokens.front().loc}};
    }
  }
  result = tokens;
  replace_tokens(result, source.tokens);
  return result;
}

void TemplateMatch::Normalizer::append(const Tokens &arg,
                                       const NormalizedArguments &source,
                                       const TemplateParam *param,
                                       vector<Tokens> &result) const {
  auto single = [&] { result.push_back(project(arg, source, param)); };
  auto &packs = source.packs;
  if (packs.empty() || arg.size() < 2 || !arg.back().is("..."))
    return single();
  Tokens pattern(arg.begin(), arg.end() - 1);
  auto indices = ConstraintForm::unexpanded_packs(head, pattern);
  if (indices.empty())
    return single();
  // Expand only if the mapped packs can be zipped without guessing the
  // length of a symbolic expansion. Inner ellipses keep the full bindings.
  const vector<Tokens> *first = nullptr;
  for (auto index : indices) {
    auto it = packs.find(head.params[index].name);
    if (it == packs.end() ||
        std::ranges::any_of(it->second,
                            [](const Tokens &item) { return item.empty(); }))
      return single();
    if (!first) {
      first = &it->second;
      continue;
    }
    if (first->size() != it->second.size())
      return single();
    for (size_t i = 0; i < first->size(); ++i)
      if ((*first)[i].back().is("...") != it->second[i].back().is("..."))
        return single();
  }
  if (first->empty())
    return;
  auto element = source;
  size_t size = 0;
  for (size_t i = 0; i < first->size(); ++i) {
    bool expansion = (*first)[i].back().is("...");
    for (auto index : indices) {
      auto &name = head.params[index].name;
      auto &value = element.tokens[name];
      value = packs.at(name)[i];
      if (expansion)
        value.pop_back();
      auto select = [&](const auto &all, auto &selected) {
        if (auto it = all.find(name); it != all.end()) {
          if (i < it->second.size() && it->second[i])
            selected[name] = it->second[i];
          else
            selected.erase(name);
        }
      };
      select(source.type_packs, element.types);
      select(source.constant_packs, element.constants);
    }
    auto item = project(pattern, element, param);
    if (expansion)
      item.push_back(arg.back());
    size += item.size();
    if (size > 1000000)
      fail(arg.back().loc, "pack expansion size limit exceeded",
           "E.template.pack");
    result.push_back(std::move(item));
  }
}

Tokens
Parser::normalize_template_type(const Template &def, Tokens tokens,
                                unsigned depth,
                                const NormalizedArguments *mapped) const {
  auto *bindings = mapped ? &mapped->tokens : nullptr;
  if (depth >= 16 || tokens.empty()) {
    if (bindings)
      replace_tokens(tokens, *bindings);
    return tokens;
  }
  Parser lexical(ctx, std::move(tokens));
  lexical.scopes = def.environment;
  lexical.ns = def.scope;
  lexical.owner = def.friend_class ? def.friend_class : def.owner;
  Tokens out;
  auto spell_id = [&](const string &id, const Loc &loc) {
    Tokens result;
    size_t p = 0;
    if (bindings) {
      auto head = id.substr(0, id.find("::"));
      if (auto it = bindings->find(head); it != bindings->end()) {
        result.insert(result.end(), it->second.begin(), it->second.end());
        p = head.size();
      }
    }
    while (p < id.size()) {
      if (id.substr(p, 2) == "::") {
        result.push_back({Kind::Punct, "::", loc});
        p += 2;
      } else {
        size_t s = p;
        while (p < id.size() && id.substr(p, 2) != "::")
          ++p;
        result.push_back({Kind::Id, id.substr(s, p - s), loc});
      }
    }
    return result;
  };
  while (!lexical.done()) {
    bool pending_c = false, pending_v = false, pending_u = false;
    auto read_qualifiers = [&] {
      while (!lexical.done() && lexical.peek().object_qualifier()) {
        auto &q = lexical.peek();
        pending_c |= q.is("const");
        pending_v |= q.is("volatile");
        pending_u |= q.is("__unaligned");
        ++lexical.pos;
      }
    };
    read_qualifiers();
    auto emit_pending = [&](const Loc &loc) {
      if (pending_c)
        out.push_back({Kind::Id, "const", loc});
      if (pending_v)
        out.push_back({Kind::Id, "volatile", loc});
      if (pending_u)
        out.push_back({Kind::Id, "__unaligned", loc});
      pending_c = pending_v = pending_u = false;
    };
    if (lexical.done()) {
      emit_pending(lexical.tokens.back().loc);
      break;
    }
    // [dcl.type.elab] A class-key changes lookup, not the resulting
    // type. Keep lookup type-only, then compare the resolved declarations.
    bool elaborated = lexical.is("class") || lexical.is("struct") ||
                      lexical.is("union") || lexical.is("enum");
    if (lexical.is("typename") || elaborated) {
      lexical.pop();
      if (lexical.done())
        break;
    }
    if (!lexical.is("::") && !lexical.peek().id()) {
      emit_pending(lexical.peek().loc);
      out.push_back(lexical.pop());
      continue;
    }
    if (lexical.is("unsigned") || lexical.is("signed") || lexical.is("short") ||
        lexical.is("long") || lexical.is("int") || lexical.is("char") ||
        lexical.is("double")) {
      // Normalize built-in specifier sequences with the target type table,
      // including cv-qualifiers interleaved with the integer specifiers.
      auto loc = lexical.peek().loc;
      Spec spec;
      auto type = lexical.specifiers(spec, SpecifierUse::Type, true);
      auto canonical = apply_cv(type_to_tokens(type, loc), pending_c, pending_v,
                                pending_u, loc);
      out.insert(out.end(), canonical.begin(), canonical.end());
      continue;
    }
    if (keyword(lexical.peek().text)) {
      emit_pending(lexical.peek().loc);
      out.push_back(lexical.pop());
      continue;
    }
    auto first = lexical.pos;
    auto start_loc = lexical.peek().loc;
    auto emit_type = [&](Tokens type) {
      // [temp.dep.type] Resolve a member only when its qualifier is
      // the current instantiation. Substituted types can coincide for
      // distinct template-ids such as X<T, U> and X<U, T>.
      while (mapped && lexical.is("::") && lexical.peek(1).id() &&
             !lexical.is("<", 2)) {
        auto current = current_instance(*mapped, type);
        if (!current)
          break;
        auto member = current->members.find(lexical.peek(1).text);
        if (member == current->members.end())
          break;
        type = member->second;
        lexical.pos += 2;
      }
      read_qualifiers();
      type =
          apply_cv(std::move(type), pending_c, pending_v, pending_u, start_loc);
      // Compose before flattening. The rest of this parameter stops at
      // its own boundary, even inside a larger function declarator.
      if (!lexical.done() && type.size() > 1) {
        auto site = declarator_site(type);
        auto tail = std::span(lexical.tokens).subspan(lexical.pos);
        if (site.position < type.size() &&
            (lexical.is("[") || lexical.is("(") || indirect_declarator(tail))) {
          TemplateNesting nesting;
          size_t n = 0;
          for (; n < tail.size(); ++n) {
            auto &t = tail[n];
            if (nesting.top_level() && (t.is(",") || t.is(")") || t.is("]") ||
                                        t.is("...") || t.is("=")))
              break;
            nesting.advance(t, tail.first(n));
          }
          Tokens rest(tail.begin(), tail.begin() + n);
          lexical.pos += n;
          rest =
              normalize_template_type(def, std::move(rest), depth + 1, mapped);
          compose_declarator(type, std::move(rest), site, start_loc);
        }
      }
      out.insert(out.end(), type.begin(), type.end());
    };
    string id = lexical.take("::") ? "::" : "";
    while (lexical.peek().id()) {
      id += lexical.pop().text;
      if (lexical.is("::") && bindings && bindings->contains(id) &&
          current_instance(*mapped, bindings->at(id)))
        break;
      if (!lexical.take("::"))
        break;
      id += "::";
      lexical.take("template");
    }
    auto root = id.substr(0, id.find("::"));
    auto parameter = std::ranges::find(def.params, root, &TemplateParam::name);
    bool dependent =
        parameter != def.params.end() || (bindings && bindings->contains(root));
    bool is_param = parameter != def.params.end() && root == id;
    // Qualify the mapped type as a whole. For example, if P denotes T*,
    // const P is T* const. Plain token replacement would give const T*.
    if (bindings && bindings->contains(id) &&
        (!lexical.is("<") || (is_param && !parameter->template_params))) {
      emit_type(bindings->at(id));
      continue;
    }
    if (lexical.is("<")) {
      auto written =
          std::span(lexical.tokens).subspan(first, lexical.pos - first);
      auto actual = lexical.template_args();
      // Keep the template's declaration identity, including through a
      // template template argument, instead of comparing local spellings.
      const Template *primary = nullptr;
      auto find_primary = [&](const string &path) {
        auto found = ctx.generic.find(path);
        if (found == ctx.generic.end())
          return false;
        for (auto *candidate : found->second)
          if (!candidate->partial && (candidate->alias || candidate->record)) {
            primary = candidate;
            break;
          }
        return true;
      };
      if (is_param && bindings && bindings->contains(id)) {
        auto &mapped = bindings->at(id);
        if (mapped.size() == 1)
          find_primary(mapped.front().text);
      } else if (dependent && root == id && mapped) {
        primary = injected_template(*mapped, id);
      } else if (!dependent) {
        if (!ctx.namespace_alias.empty() && id.contains("::")) {
          TemplateParam expected;
          expected.template_params.emplace();
          auto ref = TemplateMatch::template_reference(
              ctx, def, expected, written, def.params.size());
          if (ref && ref->fixed)
            primary = ref->fixed->deduction;
        }
        if (!primary)
          for (auto &path : lexical.paths(id, true,
                                          elaborated ? LookupKind::TypeOnly
                                                     : LookupKind::Ordinary))
            if (find_primary(path))
              break;
      }
      // Explicit arguments belong to the using scope. Bind defaults
      // successively in the declaring scope, before expanding an alias.
      NormalizedArguments replacements;
      vector<Tokens> projected;
      TemplateMatch::Normalizer normalize{*this, def, primary, replacements,
                                          depth + 1};
      NormalizedArguments empty;
      for (auto &arg : actual) {
        const TemplateParam *slot = nullptr;
        if (primary && !primary->params.empty()) {
          auto &params = primary->params;
          if (projected.size() < params.size())
            slot = &params[projected.size()];
          else if (params.back().pack)
            slot = &params.back();
        }
        normalize.append(arg, mapped ? *mapped : empty, slot, projected);
        if (slot && !slot->pack && !projected.empty())
          replacements.tokens[slot->name] = projected.back();
      }
      actual = std::move(projected);
      auto complete = [&](const Template &head, NormalizedArguments &values) {
        size_t i = 0;
        for (auto &param : head.params) {
          if (param.pack) {
            if (&param != &head.params.back())
              return false;
            auto &items = values.packs[param.name];
            items.assign(actual.begin() + i, actual.end());
            auto &joined = values.tokens[param.name];
            joined.clear();
            for (auto &item : items) {
              if (!joined.empty())
                joined.push_back({Kind::Punct, ",", start_loc});
              joined.insert(joined.end(), item.begin(), item.end());
            }
            return true;
          }
          // A symbolic expansion cannot fill a fixed slot by itself.
          if (i == actual.size()) {
            if (!param.has_default())
              return false;
            TemplateMatch::Normalizer defaults{*this, head, &head, values,
                                               depth + 1};
            actual.push_back(
                defaults.project(param.default_tokens(head), values, &param));
          }
          if (actual[i].empty() || actual[i].back().is("..."))
            return false;
          values.tokens[param.name] = actual[i++];
        }
        return i == actual.size();
      };
      // The parameter's head may supply a different default from the
      // argument template. Apply it first, with the outer bindings.
      if (is_param && parameter->template_params &&
          actual.size() < parameter->template_params->size()) {
        auto inner = parameter->parameter_head(start_loc);
        inner.environment = def.environment;
        NormalizedArguments values;
        if (mapped)
          values = *mapped;
        complete(inner, values);
      }
      bool complete_args = false;
      if (primary && (primary->alias || actual.size() < primary->params.size()))
        complete_args = complete(*primary, replacements);
      if (complete_args && primary->alias) {
        Tokens rhs;
        auto eq = std::ranges::find(primary->body, "=", &Token::text);
        if (eq != primary->body.end() && primary->body.back().is(";"))
          rhs.assign(eq + 1, primary->body.end() - 1);
        else if (primary->alias_type)
          // Ordering needs the full value operands, including type queries
          // and pack expansions, from a declaration-only alias.
          rhs = primary->alias_type->canonical_tokens(*primary);
        if (!rhs.empty()) {
          rhs = normalize_template_type(*primary, std::move(rhs), depth + 1,
                                        &replacements);
          emit_type(std::move(rhs));
          continue;
        }
      }
      auto name = primary ? Tokens{{Kind::Id, primary->name, start_loc}}
                          : spell_id(id, start_loc);
      emit_type(template_id(std::move(name), actual, start_loc));
      continue;
    }
    if (!dependent) {
      if (auto resolved = lexical.lookup_type(
              id, false, nullptr,
              elaborated ? LookupKind::TypeOnly : LookupKind::Ordinary)) {
        emit_type(type_to_tokens(resolved, start_loc));
        continue;
      }
    }
    emit_pending(start_loc);
    auto name = spell_id(id, start_loc);
    out.insert(out.end(), name.begin(), name.end());
  }
  return collapse_refs_and_cv(std::move(out));
}

// [basic.scope.scope] Compare the declarations as if they shared a name.
// The exception specification does not participate in correspondence.
bool corresponding_templates(Context &ctx, const Template &a,
                             const Template &b) {
  auto left = enclosing_parameters(a), right = enclosing_parameters(b);
  if (!equivalent(a.params, b.params, left, right))
    return false;
  auto compare_raw = [&](const Signature &x, const Signature &y) {
    if (a.explicit_object == b.explicit_object)
      return x.value == y.value && x.ends.size() == y.ends.size();
    if (!a.owner || !b.owner || a.owner != b.owner)
      return false;
    if (x.constraint_key != y.constraint_key ||
        x.conversion_key != y.conversion_key || x.tail_key != y.tail_key ||
        x.param_keys != y.param_keys)
      return false;
    bool exp_c = false, exp_v = false;
    string exp_ref;
    if (!match_owner_type(y.object_param, a.owner, exp_c, exp_v, exp_ref))
      return false;
    return x.is_const == exp_c && x.is_volatile == exp_v &&
           (x.ref_qual.empty() || x.ref_qual == exp_ref);
  };
  bool mixed = a.explicit_object != b.explicit_object;
  const Template &first = a.explicit_object && !b.explicit_object ? b : a;
  const Template &second = a.explicit_object && !b.explicit_object ? a : b;
  auto first_names = a.explicit_object && !b.explicit_object ? right : left;
  auto second_names = a.explicit_object && !b.explicit_object ? left : right;
  auto semantic =
      a.semantic_constraint || b.semantic_constraint ? &ctx : nullptr;
  auto x = signature(first, std::move(first_names), false, semantic);
  auto y = signature(second, std::move(second_names), mixed, semantic);
  if (!x || !y)
    return false;
  if (compare_raw(*x, *y))
    return true;
  if (x->param_tokens.size() != y->param_tokens.size() ||
      x->constraint_key != y->constraint_key ||
      x->conversion_key != y->conversion_key ||
      x->trailing_requires_key != y->trailing_requires_key)
    return false;
  if (mixed && (!a.owner || !b.owner || a.owner != b.owner))
    return false;
  Parser normalizer(ctx, {});
  auto norm_key = [&](const Template &def, const Tokens &toks,
                      const Names &names) {
    return key(normalizer.normalize_template_type(def, toks), names);
  };
  if (norm_key(first, x->result_tokens, x->names) !=
      norm_key(second, y->result_tokens, y->names))
    return false;
  for (size_t i = 0; i < x->param_tokens.size(); ++i)
    if (norm_key(first, x->param_tokens[i], x->names) !=
        norm_key(second, y->param_tokens[i], y->names))
      return false;
  if (!mixed)
    return x->is_const == y->is_const && x->is_volatile == y->is_volatile &&
           x->ref_qual == y->ref_qual;
  if (y->object_param.empty() || !y->object_param.front().is("this"))
    return false;
  Tokens obj_tail(y->object_param.begin() + 1, y->object_param.end());
  obj_tail = normalizer.normalize_template_type(second, std::move(obj_tail));
  obj_tail.insert(obj_tail.begin(), y->object_param.front());
  bool exp_c = false, exp_v = false;
  string exp_ref;
  if (!match_owner_type(obj_tail, a.owner, exp_c, exp_v, exp_ref))
    return false;
  return x->is_const == exp_c && x->is_volatile == exp_v &&
         (x->ref_qual.empty() || x->ref_qual == exp_ref);
}

bool equivalent_parameters(const vector<TemplateParam> &a,
                           const vector<TemplateParam> &b) {
  Names left, right;
  return equivalent(a, b, left, right);
}

bool equivalent_heads(const Template &a, const Template &b,
                      const Parser *parser) {
  auto left = enclosing_parameters(a), right = enclosing_parameters(b);
  return matching_heads(a, b, left, right, parser);
}

// [temp.param] A default can come from a previous declaration. Check
// the trailing parameters after merging the entire visible set.
void check_defaults(const Template &def, const Loc &loc) {
  bool seen = false;
  for (const auto &param : def.params) {
    if (param.has_default()) {
      if (def.partial)
        fail(param.default_site(),
             "a partial specialization cannot introduce a default template "
             "argument",
             "E.template.parameter");
      seen = true;
    } else if (seen && !param.pack)
      fail(loc, "missing default template argument for '" + param.name + "'",
           "E.template.parameter");
  }
}

void merge_template_defaults(Template &target, const Template &source,
                             Loc loc) {
  Names renames;
  if (source.owner)
    renames =
        renamed(enclosing_parameters(source), enclosing_parameters(target));
  for (size_t i = 0; i < target.params.size(); ++i) {
    if (i)
      renames[source.params[i - 1].name] = target.params[i - 1].name;
    auto &to = target.params[i];
    auto &from = source.params[i];
    if (to.type != from.type || to.pack != from.pack)
      fail(loc, "inconsistent template parameter kind", "E.template.redecl");
    if (!from.has_default())
      continue;
    if (to.has_default())
      fail(loc, "redefinition of default template argument",
           "E.template.redecl");
    to.fallback = from.fallback;
    to.default_type = from.default_type;
    to.default_value = from.default_value;
    to.written_fallback = from.written_fallback;
    if (!to.written_fallback && !renames.empty() && !from.fallback.empty())
      to.written_fallback = std::make_shared<Tokens>(from.fallback);
    rename_parameters(to.fallback, renames);
  }
}

// Parameter names can be permuted or supplied only on the definition.
// Rename all maps from the original binding, including template-template
// parameters. The generated names of individual pack elements stay valid.
void rebind_parameters(Scope &scope, const vector<TemplateParam> &from,
                       const vector<TemplateParam> &to) {
  auto rename = [&](auto &map) {
    if (map.empty())
      return;
    auto original = map;
    for (auto &param : from)
      map.write().erase(param.name);
    for (size_t i = 0; i < from.size(); ++i)
      if (auto it = original.find(from[i].name); it != original.end())
        map.write().emplace(to[i].name, it->second);
  };
  rename(scope.names);
  rename(scope.vars);
  rename(scope.packs);
  rename(scope.template_heads);
}

namespace {
// [temp.param, dcl.fct.default] Defaults written on a friend
// declaration are permitted only on a definition with no other
// reachable declaration. A default inherited from an earlier namespace
// declaration is not a default specified by the friend.
bool friend_defaults(const Template &def, const Signature &sig) {
  return def.hidden_friend() &&
         (std::ranges::any_of(def.params, &TemplateParam::has_default) ||
          std::ranges::any_of(sig.defaults,
                              [](auto &d) { return !d.empty(); }));
}

// [temp.friend] A friend is a namespace function template. Once the
// enclosing class is instantiated its arguments are fixed in the
// friend's types. Only the function's own head remains positional.
NormalizedArguments friend_bindings(Context &ctx, const Template &def) {
  Parser parser(ctx, {});
  NormalizedArguments args;
  if (!def.friend_class)
    return args;
  for (auto &scope : def.environment) {
    if (auto head = scope.parameter_head)
      for (auto &param : head->params) {
        auto &name = param.name;
        if (param.pack) {
          auto it = scope.packs.find(name);
          if (it == scope.packs.end())
            continue;
          auto &items = args.packs[name];
          for (auto &id : it->second.names)
            if (auto i = scope.names.find(id); i != scope.names.end()) {
              items.push_back(type_to_tokens(i->second, def.loc));
              args.type_packs[name].push_back(i->second);
            } else if (auto v = scope.vars.find(id); v != scope.vars.end()) {
              args.constant_packs[name].push_back(v->second);
              NormalizedArguments slots;
              TemplateMatch::Normalizer normalize{parser, def, head, slots};
              items.push_back(
                  normalize.project({{Kind::Id, id, def.loc}}, args, &param));
            }
          continue;
        }
        if (auto i = scope.names.find(name); i != scope.names.end()) {
          args.tokens[name] = type_to_tokens(i->second, def.loc);
          args.types[name] = i->second;
        } else if (auto i = scope.vars.find(name); i != scope.vars.end()) {
          auto v = i->second;
          args.constants[name] = v;
          if (v->folded && v->type->integral())
            args.tokens[name] = {
                {Kind::Number, to_string(constant(ctx, v->folded)), def.loc}};
          else
            args.tokens[name] = {{Kind::Id, name, def.loc}};
        }
      }
    if (scope.class_scope)
      inject_class(parser, def, *scope.class_scope, args);
  }
  return args;
}

bool separate_friend(const Template &def) {
  if (!def.friend_class || (def.constraint.empty() && def.trailing.empty()))
    return false;
  auto names = enclosing_parameters(def);
  if (names.empty())
    return false;
  auto depends = [&](const Tokens &tokens) {
    bool qualified = false;
    for (size_t i = 0; i < tokens.size(); ++i) {
      auto &t = tokens[i];
      if (!qualified && names.contains(t.text))
        return true;
      // X in X<T> names a template. Used as a type without an
      // argument list, it stands for the enclosing specialization.
      if (!qualified && t.id() &&
          (i + 1 == tokens.size() || !tokens[i + 1].is("<")))
        for (auto r = def.friend_class; r; r = r->enclosing)
          if (r->primary_template &&
              t.is(unqualified(r->primary_template->name)))
            return true;
      qualified = selector(t) || (qualified && t.is("template"));
    }
    return false;
  };
  return depends(def.constraint) || depends(def.trailing);
}

// [basic.scope.scope, temp.over.link] Compare fixed types in their own
// lexical contexts. For friends, bind the actual enclosing specialization
// even when both declarations spell its injected name identically.
bool matching_declaration_types(Context &ctx, const Template &a,
                                const Signature &x, const Template &b,
                                const Signature &y) {
  if (x.constraint_key != y.constraint_key ||
      x.conversion_key != y.conversion_key ||
      x.trailing_requires_key != y.trailing_requires_key ||
      x.is_const != y.is_const || x.is_volatile != y.is_volatile ||
      x.ref_qual != y.ref_qual ||
      x.param_tokens.size() != y.param_tokens.size())
    return false;
  if (a.friend_class != b.friend_class &&
      (separate_friend(a) || separate_friend(b)))
    return false;
  Parser normalizer(ctx, {});
  auto left = friend_bindings(ctx, a);
  auto right = friend_bindings(ctx, b);
  if (a.owner && a.owner == b.owner && !a.friend_class && !b.friend_class) {
    // A member alias was declared in the class body's vocabulary. Compose
    // it once there, then give each signature its own outer parameter names.
    // X<T,U> and X<U,T> remain distinct even for X<int,int>.
    Tokens types;
    auto collect = [&](const Signature &sig) {
      types.insert(types.end(), sig.result_tokens.begin(),
                   sig.result_tokens.end());
      for (auto &param : sig.param_tokens)
        types.insert(types.end(), param.begin(), param.end());
    };
    collect(x);
    collect(y);
    auto &declaration = a.forward ? a : b;
    auto &definition = a.forward ? b : a;
    auto &original = a.forward ? left : right;
    auto &rebound = a.forward ? right : left;
    normalizer.enclosing_mappings(declaration, original, types);
    rebound = original;
    for (auto &scope : declaration.environment)
      if (auto head = scope.parameter_head)
        for (auto &param : head->params) {
          rebound.tokens.erase(param.name);
          rebound.object_types.erase(param.name);
        }
    bind_enclosing_parameters(definition, rebound);
  }
  auto same_type = [&](const Tokens &lhs, const Tokens &rhs) {
    return key(normalizer.normalize_template_type(a, lhs, 0, &left), x.names) ==
           key(normalizer.normalize_template_type(b, rhs, 0, &right), y.names);
  };
  for (size_t i = 0; i < x.param_tokens.size(); ++i)
    if (!same_type(x.param_tokens[i], y.param_tokens[i]))
      return false;
  return same_type(x.result_tokens, y.result_tokens);
}

template <class FixedSpec>
bool merge_function_template(Context &ctx, Template &previous, Template &def,
                             bool in_class,
                             const FixedSpec &fixed_specification) {
  auto &kept = def.forward ? previous : def;
  auto &other = def.forward ? def : previous;
  const auto &loc = def.loc;
  auto a = enclosing_parameters(kept), b = enclosing_parameters(other);
  if (!equivalent(kept.params, other.params, a, b))
    return false;
  auto semantic =
      kept.semantic_constraint || other.semantic_constraint ? &ctx : nullptr;
  auto left = signature(kept, std::move(a), false, semantic);
  auto right = signature(other, std::move(b), false, semantic);
  if (!left || !right || left->ends.size() != right->ends.size())
    return false;
  if ((kept.friend_class || other.friend_class ||
       left->value != right->value) &&
      !matching_declaration_types(ctx, kept, *left, other, *right))
    return false;
  if (left->vector_call != right->vector_call &&
      !(def.owner && !def.forward && right->vector_call))
    fail(loc, "conflicting calling convention for '" + def.name + "'",
         "E.windows.vectorcall");
  if (friend_defaults(kept, *left) || friend_defaults(other, *right))
    fail(loc, "a friend template with defaults cannot be redeclared",
         "E.template.redecl");
  if (in_class)
    fail(loc, "duplicate declaration of member template '" + def.name + "'",
         "E.template.redecl");
  if (def.no_return && !previous.no_return)
    fail(def.no_return,
         "noreturn must appear on the first declaration of '" + def.name + "'",
         "E.attribute.noreturn");
  def.no_return = previous.no_return;
  if (left->constant != right->constant)
    fail(loc, "inconsistent constexpr or consteval declaration",
         "E.template.redecl");
  if (left->exception != right->exception) {
    std::optional<bool> a, b;
    if (kept.friend_class || other.friend_class) {
      a = fixed_specification(kept, *left);
      b = fixed_specification(other, *right);
    }
    if (!a || a != b)
      fail(loc, "incompatible exception specification for '" + def.name + "'",
           "E.except.spec");
  }
  if (def.body.size() >= 3 && def.body[def.body.size() - 2].is("delete"))
    fail(loc, "deleted definition must be the first declaration",
         "E.delete.redeclaration");
  if (!kept.forward && !other.forward)
    fail(loc, "redefinition of function template '" + kept.name + "'",
         "E.template.redecl");
  auto &first = def.forward ? *left : *right;
  auto &next = def.forward ? *right : *left;
  if (!next.contracts.empty() &&
      !std::ranges::equal(first.contracts, next.contracts, {}, &Token::text,
                          &Token::text))
    fail(loc,
         "contract specifiers differ from the first declaration of '" +
             def.name + "'",
         "E.contract.redeclaration");
  Map<Token> unnamed;
  if (left->contracts.empty() && !right->contracts.empty()) {
    Names inverse{{"$R", "__cf_contract_result"}};
    for (auto &[name, index] : left->names)
      inverse.emplace(index, name);
    for (auto &token : right->contracts) {
      if (auto it = inverse.find(token.text); it != inverse.end())
        token.text = it->second;
      else if (token.text.starts_with("$A"))
        token.text = "__cf_contract_parameter" + token.text.substr(2);
    }
    kept.body.insert(kept.body.begin() + left->contract_at,
                     right->contracts.begin(), right->contracts.end());
    for (size_t i = left->ends.size(); i--;) {
      auto key = "$A" + to_string(i + 1);
      if (!inverse.contains(key)) {
        auto name = "__cf_contract_parameter" + to_string(i + 1);
        if (std::ranges::find(right->contracts, name, &Token::text) !=
            right->contracts.end())
          unnamed.emplace(key, Token{Kind::Id, name, loc});
      }
    }
  }
  merge_template_defaults(kept, other, loc);
  auto names = renamed(right->names, left->names);
  // Insert from right to left so saved indices remain valid.
  for (size_t i = left->ends.size(); i--;) {
    const auto &later = def.forward ? right : left;
    if (!later->defaults[i].empty())
      fail(loc,
           "a later declaration of a function template cannot add a default "
           "argument",
           "E.template.redecl");
    auto &args = right->defaults[i];
    if (auto it = unnamed.find("$A" + to_string(i + 1)); it != unnamed.end())
      args.insert(args.begin(), it->second);
    if (!args.empty()) {
      rename_parameters(args, names);
      kept.body.insert(kept.body.begin() + left->ends[i], args.begin(),
                       args.end());
    }
    if (next.indeterminate[i] && !first.indeterminate[i])
      fail(next.indeterminate[i],
           "indeterminate must appear on the first declaration of a parameter",
           "E.attribute.indeterminate");
    if (auto &at = right->indeterminate[i]; at && !left->indeterminate[i]) {
      Token open{Kind::Punct, "[", at}, close{Kind::Punct, "]", at};
      kept.body.insert(
          kept.body.begin() + left->starts[i],
          {open, open, Token{Kind::Id, "indeterminate", at}, close, close});
    }
  }
  if (def.owner && !def.forward) {
    if (right->vector_call && !left->vector_call)
      kept.body.insert(kept.body.begin() + left->name_at,
                       Token{Kind::Id, "__vectorcall", loc});
    // An out-of-class definition omits static and explicit. Restore
    // the original condition using the definition's template names.
    auto &specs = right->member_specifiers;
    rename_parameters(specs, names);
    size_t first = 0;
    while (first + 1 < kept.body.size() && kept.body[first].is("[") &&
           kept.body[first + 1].is("["))
      first = specifier_end(kept.body, first);
    kept.body.insert(kept.body.begin() + first, specs.begin(), specs.end());
  }
  return true;
}

// The variable name was identified by the declarator parser. Keep the
// declared type, including array bounds and pointer layers, independent
// of storage specifiers and the initializer.
struct VariableForm {
  Tokens type;
  bool external = false, is_static = false, thread_storage = false;
  bool constant = false, is_inline = false, initialized = false;
  bool placeholder = false;

  explicit VariableForm(const Template &def) {
    auto id = def.variable_id;
    auto body = std::span(def.body);
    if (!id || id >= body.size())
      return;
    TemplateNesting nesting;
    for (size_t i = 0; i < body.size();) {
      auto &t = body[i];
      if (i == id) {
        ++i;
        continue;
      }
      if (nesting.top_level()) {
        if (t.is(";"))
          break;
        if (t.is("[") && i + 1 < body.size() && body[i + 1].is("[")) {
          i = specifier_end(body, i);
          continue;
        }
        if (i < id) {
          if (t.is("auto") ||
              (t.is("decltype") && i + 3 < id && body[i + 1].is("(") &&
               body[i + 2].is("auto") && body[i + 3].is(")")))
            placeholder = true;
          if ((t.is("alignas") || t.is("__declspec") || t.is("__attribute__") ||
               t.is("__attribute")) &&
              i + 1 < id && body[i + 1].is("(")) {
            ++i;
            do {
              nesting.advance(body[i], body.first(i));
              ++i;
            } while (i < id && !nesting.top_level());
            continue;
          }
          if (t.is("extern") || t.is("static") || t.is("thread_local") ||
              t.is("constexpr") || t.is("inline") || t.is("constinit")) {
            external |= t.is("extern");
            is_static |= t.is("static");
            is_inline |= t.is("inline");
            thread_storage |= t.is("thread_local");
            constant |= t.is("constexpr");
            ++i;
            continue;
          }
        } else if (t.is("=") || t.is("{") ||
                   (t.is("(") && (type.empty() || !type.back().is(")")))) {
          initialized = true;
          break;
        }
      }
      nesting.advance(t, body.first(i));
      type.push_back(t);
      ++i;
    }
  }

  Tokens canonical_type(const Parser &parser, const Template &def) const {
    auto normalized = parser.normalize_template_type(def, type);
    return apply_cv(std::move(normalized), constant, false, false, def.loc);
  }
};

bool matching_variable_types(const Parser &parser, const Template &a,
                             const VariableForm &first, const Names &left,
                             const Template &b, const VariableForm &second,
                             const Names &right) {
  if (first.type.empty() || second.type.empty())
    return true;
  auto x = first.canonical_type(parser, a);
  auto y = second.canonical_type(parser, b);
  if (key(x, left) == key(y, right))
    return true;
  // [dcl.array] An unknown outer bound can be completed by a later
  // declaration. Inner extents and the element type must still agree.
  auto outer = [](Tokens &type) {
    auto pos = declarator_site(type).position;
    if (pos == type.size() || !type[pos].is("["))
      return false;
    auto end = pos;
    int depth = 0;
    do {
      depth += int(type[end].is("[")) - int(type[end].is("]"));
      ++end;
    } while (end < type.size() && depth);
    if (depth)
      return false;
    type.erase(type.begin() + pos + 1, type.begin() + end - 1);
    return end == pos + 2;
  };
  bool incomplete_x = outer(x), incomplete_y = outer(y);
  return (incomplete_x || incomplete_y) && key(x, left) == key(y, right);
}

} // namespace

bool Parser::merge_redeclaration(Template &def,
                                 const vector<Template *> &declarations) {
  auto loc = def.loc;
  if (ctx.modules && !def.owner && !def.friend_class && !def.partial &&
      !def.guide && !def.is_concept) {
    auto current_module = ctx.modules->module_for(def.name, linkage_spec);
    auto check_attachment = [&](const Template *previous) {
      if (previous->owner || previous->friend_class || previous->partial ||
          previous->guide || previous->is_concept ||
          previous->kind() != def.kind())
        return;
      bool global = ctx.global_attachment(*previous);
      if (ctx.modules->module_for(previous->name, global) == current_module)
        return;
      if (!def.record && !def.alias && !def.variable &&
          !corresponding_templates(ctx, *previous, def))
        return;
      same_module_entity(def.name, previous->name, global, loc);
    };
    for (auto previous : declarations)
      check_attachment(previous);
    auto path = prior_header_name(def.name);
    if (!path.empty()) {
      auto it = ctx.generic.find(path);
      if (it != ctx.generic.end())
        for (auto previous : it->second)
          if (!semantic_context().hidden_header_name(
                  path, previous->first_declaration))
            check_attachment(previous);
    }
  }
  // An import can bind a global template under the provider's lookup
  // prefix. Its redeclaration still completes the original entity.
  auto same_global_template = [&](const Template &previous) {
    return ctx.modules && !def.owner && !previous.owner && !fn &&
           !ctx.modules->module_for(def.name, linkage_spec) &&
           !ctx.modules->module_for(previous.name,
                                    ctx.global_attachment(previous)) &&
           ModuleVisibility::relative(def.name) ==
               ModuleVisibility::relative(previous.name);
  };
  bool variable = def.kind() == TemplateKind::Variable;
  if (!def.partial && !def.guide) {
    for (auto previous : declarations)
      if (!previous->partial && !previous->guide &&
          previous->owner == def.owner &&
          variable != (previous->kind() == TemplateKind::Variable))
        diagnostic(loc,
                   "variable template conflicts with another template '" +
                       def.name + "'",
                   "E.template.redecl");
    if (variable && ctx.globals.contains(def.name))
      diagnostic(loc,
                 "variable template conflicts with object '" + def.name + "'",
                 "E.template.redecl");
  }
  std::optional<VariableForm> current;
  if (variable) {
    current.emplace(def);
    if (def.owner && !def.partial && !def.body.empty() &&
        current->is_static == external_member)
      diagnostic(loc,
                 external_member
                     ? "static cannot be repeated on a member definition"
                     : "a member variable template must be static",
                 "E.member.definition");
    // [basic.def] A non-inline static data member declaration does
    // not define the variable. A constexpr member is implicitly inline.
    def.forward =
        !current->initialized &&
        (current->external || (def.owner && !external_member &&
                               !current->is_inline && !current->constant));
    // [dcl.constexpr] A definition can default-initialize a class or
    // an array of classes. Whether that works for a dependent type is
    // checked by the ordinary declaration after substitution, including
    // const-default-constructibility and constant evaluation.
    if (current->constant && !current->initialized &&
        !(def.owner && external_member) &&
        (current->external || current->placeholder))
      diagnostic(loc,
                 "constexpr variable template requires a definition "
                 "with a deducible type",
                 "E.template.redecl");
  }
  auto check_variable = [&](const Template &previous, const Names &left,
                            const Names &right) {
    VariableForm first(previous);
    if (first.thread_storage != current->thread_storage)
      diagnostic(loc,
                 "inconsistent thread_local declaration of '" + def.name + "'",
                 "E.decl.thread");
    if ((!def.owner && !first.is_static && current->is_static) ||
        !matching_variable_types(*this, previous, first, left, def, *current,
                                 right))
      diagnostic(loc,
                 "conflicting declaration of variable template '" + def.name +
                     "'",
                 "E.template.redecl");
    if (def.owner && !external_member && !def.partial)
      diagnostic(loc, "duplicate member variable template '" + def.name + "'",
                 "E.template.redecl");
    // A redundant constexpr declaration retains the in-class definition,
    // including a definition that default-initialized the member.
    if (def.owner && external_member && !current->initialized &&
        ((first.constant && current->constant) ||
         (first.initialized && !first.is_inline && !first.constant &&
          first.is_static)))
      def.forward = true;
    if (!previous.forward && !def.forward)
      diagnostic(loc, "redefinition of variable template '" + def.name + "'",
                 "E.template.redecl");
  };
  // A use of an extern variable template can precede its definition.
  // Rebind the actual arguments, not the spelling of the old parameter
  // names. A partial specialization waits on its own definition.
  auto complete_variables = [&](Template *previous) {
    if (auto pending = ctx.waiting.variables.extract(previous))
      for (auto &use : pending.mapped())
        apply_variable(*use.primary, use.loc,
                       TemplateArguments(use.instance.args), *this, 0, nullptr,
                       true);
  };
  if ((def.record || def.alias || variable) && !def.partial) {
    for (auto previous : declarations) {
      if (previous->partial || (!previous->record && !previous->alias &&
                                !(variable && previous->owner == def.owner &&
                                  previous->kind() == TemplateKind::Variable)))
        continue;
      if (previous->alias != def.alias ||
          (previous->name != def.name && !same_global_template(*previous)) ||
          previous->params.size() != def.params.size())
        diagnostic(loc,
                   "conflicting declaration of template '" + def.name + "'",
                   "E.template.redecl");
      if (variable) {
        auto left = enclosing_parameters(*previous),
             right = enclosing_parameters(def);
        if (!matching_heads(*previous, def, left, right, this))
          diagnostic(
              loc, "conflicting variable template head for '" + def.name + "'",
              "E.template.redecl");
        check_variable(*previous, left, right);
      } else if (def.alias) {
        // Distinct dependent spellings can denote equivalent aliases.
        // Diagnose a type mismatch only when both have a semantic form.
        if (!equivalent_heads(*previous, def, this) ||
            (previous->alias_type && def.alias_type &&
             !previous->alias_type->equivalent(ctx, *def.alias_type)))
          diagnostic(loc, "conflicting alias template '" + def.name + "'",
                     "E.template.redecl");
      } else {
        if ((class_template_key(*previous) == "union") !=
                (class_template_key(def) == "union") ||
            !equivalent_heads(*previous, def, this))
          diagnostic(loc,
                     "conflicting declaration of class template '" + def.name +
                         "'",
                     "E.template.redecl");
        if (!previous->forward && !def.forward)
          diagnostic(loc, "redefinition of class template '" + def.name + "'",
                     "E.template.redecl");
      }
      if (exporting && !owner && !previous->exported)
        diagnostic(loc, "export follows non-exported template declaration",
                   "E.module.redeclaration");
      if (def.forward || def.alias) {
        merge_template_defaults(*previous, def, loc);
      } else {
        merge_template_defaults(def, *previous, loc);
        // Update the original entity in place. Using-declarations, module
        // bindings and template-template arguments all retain its address.
        if (auto pending = ctx.waiting.classes.extract(previous))
          for (auto type : pending.mapped()) {
            auto it = ctx.pending_classes.find(type);
            if (it == ctx.pending_classes.end() ||
                it->second.pattern != previous)
              continue;
            SemanticEvent update(ctx, "template.rebind", "temp.inst", loc,
                                 previous);
            update.entity(type);
            if (update) {
              update.row()["instance"] = type->name;
              update.row()["definition"] = def.loc.json();
            }
            rebind_parameters(it->second.scope, previous->params, def.params);
            update.finish("pending");
          }
        // Existing specializations are keyed by the primary's canonical
        // name. Lookup inside the definition still uses its own scope.
        def.name = previous->name;
        def.first_declaration = previous->first_declaration;
        def.declared_at = previous->declared_at;
        def.access = previous->access;
        def.template_name = previous->template_name;
        def.exported = previous->exported;
        def.interface_template |= previous->interface_template;
        *previous = std::move(def);
        if (variable)
          complete_variables(previous);
      }
      check_defaults(*previous, loc);
      publish(previous->name, nullptr, nullptr, nullptr, previous);
      return true;
    }
    if (external_member &&
        ((def.owner && def.owner->complete && def.record) || variable))
      diagnostic(loc, "no matching declaration for '" + def.name + "'",
                 "E.member.definition");
  }
  if (def.record || def.alias || (def.variable && !def.is_concept))
    check_defaults(def, loc);
  if ((def.record || variable) && def.partial) {
    // [temp.spec.partial.general] Repeating the primary's parameters
    // in order can specialize it only through stronger constraints.
    // A missing defaulted argument, a narrower parameter type or a
    // different pack structure can itself restrict the specialization.
    auto repeats_primary = [&](const Template &primary) {
      if (def.params.empty() || def.pattern.size() != def.params.size() ||
          def.params.size() != primary.params.size())
        return false;
      for (size_t i = 0; i < def.params.size(); ++i) {
        const auto &param = def.params[i];
        auto arg = def.pattern[i];
        if (param.pack) {
          if (arg.empty() || !arg.back().is("..."))
            return false;
          arg.pop_back();
        }
        if (param.type && arg.size() > 1 && arg.back().is(">"))
          TemplateMatch{*this, def}.expand_alias(arg);
        if (arg.size() != 1 || !arg.front().is(param.name))
          return false;
      }
      auto left = enclosing_parameters(primary),
           right = enclosing_parameters(def);
      return equivalent(primary.params, def.params, left, right, 0, this,
                        &primary, &def);
    };
    // The specialization's template-id must fit the primary at its
    // declaration, even if a later use would simply select the primary.
    // Leave an unexpanded argument pack to deduction.
    if (std::ranges::none_of(def.pattern, [](const Tokens &arg) {
          return !arg.empty() && arg.back().is("...");
        }))
      for (auto primary : declarations) {
        if (primary->partial || primary->kind() != def.kind() ||
            (primary->name != def.name && !same_global_template(*primary)))
          continue;
        auto &params = primary->params;
        auto n = def.pattern.size();
        if ((n > params.size() && (params.empty() || !params.back().pack)) ||
            (n < params.size() && !params[n].pack && !params[n].has_default()))
          diagnostic(loc,
                     "wrong number of template arguments in partial "
                     "specialization of '" +
                         def.name + "'",
                     "E.template.specialization");
        break;
      }
    for (auto previous : declarations) {
      if (!previous->partial && previous->kind() == def.kind() &&
          (previous->name == def.name || same_global_template(*previous)) &&
          repeats_primary(*previous) && !more_constrained(def, *previous))
        diagnostic(loc,
                   "partial specialization of '" + def.name +
                       "' is not more specialized than the primary template",
                   "E.template.specialization");
      if (def.record && previous->record && !previous->partial &&
          (class_template_key(*previous) == "union") !=
              (class_template_key(def) == "union"))
        diagnostic(loc, "class key does not match primary template",
                   "E.template.specialization");
      if (previous->kind() != def.kind() || !previous->partial ||
          previous->pattern.size() != def.pattern.size())
        continue;
      auto left = enclosing_parameters(*previous),
           right = enclosing_parameters(def);
      if (!matching_heads(*previous, def, left, right, this))
        continue;
      bool same = true;
      for (size_t i = 0; i < def.pattern.size(); ++i)
        if (key(previous->pattern[i], left) != key(def.pattern[i], right)) {
          same = false;
          break;
        }
      if (!same)
        continue;
      if (variable)
        check_variable(*previous, left, right);
      else if (!previous->forward && !def.forward)
        diagnostic(loc,
                   "redefinition of class template specialization '" +
                       def.name + "'",
                   "E.template.redecl");
      if (!def.forward) {
        *previous = def;
        if (variable)
          complete_variables(previous);
      }
      publish(previous->name, nullptr, nullptr, nullptr, previous);
      return true;
    }
    return false;
  }
  if (!def.record && !def.alias && !def.variable && !def.guide) {
    auto n = def.body.size();
    bool is_deleted_or_defaulted = n >= 3 && def.body[n - 3].is("=");
    if (!is_deleted_or_defaulted && n >= 6 && def.body[n - 2].is(")")) {
      size_t k = n - 3;
      while (k > 0 && def.body[k].kind == Kind::String)
        --k;
      if (k >= 2 && def.body[k].is("(") && def.body[k - 1].is("delete") &&
          def.body[k - 2].is("="))
        is_deleted_or_defaulted = true;
    }
    def.forward = n && def.body.back().is(";") && !is_deleted_or_defaulted;
    bool reference = written_qualified && def.friend_class;
    if (reference && !def.forward)
      diagnostic(loc, "a qualified friend template cannot be defined here",
                 "E.friend.function");
    if (def.friend_class) {
      if (def.friend_class->enclosing_function)
        diagnostic(loc, "a local class cannot declare a friend template",
                   "E.friend.function");
      if (def.forward && separate_friend(def))
        diagnostic(
            loc,
            "friend template with an enclosing constraint must be a definition",
            "E.template.redecl");
      if (def.forward)
        if (auto sig = signature(def, {}); sig && friend_defaults(def, *sig))
          diagnostic(loc,
                     "a friend template with defaults must be a definition",
                     "E.template.redecl");
    }
    // An exception specification can be fixed by the enclosing
    // specialization while the function template itself stays dependent.
    // Compare the converted condition only for differing spellings. Do
    // not evaluate an operand that still needs function arguments.
    auto fixed_specification =
        [&](const Template &pattern,
            const Signature &sig) -> std::optional<bool> {
      if (sig.exception.empty())
        return false;
      if (sig.exception_tokens.empty())
        return true;
      if (sig.exception.contains("$T") || sig.exception.contains("$A"))
        return {};
      Parser condition(ctx, sig.exception_tokens);
      condition.scopes = pattern.environment;
      condition.ns = pattern.scope;
      condition.set_access_context(pattern);
      condition.template_depth = template_depth;
      auto expr = condition.expression();
      if (!condition.done())
        return {};
      return condition.constant_condition(expr);
    };
    Template *selected = nullptr;
    for (auto previous : declarations) {
      if (previous->owner != def.owner || previous->record || previous->alias ||
          previous->variable || previous->guide ||
          (!reference && previous->scope != def.scope &&
           !same_global_template(*previous)))
        continue;
      if (!merge_function_template(ctx, *previous, def,
                                   def.owner && !external_member && !reference,
                                   fixed_specification))
        continue;
      if (reference) {
        if (selected && selected != previous)
          diagnostic(loc, "ambiguous friend template '" + def.name + "'",
                     "E.friend.function");
        selected = previous;
        continue;
      }
      // [temp.friend] A declaration with a template-head befriends the
      // primary, not just the specializations already instantiated. Keep
      // this address across a later definition and parameter renaming.
      if (def.friend_class)
        def.friend_class->friend_templates.insert(previous);
      bool visible = !previous->hidden_friend() || !def.hidden_friend();
      if (previous->hidden_friend() && !def.hidden_friend()) {
        // Ordinary lookup starts at this namespace declaration. ADL may
        // have instantiated the same entity while it was still hidden.
        ctx.declarations.introduce(def.name, previous->first_declaration, loc,
                                   def.first_declaration);
        if (auto it = ctx.overloads.find(def.name); it != ctx.overloads.end())
          for (auto f : it->second)
            if (f->pattern == previous)
              f->hidden_in.clear();
      }
      if (def.forward)
        previous->namespace_declared = visible;
      else
        def.namespace_declared = visible;
      if (exporting && !previous->exported)
        diagnostic(loc,
                   "export follows non-exported function template declaration",
                   "E.module.redeclaration");
      if (!def.forward) {
        // The merge can insert defaults with renamed parameters, or
        // carry attributes and contracts from the first declaration.
        // Bind the effective signature before publishing the definition.
        if (def.func_pattern)
          def.func_pattern = DependentFunction::parse(ctx, def);
        // A specialization can be used between its declaration and the
        // definition. Keep its identity, even if parameter names change.
        auto old_params = previous->params;
        if (def.owner)
          def.access = previous->access;
        def.name = previous->name;
        def.loc = previous->loc;
        def.declared_at = previous->declared_at;
        def.first_declaration = previous->first_declaration;
        def.exported = previous->exported;
        def.interface_template |= previous->interface_template;
        def.linkage_pattern = previous->linkage_pattern;
        *previous = def;
        // A forward use may have been explicitly specialized meanwhile.
        // Detach this batch before instantiating any requested bodies.
        auto pending = ctx.waiting.functions.extract(previous);
        if (pending)
          for (auto &id : pending.mapped()) {
            auto f = ctx.instantiated.at(id);
            if (f->pattern != previous || f->explicit_specialization ||
                f->defined || !ctx.delayed.contains(f))
              continue;
            SemanticEvent update(ctx, "template.rebind", "temp.inst", loc,
                                 previous);
            update.entity(f);
            auto saved = std::move(ctx.delayed.at(f));
            ctx.delayed.erase(f);
            rebind_parameters(saved.scopes.back(), old_params, def.params);
            Parser p(ctx, def.body);
            p.scopes = def.environment;
            p.scopes.push_back(std::move(saved.scopes.back()));
            p.ns = def.scope;
            p.owner = def.owner;
            p.friend_class = def.friend_class;
            p.member_access = def.access;
            p.template_depth = saved.depth;
            p.template_order = f->template_order;
            p.specialization = id;
            p.constrained = f->constrained;
            if (std::ranges::any_of(def.params, &TemplateParam::pack))
              p.expand_signature(def);
            bool requested = f->body_requested();
            p.instantiate_function(*previous);
            f->pattern = previous;
            f->first_declaration = previous->first_declaration;
            if (requested) {
              if (ctx.pending_bodies && def.friend_class &&
                  !def.friend_class->complete)
                ctx.pending_bodies->push_back(f);
              else
                require_body(f, f->loc);
            }
            update.finish(requested ? "requested" : "pending");
          }
      }
      publish(previous->name, nullptr, nullptr, nullptr, previous);
      return true;
    }
    if (selected) {
      // [class.friend] Check the member actually selected, after overload
      // matching and before granting access in the opposite direction.
      require_access(selected->owner, selected->access, selected->name, loc,
                     selected->owner);
      def.friend_class->friend_templates.insert(selected);
      return true;
    }
    if (external_member)
      diagnostic(loc, "no matching declaration for '" + def.name + "'",
                 "E.member.definition");
  }
  return false;
}
} // namespace cf::front
