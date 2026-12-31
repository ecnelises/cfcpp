#include "front/dependent.hpp"
#include "front/match.hpp"
#include "front/parser.hpp"
#include "front/precedence.hpp"
#include <algorithm>
#include <charconv>

namespace cf::front {
namespace {
// A variable template, a static constexpr member and a field each have
// an optional array suffix and an initializer following the declarator-id.
struct DataDeclarator {
  Token name;
  DependentType type;
  ValuePattern value;
  Loc init_loc;
  ValuePattern bit_width;
};

enum class DataKind { Field, Constant, Alias };

void check_method_binding(const Template &def, std::span<const Token> head) {
  if (std::ranges::find(head, "operator", &Token::text) == head.end() &&
      std::ranges::find(head, "friend", &Token::text) == head.end() &&
      parameter_id(head) == head.size() - 1)
    check_template_binding(def, head.back());
}

// A lambda or a requires-expression may contain its own semicolons.
auto data_end(std::span<const Token> members) {
  int depth = 0;
  for (auto it = members.begin(); it != members.end(); ++it) {
    if (!depth && it->is(";"))
      return it;
    if (it->is("{") || it->is("(") || it->is("["))
      ++depth;
    else if ((it->is("}") || it->is(")") || it->is("]")) && --depth < 0)
      break;
  }
  return members.end();
}

std::optional<DataDeclarator>
parse_data(Context &ctx, const Template &def, std::span<const Token> decl,
           DataKind kind, string_view self_name = {},
           const FileSet *locals = nullptr,
           std::optional<DependentType> *specifiers = nullptr,
           std::span<const string> earlier_fields = {}, ValueScope names = {}) {
  bool shared = specifiers && specifiers->has_value();
  size_t init = 0, suffix = decl.size();
  int depth = 0, angles = 0;
  for (; init < decl.size(); ++init) {
    const auto &tok = decl[init];
    // Parentheses in a template argument belong to the type, not to a
    // function declarator. Keep shifts inside parentheses intact.
    if (!depth && suffix == decl.size()) {
      if (tok.is("<"))
        ++angles;
      else if (angles && tok.is(">"))
        --angles;
      else if (angles && tok.is(">>"))
        angles -= 2;
    }
    if (!depth && !angles && (tok.is("=") || tok.is("{")))
      break;
    if (!depth && !angles && suffix == decl.size()) {
      if (tok.is(":") || (tok.is("[") && (!init || !decl[init - 1].is("..."))))
        suffix = init;
      if (tok.is("(") && (!init || !decl[init - 1].is("decltype")))
        return {};
    }
    if (tok.is("(") || tok.is("["))
      ++depth;
    else if ((tok.is(")") || tok.is("]")) && --depth < 0)
      return {};
  }
  size_t end = std::min(suffix, init);
  if (depth || end < (shared ? 1u : 2u))
    return {};
  const auto &name = decl[end - 1];
  if (!name.id() || keyword(name.text) ||
      (kind != DataKind::Field && locals && locals->contains(name.text)))
    return {};
  DataDeclarator data{name};
  Tokens type(decl.begin(), decl.begin() + end - 1);
  if (end < init && decl[end].is(":")) {
    if (kind != DataKind::Field || end + 1 == init)
      return {};
    data.bit_width =
        DependentValue::parse(ctx, def, decl.subspan(end + 1, init - end - 1),
                              ValueForm::Expression, names);
    if (!data.bit_width)
      return {};
  } else {
    type.insert(type.end(), decl.begin() + end, decl.begin() + init);
  }
  // Earlier aliases can name types and earlier static members can
  // occur in value operands. Leave other class lookup to replay.
  if (locals)
    for (size_t i = 0; i < type.size(); ++i)
      if (type[i].id() && locals->contains(type[i].text) &&
          !type[i].is(self_name) && (!i || !type[i - 1].is("::")) &&
          !names.type_alias(def, type[i].text) &&
          std::ranges::find(names.static_members, type[i].text) ==
              names.static_members.end())
        return {};
  auto pattern =
      shared
          ? DependentType::declarator(ctx, def, **specifiers, type, nullptr,
                                      &names)
          : DependentType::parse(ctx, def, type, 0, self_name, nullptr,
                                 kind == DataKind::Constant, &names,
                                 specifiers ? &specifiers->emplace() : nullptr);
  if (!pattern || (kind != DataKind::Alias && incomplete_self_member(*pattern)))
    return {};
  check_template_binding(def, name);
  if (kind == DataKind::Constant) {
    // A placeholder can occur inside a pointer or reference declarator.
    // decltype(auto) must be the entire declared type.
    if (pattern->placeholder == DeducedType::DecltypeAuto &&
        !pattern->layers.empty())
      return {};
    for (auto &layer : pattern->layers)
      if (pattern->deduced() ? layer.kind == K::Array
                             : layer.kind == K::Ref || layer.kind == K::RRef)
        return {};
  }
  data.type = std::move(*pattern);
  if (init == decl.size() && kind != DataKind::Constant)
    return data;
  if (kind == DataKind::Alias || init + 1 >= decl.size())
    return {};
  data.init_loc = decl[init].loc;
  bool direct = decl[init].is("{");
  auto tokens = decl.subspan(init + !direct);
  auto form = direct ? ValueForm::DirectInit : ValueForm::CopyInit;
  data.value = DependentValue::parse(ctx, def, tokens, form,
                                     {.fields = earlier_fields,
                                      .allow_this = kind == DataKind::Field,
                                      .allow_lambda = true,
                                      .aliases = names.aliases,
                                      .injected_name = names.injected_name,
                                      .class_head = names.class_head,
                                      .static_members = names.static_members,
                                      .class_lookup = names.class_lookup});
  if (!data.value)
    return {};
  return data;
}

bool parenthesized(std::span<const Token> toks, size_t &pos,
                   std::span<const Token> &out) {
  if (pos >= toks.size() || !toks[pos].is("("))
    return false;
  int pdepth = 0;
  size_t close = pos;
  while (close < toks.size()) {
    if (toks[close].is("("))
      ++pdepth;
    else if (toks[close].is(")")) {
      if (--pdepth == 0)
        break;
    }
    ++close;
  }
  if (close >= toks.size() || pdepth != 0 || close <= pos + 1)
    return false;
  out = toks.subspan(pos + 1, close - pos - 1);
  pos = close + 1;
  return true;
}

bool parse_paren_value(Context &ctx, const Template &def,
                       std::span<const Token> toks, size_t &pos,
                       ValuePattern &out, ValueScope names = {}) {
  std::span<const Token> contents;
  if (!parenthesized(toks, pos, contents))
    return false;
  out = DependentValue::parse(ctx, def, contents, ValueForm::Expression, names);
  return bool(out);
}

struct PendingException {
  std::span<const Token> tokens;

  bool read(std::span<const Token> input, size_t &pos, bool &unconditional) {
    if (pos >= input.size() || !input[pos].is("noexcept"))
      return true;
    ++pos;
    if (pos < input.size() && input[pos].is("("))
      return parenthesized(input, pos, tokens);
    unconditional = true;
    return true;
  }

  bool bind(Context &ctx, const Template &head, ValueScope names,
            ValuePattern &out) const {
    if (tokens.empty())
      return true;
    out =
        DependentValue::parse(ctx, head, tokens, ValueForm::Expression, names);
    return bool(out);
  }
};

bool parse_trailing_ret(std::span<const Token> toks, size_t &pos,
                        size_t &ret_start, size_t &ret_end) {
  if (pos >= toks.size() || !toks[pos].is("->"))
    return false;
  ++pos;
  ret_start = pos;
  int pd = 0, bd = 0, brd = 0;
  while (pos < toks.size() &&
         (pd || bd || brd ||
          (!toks[pos].is("{") && !toks[pos].is("requires") &&
           !toks[pos].is(";")))) {
    if (toks[pos].is("("))
      ++pd;
    else if (toks[pos].is(")") && pd > 0)
      --pd;
    else if (toks[pos].is("["))
      ++bd;
    else if (toks[pos].is("]") && bd > 0)
      --bd;
    else if (toks[pos].is("{"))
      ++brd;
    else if (toks[pos].is("}") && brd > 0)
      --brd;
    ++pos;
  }
  if (pd || bd || brd || pos <= ret_start)
    return false;
  ret_end = pos;
  return true;
}

bool parse_requires_expr(Context &ctx, const Template &def,
                         std::span<const Token> toks, size_t &pos,
                         ValuePattern &out, bool stop_on_colon,
                         ValueScope names) {
  if (pos >= toks.size() || !toks[pos].is("requires"))
    return false;
  ++pos;
  size_t start = pos;
  int pd = 0, bd = 0, brd = 0;
  while (pos < toks.size() &&
         (pd || bd || brd ||
          (!toks[pos].is("{") && !toks[pos].is(";") && !toks[pos].is("=") &&
           !(stop_on_colon && toks[pos].is(":"))))) {
    if (toks[pos].is("("))
      ++pd;
    else if (toks[pos].is(")") && pd > 0)
      --pd;
    else if (toks[pos].is("["))
      ++bd;
    else if (toks[pos].is("]") && bd > 0)
      --bd;
    else if (toks[pos].is("{"))
      ++brd;
    else if (toks[pos].is("}") && brd > 0)
      --brd;
    ++pos;
  }
  if (pd || bd || brd || pos <= start)
    return false;
  out = DependentValue::parse(ctx, def, toks.subspan(start, pos - start),
                              ValueForm::Expression, names);
  return bool(out);
}

std::span<const Token> split_param_declarator(const Template &def,
                                              std::span<const Token> decl_part,
                                              string &pname, Loc &ploc,
                                              Tokens &ptype_buf) {
  pname.clear();
  ploc = decl_part.front().loc;
  auto id = parameter_id(decl_part);
  if (id == decl_part.size())
    return decl_part;
  // Keep array bounds and parenthesized declarators around the same
  // identifier that deduction and redeclaration matching remove.
  check_template_binding(def, decl_part[id]);
  pname = decl_part[id].text;
  ploc = decl_part[id].loc;
  if (id + 1 == decl_part.size())
    return decl_part.first(id);
  ptype_buf.assign(decl_part.begin(), decl_part.end());
  ptype_buf.erase(ptype_buf.begin() + id);
  return ptype_buf;
}

// The same parameter declarations feed the signature and positional
// references in defaults, constraints and bodies. Keep the names only
// until the body has been parsed.
struct ParameterNames {
  vector<string> names;
  vector<size_t> packs;
  struct Default {
    size_t index;
    std::span<const Token> tokens;
  };
  vector<Default> initializers;

  // [dcl.fct.default] The class is complete at the point of a default
  // argument. Its parameter scope ends at the current declarator.
  bool bind_defaults(Context &ctx, const Template &def,
                     vector<DependentParameter> &params,
                     ValueScope scope) const {
    for (auto &[slot, tokens] : initializers) {
      scope.method_params = std::span(names).first(slot + 1);
      scope.method_packs =
          std::span(packs.begin(), std::ranges::lower_bound(packs, slot));
      auto value =
          DependentValue::parse(ctx, def, tokens, ValueForm::CopyInit, scope);
      if (!value)
        return false;
      if (auto use = value->evaluated_parameter()) {
        auto index = use->method_param ? *use->method_param
                                       : *use->pack_index_param;
        fail(use->loc, "parameter '" + names[index] +
                           "' used in a default argument",
             "E.param.default");
      }
      params[slot].default_value = std::move(value);
    }
    return true;
  }

  // Special members and defaulted comparisons use a compact signature.
  // Retain their parameter slots while binding their exception conditions.
  bool special(std::span<const Token> list, string_view class_name) {
    if (list.empty())
      return true;
    for (auto part : split_argument_views(list)) {
      if (part.empty())
        return false;
      const auto &last = part.back();
      if (!last.id() || last.is(class_name)) {
        names.emplace_back();
        continue;
      }
      if (std::ranges::find(names, last.text) != names.end())
        return false;
      names.push_back(last.text);
    }
    return true;
  }

  bool parse(Context &ctx, const Template &def, std::span<const Token> tokens,
             vector<DependentParameter> &params, ParameterForm form,
             string_view self_name = {}, ValueScope scope = {}) {
    if (tokens.size() == 1 && tokens.front().is("void"))
      return true;
    FileSet seen;
    auto parts = split_argument_views(tokens);
    bool defaults = false;
    for (auto part : parts) {
      if (part.empty())
        return false;
      bool object = part.front().is("this");
      if (object) {
        if (form != ParameterForm::ExplicitObject || !params.empty())
          return false;
        part = part.subspan(1);
      }
      size_t end = 0;
      std::optional<size_t> dots;
      TemplateNesting nesting;
      for (; end < part.size(); ++end) {
        auto &tok = part[end];
        if (nesting.top_level()) {
          if (tok.is("="))
            break;
          if (tok.is("...") &&
              (end + 1 == part.size() || !part[end + 1].is("["))) {
            if (dots)
              return false;
            dots = end;
          }
        }
        nesting.advance(tok, part.first(end));
      }
      if (!end || !nesting.top_level())
        return false;
      if (end < part.size()) {
        if (object || dots || end + 1 == part.size())
          return false;
        initializers.push_back({params.size(), part.subspan(end + 1)});
        defaults = true;
      } else if (!dots && defaults) {
        return false;
      }
      auto decl = part.first(end);
      Tokens expansion;
      if (dots) {
        if (!allows_parameter_pack(form) ||
            (*dots + 1 != end && !(*dots + 2 == end && part.back().id() &&
                                   !keyword(part.back().text))))
          return false;
        expansion.assign(decl.begin(), decl.end());
        expansion.erase(expansion.begin() + *dots);
        if (expansion.empty())
          return false;
        decl = expansion;
      }
      string name;
      Loc loc;
      Tokens storage;
      auto type_tokens = split_param_declarator(def, decl, name, loc, storage);
      if (!name.empty() && !seen.insert(name).second)
        return false;
      PackExpansion expanded;
      auto type =
          DependentType::parse(ctx, def, type_tokens, 0, self_name,
                               dots ? &expanded : nullptr, false, &scope);
      if (!type || (dots && expanded.empty()))
        return false;
      // An unqualified free function's parameter is not a type-only
      // context. Let the ordinary parser resolve ambiguous qualifiers.
      if (form == ParameterForm::FreeTemplate && !type->member_path.empty() &&
          std::ranges::none_of(type_tokens,
                               [](const Token &t) { return t.is("typename"); }))
        return false;
      if (parts.size() == 1 && !object && !dots && name.empty() &&
          end == part.size() && TemplateMatch::fixed_void(ctx, *type))
        return true;
      if (dots)
        packs.push_back(params.size());
      params.push_back(
          {name, loc, std::move(*type), {}, object, std::move(expanded)});
      names.push_back(std::move(name));
    }
    return true;
  }
};
} // namespace

std::shared_ptr<const DependentClass>
DependentClass::parse(Context &ctx, const Template &def,
                      std::span<const Token> override_body, unsigned nest_depth,
                      const Lookup *outer) {
  auto body = override_body.empty() ? std::span(def.body) : override_body;
  bool is_nested = !override_body.empty();
  bool forward = !is_nested && def.forward;
  // Keep the class key, name and body positions used by the semantic
  // parser. Only the direct fields receive the attribute, so nested
  // records still inherit the lexical pragma state of their own tokens.
  Tokens normalized;
  bool packed = false;
  if (!forward && body.size() >= 5 && body.back().is(";")) {
    auto after_key = body.subspan(1);
    auto head = gnu_packed(after_key);
    if (after_key.size() >= 7 && after_key[0].is("[") && after_key[1].is("[") &&
        after_key[2].is("gnu") && after_key[3].is("::") &&
        (after_key[4].is("packed") || after_key[4].is("__packed__")) &&
        after_key[5].is("]") && after_key[6].is("]"))
      head = 7;
    auto end = body.size() - 1;
    while (end && !body[end - 1].is("}"))
      --end;
    auto tail = body.size() - 1 - end;
    if (end <= 1 + head || (tail && gnu_packed(body.subspan(end)) != tail))
      return {};
    if (head || tail) {
      packed = true;
      normalized.reserve(body.size() - head - tail);
      normalized.push_back(body.front());
      normalized.insert(normalized.end(), body.begin() + 1 + head,
                        body.begin() + end);
      normalized.push_back(body.back());
      body = normalized;
    }
  }
  if ((!is_nested && def.owner) || def.params.empty() ||
      (forward ? body.size() != 3 : body.size() < 5) || !body.back().is(";") ||
      (!forward && !body[body.size() - 2].is("}")) ||
      !(body[0].is("struct") || body[0].is("class") || body[0].is("union")) ||
      (is_nested ? (!body[1].id() || keyword(body[1].text))
                 : !body[1].is(unqualified(def.name))))
    return {};
  if (!supported_template_parameters(def.params))
    return {};
  auto result = std::make_shared<DependentClass>();
  result->loc = body.front().loc;
  result->packing = body.front().packing;
  result->end_packing = body[body.size() - 2].packing;
  result->is_class = body[0].is("class");
  result->is_union = body[0].is("union");
  // A forward declaration supplies a class-key for an incomplete instance.
  // Definition selection and completion still consult Template::forward.
  if (forward)
    return result;
  result->is_final = body[2].is("final");
  auto open = result->is_final ? 3u : 2u;
  if (!result->is_union && open < body.size() && body[open].is(":")) {
    ++open;
    for (;;) {
      if (open >= body.size())
        return {};
      auto base_loc = body[open].loc;
      if (open + 1 < body.size() && body[open].is("[") &&
          body[open + 1].is("["))
        return {};
      Access access = result->is_class ? Access::Private : Access::Public;
      bool is_virtual = false, explicit_access = false;
      while (open < body.size() &&
             (body[open].is("virtual") || body[open].is("public") ||
              body[open].is("protected") || body[open].is("private"))) {
        if (body[open].is("virtual")) {
          if (is_virtual)
            return {};
          is_virtual = true;
        } else {
          if (explicit_access)
            return {};
          explicit_access = true;
          access = body[open].is("public")      ? Access::Public
                   : body[open].is("protected") ? Access::Protected
                                                : Access::Private;
        }
        ++open;
      }
      auto start = open;
      int angle = 0, paren = 0, bracket = 0;
      while (open < body.size()) {
        auto &tok = body[open];
        if (!angle && !paren && !bracket && (tok.is(",") || tok.is("{")))
          break;
        if (tok.is("("))
          ++paren;
        else if (tok.is(")") && paren > 0)
          --paren;
        else if (tok.is("["))
          ++bracket;
        else if (tok.is("]") && bracket > 0)
          --bracket;
        else if (!paren && !bracket && tok.is("<"))
          ++angle;
        else if (!paren && !bracket && tok.is(">") && angle > 0)
          --angle;
        else if (!paren && !bracket && tok.is(">>") && angle > 0)
          angle = angle >= 2 ? angle - 2 : 0;
        ++open;
      }
      if (open == start || open >= body.size() || angle || paren || bracket)
        return {};
      auto base_tokens = body.subspan(start, open - start);
      if (base_tokens.back().is("...") ||
          std::ranges::any_of(base_tokens,
                              [&](auto &w) { return w.is(body[1].text); }))
        return {};
      ValueScope enclosing{.class_lookup = outer};
      auto btype = DependentType::parse(ctx, def, base_tokens, 0, {}, nullptr,
                                        false, &enclosing);
      if (!btype || !btype->layers.empty() ||
          btype->cv != DependentType::Cv{} ||
          (btype->fixed &&
           (!btype->fixed->object() || btype->fixed->record->is_union)))
        return {};
      result->bases.push_back(
          {std::move(*btype), base_loc, access, is_virtual});
      if (body[open].is(",")) {
        ++open;
        continue;
      }
      break;
    }
  }
  if (open >= body.size() || !body[open].is("{"))
    return {};
  auto members = body.subspan(open + 1, body.size() - open - 3);
  Access current_access = result->is_class ? Access::Private : Access::Public;
  size_t initialized_fields = 0;
  FileSet local{body[1].text};
  Lookup lookup{outer, local, result->bases};
  vector<string> earlier_fields, static_data, visible_data;
  // [class.mem.general] A noexcept-specifier has the complete class
  // scope, including members declared later. Keep only views into body
  // until all declarations and their parameter names are available.
  struct PendingEquality {
    DefaultedEq eq;
    PendingException condition;
    ParameterNames params;
  };
  vector<PendingEquality> pending_equalities;
  struct PendingAssignment {
    SpecialAssign op;
    PendingException condition;
    ParameterNames params;
  };
  vector<PendingAssignment> pending_assignments;
  struct PendingCtorInit {
    string target;
    std::optional<size_t> base_index;
    Loc loc;
    vector<Tokens> arg_tokens;
    bool braced = false;
    bool delegating = false;
  };
  struct PendingCtor {
    Ctor ctor;
    ParameterNames params;
    vector<PendingCtorInit> inits;
    Tokens body_tokens;
    PendingException condition;
  };
  vector<PendingCtor> pending_ctors;
  struct PendingDtor {
    SpecialDtor dtor;
    Tokens body_tokens;
    PendingException condition;
  };
  vector<PendingDtor> pending_dtors;
  struct PendingMethod {
    Method method;
    ParameterNames params;
    Tokens ret_tokens;
    PendingException condition;
  };
  vector<PendingMethod> pending_methods;
  struct PendingMemberTemplate {
    MemberTemplate mt;
    Template combined_def;
    ParameterNames params;
    Tokens ret_tokens;
    PendingException condition;
  };
  vector<PendingMemberTemplate> pending_member_templates;
  auto parse_delete_tail = [&](size_t start, string &reason,
                               size_t &next_pos) -> bool {
    if (start + 2 >= members.size() || !members[start].is("=") ||
        !members[start + 1].is("delete"))
      return false;
    size_t k = start + 2;
    reason.clear();
    if (k < members.size() && members[k].is("(")) {
      if (ctx.opt.dialect.year < 26)
        return false;
      ++k;
      if (k >= members.size() || members[k].kind != Kind::String)
        return false;
      while (k < members.size() && members[k].kind == Kind::String) {
        try {
          auto text = decode(members[k], ctx.opt.dialect);
          if (!text.suffix.empty() || !text.prefix.empty() ||
              text.numeric_escape)
            return false;
          reason += text.bytes;
        } catch (const Error &) {
          return false;
        }
        ++k;
      }
      if (k >= members.size() || !members[k].is(")"))
        return false;
      ++k;
    }
    if (k >= members.size() || !members[k].is(";"))
      return false;
    next_pos = k + 1;
    return true;
  };
  // A forward declaration and its definition share the original
  // entity. A member template's combined parameter list is a temporary,
  // so retain the outer primary instead of referring to that copy.
  const Template *class_head = nullptr;
  if (!is_nested && !def.partial) {
    class_head = &def;
    if (auto it = ctx.generic.find(def.name); it != ctx.generic.end())
      for (auto *candidate : it->second)
        if (candidate->record && !candidate->partial && !candidate->owner) {
          class_head = candidate;
          break;
        }
  }
  while (!members.empty()) {
    ValueScope visible{.fields = static_data,
                       .aliases = result->aliases,
                       .injected_name = body[1].text,
                       .class_head = class_head,
                       .static_members = static_data,
                       .class_lookup = &lookup};
    if (members.front().is(";")) {
      members = members.subspan(1);
      continue;
    }
    if (members.size() >= 2 && members[1].is(":") &&
        (members[0].is("public") || members[0].is("protected") ||
         members[0].is("private"))) {
      current_access = members[0].is("public")      ? Access::Public
                       : members[0].is("protected") ? Access::Protected
                                                    : Access::Private;
      members = members.subspan(2);
      continue;
    }
    if (nest_depth < 8 && members.size() >= 5 &&
        (members[0].is("struct") || members[0].is("class") ||
         members[0].is("union")) &&
        members[1].id() && !keyword(members[1].text) &&
        (members[2].is("final") || members[2].is(":") || members[2].is("{"))) {
      auto &nname = members[1].text;
      check_template_binding(def, members[1]);
      if (local.contains(nname))
        return {};
      size_t k = members[2].is("final") ? 3u : 2u;
      while (k < members.size() && !members[k].is("{") && !members[k].is(";"))
        ++k;
      if (k < members.size() && members[k].is("{")) {
        int bdepth = 0;
        size_t close_b = k;
        while (close_b < members.size()) {
          if (members[close_b].is("{"))
            ++bdepth;
          else if (members[close_b].is("}")) {
            if (--bdepth == 0)
              break;
          }
          ++close_b;
        }
        if (close_b + 1 >= members.size() || bdepth != 0 ||
            !members[close_b + 1].is(";"))
          return {};
        auto sub = DependentClass::parse(
            ctx, def, members.subspan(0, close_b + 2), nest_depth + 1, &lookup);
        if (!sub)
          return {};
        local.insert(nname);
        result->nested_classes.push_back(
            {nname, members[1].loc, current_access, std::move(sub)});
        members = members.subspan(close_b + 2);
        continue;
      }
    }
    if (members.size() >= 4 && members[0].is("enum")) {
      size_t k = 1;
      bool scoped = false;
      if (k < members.size() &&
          (members[k].is("class") || members[k].is("struct"))) {
        scoped = true;
        ++k;
      }
      string ename;
      Loc eloc = members[0].loc;
      bool anonymous = false;
      if (k < members.size() && members[k].id() && !keyword(members[k].text)) {
        ename = members[k].text;
        eloc = members[k].loc;
        check_template_binding(def, members[k]);
        if (local.contains(ename))
          return {};
        ++k;
      } else if (!scoped) {
        anonymous = true;
        ename = ".enum." + to_string(result->nested_enums.size());
      } else {
        return {};
      }
      bool fixed_base = false;
      K underlying = K::Int;
      if (k < members.size() && members[k].is(":")) {
        ++k;
        size_t bstart = k;
        while (k < members.size() && !members[k].is("{") && !members[k].is(";"))
          ++k;
        if (k == bstart || k >= members.size() || !members[k].is("{"))
          return {};
        auto bk = DependentValue::parse_scalar_type(
            members.subspan(bstart, k - bstart));
        if (!bk || !ctx.types[*bk]->integral())
          return {};
        underlying = *bk;
        fixed_base = true;
      }
      if (k >= members.size() || !members[k].is("{"))
        return {};
      int bdepth = 0;
      size_t close_b = k;
      while (close_b < members.size()) {
        if (members[close_b].is("{"))
          ++bdepth;
        else if (members[close_b].is("}")) {
          if (--bdepth == 0)
            break;
        }
        ++close_b;
      }
      if (close_b + 1 >= members.size() || bdepth != 0 ||
          !members[close_b + 1].is(";"))
        return {};
      NestedEnum ne;
      ne.name = std::move(ename);
      ne.loc = eloc;
      ne.scoped = scoped;
      ne.fixed_base = fixed_base;
      ne.underlying = underlying;
      ne.access = current_access;
      auto elist = members.subspan(k + 1, close_b - (k + 1));
      FileSet eseen;
      while (!elist.empty()) {
        int ang = 0, par = 0, brk = 0, brc = 0;
        size_t comma = 0;
        while (comma < elist.size()) {
          auto &tok = elist[comma];
          if (!ang && !par && !brk && !brc && tok.is(","))
            break;
          if (tok.is("("))
            ++par;
          else if (tok.is(")") && par > 0)
            --par;
          else if (tok.is("["))
            ++brk;
          else if (tok.is("]") && brk > 0)
            --brk;
          else if (tok.is("{"))
            ++brc;
          else if (tok.is("}") && brc > 0)
            --brc;
          else if (!par && !brk && !brc && tok.is("<"))
            ++ang;
          else if (!par && !brk && !brc && tok.is(">") && ang > 0)
            --ang;
          else if (!par && !brk && !brc && tok.is(">>") && ang > 0)
            ang = ang >= 2 ? ang - 2 : 0;
          ++comma;
        }
        auto part = elist.first(comma);
        if (part.empty()) {
          if (comma == elist.size())
            break;
          return {};
        }
        if (!part[0].id() || keyword(part[0].text) ||
            !eseen.insert(part[0].text).second)
          return {};
        check_template_binding(def, part[0]);
        ValuePattern eval;
        if (part.size() > 1) {
          if (!part[1].is("=") || part.size() == 2)
            return {};
          eval = DependentValue::parse(ctx, def, part.subspan(2),
                                       ValueForm::Expression,
                                       {.aliases = result->aliases,
                                        .injected_name = body[1].text,
                                        .class_head = class_head,
                                        .class_lookup = &lookup});
          if (!eval)
            return {};
        }
        ne.enumerators.push_back({part[0].text, part[0].loc, std::move(eval)});
        if (!scoped)
          local.insert(part[0].text);
        if (comma == elist.size())
          break;
        elist = elist.subspan(comma + 1);
      }
      if (!anonymous)
        local.insert(ne.name);
      result->nested_enums.push_back(std::move(ne));
      members = members.subspan(close_b + 2);
      continue;
    }
    if (members.front().is("typedef")) {
      auto end = data_end(members);
      if (end == members.end() || end - members.begin() < 3)
        return {};
      auto parts = split_argument_views(std::span(members.begin() + 1, end));
      std::optional<DependentType> specifiers;
      for (auto part : parts) {
        visible.aliases = result->aliases;
        auto data = parse_data(ctx, def, part, DataKind::Alias, body[1].text,
                               &local, &specifiers, {}, visible);
        if (!data)
          return {};
        result->aliases.push_back({data->name.text, data->name.loc,
                                   std::move(data->type), current_access,
                                   static_data.size()});
        local.insert(data->name.text);
      }
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 && members[0].is("using") && members[1].id() &&
        members[2].is("=")) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end == members.end())
        return {};
      auto &aname = members[1].text;
      check_template_binding(def, members[1]);
      if (keyword(aname) || local.contains(aname))
        return {};
      auto rhs = std::span(&*(members.begin() + 3),
                           size_t(end - (members.begin() + 3)));
      if (rhs.empty())
        return {};
      for (size_t i = 0; i < rhs.size(); ++i) {
        if (i + 1 < rhs.size() && rhs[i].is("[") && rhs[i + 1].is("["))
          return {};
        if (rhs[i].id() && local.contains(rhs[i].text) &&
            !rhs[i].is(body[1].text) && !(i > 0 && rhs[i - 1].is("::")) &&
            !visible.type_alias(def, rhs[i].text) &&
            std::ranges::find(static_data, rhs[i].text) == static_data.end())
          return {};
      }
      auto pattern = DependentType::parse(ctx, def, rhs, 0, body[1].text,
                                          nullptr, false, &visible);
      if (!pattern)
        return {};
      result->aliases.push_back({aname, members[0].loc, std::move(*pattern),
                                 current_access, static_data.size()});
      local.insert(aname);
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 && members[0].is("static_assert") &&
        members[1].is("(")) {
      int pdepth = 0;
      size_t close_p = 1;
      while (close_p < members.size()) {
        if (members[close_p].is("("))
          ++pdepth;
        else if (members[close_p].is(")")) {
          if (--pdepth == 0)
            break;
        }
        ++close_p;
      }
      if (close_p + 1 >= members.size() || pdepth != 0 ||
          !members[close_p + 1].is(";"))
        return {};
      auto inner = members.subspan(2, close_p - 2);
      if (inner.empty())
        return {};
      int ang = 0, par = 0, brk = 0, brc = 0;
      size_t comma = inner.size();
      for (size_t k = 0; k < inner.size(); ++k) {
        auto &tok = inner[k];
        if (!ang && !par && !brk && !brc && tok.is(",")) {
          comma = k;
          break;
        }
        if (tok.is("("))
          ++par;
        else if (tok.is(")") && par > 0)
          --par;
        else if (tok.is("["))
          ++brk;
        else if (tok.is("]") && brk > 0)
          --brk;
        else if (tok.is("{"))
          ++brc;
        else if (tok.is("}") && brc > 0)
          --brc;
        else if (!par && !brk && !brc && tok.is("<"))
          ++ang;
        else if (!par && !brk && !brc && tok.is(">") && ang > 0)
          --ang;
        else if (!par && !brk && !brc && tok.is(">>") && ang > 0)
          ang = ang >= 2 ? ang - 2 : 0;
      }
      auto cond_toks = inner.first(comma);
      if (cond_toks.empty())
        return {};
      auto cond = DependentValue::parse(ctx, def, cond_toks,
                                        ValueForm::Expression, visible);
      if (!cond)
        return {};
      string msg;
      if (comma < inner.size()) {
        auto msg_toks = inner.subspan(comma + 1);
        if (msg_toks.empty())
          return {};
        for (auto &mt : msg_toks) {
          if (mt.kind != Kind::String)
            return {};
          try {
            auto text = decode(mt, ctx.opt.dialect);
            if (!text.suffix.empty() || !text.prefix.empty() ||
                text.numeric_escape)
              return {};
            msg += text.bytes;
          } catch (const Error &) {
            return {};
          }
        }
      }
      result->static_asserts.push_back(
          {members[0].loc, std::move(cond), std::move(msg)});
      members = members.subspan(close_p + 2);
      continue;
    }
    if (members.size() >= 4 && members[0].is("using") &&
        members[1].is("enum")) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end == members.end())
        return {};
      auto span = std::span(&*(members.begin() + 2),
                            size_t(end - (members.begin() + 2)));
      if (span.empty())
        return {};
      Ty t = TemplateMatch::fixed_named_type(ctx, def, span, &visible);
      if (!t || t->k != K::Enum || !span.empty() ||
          !ctx.enumerators.contains(t->plain))
        return {};
      if (std::ranges::none_of(result->using_enums,
                               [&](auto &e) { return e.type == t->plain; }))
        result->using_enums.push_back(
            {t->plain, members[0].loc, current_access});
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 && members[0].is("using") && !result->is_union) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end == members.end())
        return {};
      auto span = std::span(&*(members.begin() + 1),
                            size_t(end - (members.begin() + 1)));
      bool type_only = !span.empty() && span.front().is("typename");
      if (type_only)
        span = span.subspan(1);
      int ang = 0, par = 0, brk = 0;
      size_t last_sep = span.size();
      string_view qualifier, last_id;
      for (size_t k = 0; k < span.size(); ++k) {
        auto &tok = span[k];
        if (!ang && !par && !brk && tok.id())
          last_id = tok.text;
        else if (!ang && !par && !brk && tok.is("::")) {
          last_sep = k;
          qualifier = last_id;
        } else if (tok.is("("))
          ++par;
        else if (tok.is(")") && par > 0)
          --par;
        else if (tok.is("["))
          ++brk;
        else if (tok.is("]") && brk > 0)
          --brk;
        else if (!par && !brk && tok.is("<"))
          ++ang;
        else if (!par && !brk && tok.is(">") && ang > 0)
          --ang;
        else if (!par && !brk && tok.is(">>") && ang > 0)
          ang = ang >= 2 ? ang - 2 : 0;
      }
      if (last_sep == 0 || last_sep == span.size())
        return {};
      // Preserve the operator-function-id for lookup after substitution.
      // A conversion-type-id needs a separate dependent type pattern.
      auto tail = span.subspan(last_sep + 1);
      string id;
      if (tail.size() == 1 && tail.front().id() && !keyword(tail.front().text))
        id = tail.front().text;
      else if (!type_only && !tail.empty() && tail.front().is("operator")) {
        if (tail.size() == 2 && tail[1].kind == Kind::Punct &&
            !tail[1].is("::") && !tail[1].is("[:"))
          id = "operator" + tail[1].text;
        else if (tail.size() == 3 && ((tail[1].is("(") && tail[2].is(")")) ||
                                      (tail[1].is("[") && tail[2].is("]"))))
          id = "operator" + tail[1].text + tail[2].text;
        else
          return {};
      } else
        return {};
      auto base_tokens = span.first(last_sep);
      auto btype = DependentType::parse(ctx, def, base_tokens);
      if (!btype || !btype->layers.empty() ||
          btype->cv != DependentType::Cv{} ||
          (btype->fixed && !btype->fixed->object() &&
           btype->fixed->k != K::Enum))
        return {};
      // Capture the identifier before alias substitution changes the
      // type name, as in using Parent<T>::Parent or using T::T.
      auto kind = type_only         ? MemberUsingKind::Type
                  : qualifier == id ? MemberUsingKind::Constructor
                                    : MemberUsingKind::Name;
      if (kind != MemberUsingKind::Constructor)
        local.insert(id);
      result->member_usings.push_back(
          {std::move(*btype), id, members[0].loc, current_access, kind});
      members = members.subspan(size_t(end - members.begin()) + 1);
      continue;
    }
    if (members.size() >= 5 &&
        (members[0].is("static") || members[0].is("constexpr") ||
         members[0].is("inline"))) {
      bool saw_static = false, saw_constexpr = false, saw_inline = false;
      size_t s = 0;
      bool dup = false;
      while (s < members.size() &&
             (members[s].is("static") || members[s].is("constexpr") ||
              members[s].is("inline"))) {
        bool &flag = members[s].is("static")      ? saw_static
                     : members[s].is("constexpr") ? saw_constexpr
                                                  : saw_inline;
        if (flag) {
          dup = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (saw_static && saw_constexpr) {
        if (dup)
          return {};
        // An inline static member function may have no trailing semicolon.
        // In that case leave the declaration for the method parser.
        auto end = data_end(members);
        auto decl = end == members.end() ? std::span<const Token>{}
                                         : std::span(members.begin() + s, end);
        auto parts = split_argument_views(decl);
        if (!parts.empty() && !parts.front().empty()) {
          std::optional<DependentType> specifiers;
          auto data = parse_data(ctx, def, parts.front(), DataKind::Constant,
                                 body[1].text, &local, &specifiers, static_data,
                                 visible);
          if (data) {
            for (size_t i = 0; i < parts.size(); ++i) {
              if (i) {
                // Appending a prior declarator may have moved the vector.
                visible.fields = visible.static_members = static_data;
                data = parse_data(ctx, def, parts[i], DataKind::Constant,
                                  body[1].text, &local, &specifiers,
                                  static_data, visible);
                if (!data)
                  return {};
              }
              bool shared_auto = i && data->type.deduced();
              result->statics.push_back(
                  {data->name.text, data->name.loc, std::move(data->type),
                   std::move(data->value), current_access, shared_auto});
              local.insert(data->name.text);
              static_data.push_back(data->name.text);
              visible_data.push_back(data->name.text);
            }
            members = members.subspan(size_t(end - members.begin()) + 1);
            continue;
          }
        }
      }
    }
    if (members.size() >= 6 && !result->is_union &&
        (members[0].is("friend") || members[0].is("constexpr") ||
         members[0].is("bool") || members[0].is("auto") ||
         members[0].is("std") || members[0].is("::"))) {
      auto end = std::ranges::find(members, ";", &Token::text);
      if (end != members.end()) {
        size_t limit = size_t(end - members.begin());
        size_t s = 0;
        bool is_friend = false, saw_constexpr = false, dup_spec = false;
        while (s < limit &&
               (members[s].is("friend") || members[s].is("constexpr"))) {
          bool &flag = members[s].is("friend") ? is_friend : saw_constexpr;
          if (flag) {
            dup_spec = true;
            break;
          }
          flag = true;
          ++s;
        }
        bool is_spaceship = false;
        string ordering;
        size_t op_open = 0;
        bool looks_eq = false;
        if (s + 3 < limit && members[s].is("bool") &&
            members[s + 1].is("operator") && members[s + 2].is("==") &&
            members[s + 3].is("(")) {
          looks_eq = true;
          op_open = s + 3;
        } else if (s + 3 < limit && members[s].is("auto") &&
                   members[s + 1].is("operator") && members[s + 2].is("<=>") &&
                   members[s + 3].is("(")) {
          looks_eq = true;
          is_spaceship = true;
          op_open = s + 3;
        } else {
          size_t r = s;
          if (r < limit && members[r].is("::"))
            ++r;
          if (r + 5 < limit && members[r].is("std") &&
              members[r + 1].is("::") &&
              (members[r + 2].is("strong_ordering") ||
               members[r + 2].is("weak_ordering") ||
               members[r + 2].is("partial_ordering")) &&
              members[r + 3].is("operator") && members[r + 4].is("<=>") &&
              members[r + 5].is("(")) {
            looks_eq = true;
            is_spaceship = true;
            ordering = members[r + 2].text;
            op_open = r + 5;
          }
        }
        if (looks_eq) {
          if (dup_spec)
            return {};
          const auto &cname = body[1].text;
          size_t p = op_open + 1;
          size_t close = p;
          while (close < limit && !members[close].is(")"))
            ++close;
          if (close >= limit)
            return {};
          auto parse_eq_param = [&](std::span<const Token> pt,
                                    bool &by_val) -> bool {
            if (pt.size() >= 3 && pt[0].is("const") && pt[1].is(cname) &&
                pt[2].is("&")) {
              by_val = false;
              return pt.size() == 3 ||
                     (pt.size() == 4 && pt[3].id() && !keyword(pt[3].text));
            }
            if (pt.size() >= 1 && pt[0].is(cname)) {
              by_val = true;
              return pt.size() == 1 ||
                     (pt.size() == 2 && pt[1].id() && !keyword(pt[1].text));
            }
            return false;
          };
          auto plist = members.subspan(p, close - p);
          bool by_value = false;
          if (!is_friend) {
            if (!parse_eq_param(plist, by_value) || by_value)
              return {};
          } else {
            auto comma = std::ranges::find(plist, ",", &Token::text);
            if (comma == plist.end())
              return {};
            bool bv1 = false, bv2 = false;
            auto p1 = plist.first(size_t(comma - plist.begin()));
            auto p2 = plist.subspan(size_t(comma - plist.begin()) + 1);
            if (!parse_eq_param(p1, bv1) || !parse_eq_param(p2, bv2) ||
                bv1 != bv2)
              return {};
            by_value = bv1;
          }
          size_t tail = close + 1;
          if (!is_friend) {
            if (tail >= limit || !members[tail].is("const"))
              return {};
            ++tail;
          }
          bool is_noexcept = false;
          PendingException condition;
          if (!condition.read(members.first(limit), tail, is_noexcept))
            return {};
          ValuePattern constraint_expr;
          if (tail < limit && members[tail].is("requires")) {
            if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                     false, visible))
              return {};
          }
          if (tail + 2 != limit || !members[tail].is("=") ||
              !members[tail + 1].is("default"))
            return {};
          PendingEquality pending{{members[0].loc,
                                   current_access,
                                   is_friend,
                                   by_value,
                                   is_noexcept,
                                   is_spaceship,
                                   std::move(ordering),
                                   {},
                                   std::move(constraint_expr)},
                                  condition};
          if (!pending.params.special(plist, cname))
            return {};
          pending_equalities.push_back(std::move(pending));
          members = members.subspan(limit + 1);
          continue;
        }
        if (is_friend)
          return {};
      }
    }
    if (members.size() >= 8 && members[0].is("template") &&
        members[1].is("<")) {
      Template inner_def;
      size_t s = 0;
      if (!Parser::parse_template_head(ctx, def, members, inner_def, s))
        return {};
      if (!supported_template_parameters(inner_def.params, true))
        return {};
      if (s >= members.size())
        return {};
      Template combined_def = def;
      combined_def.params.insert(combined_def.params.end(),
                                 inner_def.params.begin(),
                                 inner_def.params.end());
      for (size_t pi = 0; pi < inner_def.params.size(); ++pi) {
        auto &param = inner_def.params[pi];
        if (!param.has_default())
          continue;
        if (param.type) {
          auto dt =
              DependentType::parse(ctx, combined_def, param.fallback, 0,
                                   body[1].text, nullptr, false, &visible);
          if (!dt)
            return {};
          param.default_type = std::make_shared<DependentType>(std::move(*dt));
        } else {
          auto dv = DependentValue::parse(ctx, combined_def, param.fallback,
                                          ValueForm::Expression, visible);
          if (!dv)
            return {};
          param.default_value = std::move(dv);
        }
      }
      bool saw_static = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false;
      while (s < members.size() &&
             (members[s].is("static") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        bool &flag = members[s].is("static")      ? saw_static
                     : members[s].is("constexpr") ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag)
          return {};
        flag = true;
        ++s;
      }
      if (saw_constexpr && saw_consteval)
        return {};
      auto scan = s;
      while (scan < members.size() && !members[scan].is(";") &&
             !members[scan].is("=") && !members[scan].is("{") &&
             !members[scan].is("(")) {
        if (members[scan].is("decltype") && scan + 1 < members.size() &&
            members[scan + 1].is("(")) {
          int pd = 1;
          scan += 2;
          while (scan < members.size() && pd > 0) {
            if (members[scan].is("("))
              ++pd;
            else if (members[scan].is(")"))
              --pd;
            ++scan;
          }
          continue;
        }
        ++scan;
      }
      if (scan >= members.size() || !members[scan].is("(") || scan < s + 2)
        return {};
      auto &mname_tok = members[scan - 1];
      check_method_binding(combined_def, members.first(scan));
      if (!mname_tok.id() || keyword(mname_tok.text) ||
          mname_tok.text == body[1].text || mname_tok.text == "operator" ||
          std::ranges::find(combined_def.params, mname_tok.text,
                            &TemplateParam::name) != combined_def.params.end())
        return {};
      size_t open_p = scan;
      int pdepth = 0;
      size_t close_p = open_p;
      while (close_p < members.size()) {
        if (members[close_p].is("("))
          ++pdepth;
        else if (members[close_p].is(")")) {
          if (--pdepth == 0)
            break;
        }
        ++close_p;
      }
      if (close_p >= members.size() || pdepth != 0)
        return {};
      size_t tail = close_p + 1;
      bool is_const = false, is_noexcept = false;
      PendingException condition;
      K ref_qualifier = K::Void;
      if (!saw_static && tail < members.size() && members[tail].is("const")) {
        is_const = true;
        ++tail;
      }
      if (!saw_static && tail < members.size() &&
          (members[tail].is("&") || members[tail].is("&&"))) {
        ref_qualifier = members[tail].is("&&") ? K::RRef : K::Ref;
        ++tail;
      }
      if (!condition.read(members, tail, is_noexcept))
        return {};
      bool has_trailing_ret = false;
      size_t tr_start = 0, tr_end = 0;
      if (tail < members.size() && members[tail].is("->")) {
        if ((scan - 1) - s != 1 || !members[s].is("auto"))
          return {};
        if (!parse_trailing_ret(members, tail, tr_start, tr_end))
          return {};
        has_trailing_ret = true;
      }
      ValuePattern constraint_expr;
      if (!inner_def.constraint.empty()) {
        constraint_expr =
            DependentValue::parse(ctx, combined_def, inner_def.constraint,
                                  ValueForm::Expression, visible);
        if (!constraint_expr)
          return {};
      }
      if (tail < members.size() && members[tail].is("requires")) {
        ValuePattern extra;
        if (!parse_requires_expr(ctx, combined_def, members, tail, extra, false,
                                 visible))
          return {};
        if (constraint_expr) {
          auto both = std::make_shared<DependentValue>();
          both->loc = constraint_expr->loc;
          both->op = "&&";
          both->left = std::move(constraint_expr);
          both->right = std::move(extra);
          constraint_expr = std::move(both);
        } else {
          constraint_expr = std::move(extra);
        }
      }
      if (tail + 1 >= members.size() || !members[tail].is("{"))
        return {};
      int bdepth = 0;
      size_t close_b = tail;
      while (close_b < members.size()) {
        if (members[close_b].is("{"))
          ++bdepth;
        else if (members[close_b].is("}")) {
          if (--bdepth == 0)
            break;
        }
        ++close_b;
      }
      if (close_b >= members.size() || bdepth != 0)
        return {};
      auto ret_type_toks = has_trailing_ret
                               ? members.subspan(tr_start, tr_end - tr_start)
                               : members.subspan(s, (scan - 1) - s);
      DeducedType deduced_result = DeducedType::None;
      DependentType parsed_res;
      if (!has_trailing_ret && ret_type_toks.size() == 1 &&
          ret_type_toks[0].is("auto")) {
        deduced_result = DeducedType::Auto;
      } else if (!has_trailing_ret && ret_type_toks.size() == 4 &&
                 ret_type_toks[0].is("decltype") && ret_type_toks[1].is("(") &&
                 ret_type_toks[2].is("auto") && ret_type_toks[3].is(")")) {
        deduced_result = DeducedType::DecltypeAuto;
      } else {
        auto res_type =
            DependentType::parse(ctx, combined_def, ret_type_toks, 0,
                                 body[1].text, nullptr, false, &visible);
        if (!res_type)
          return {};
        parsed_res = std::move(*res_type);
      }
      PendingMemberTemplate pmt;
      pmt.mt.name = mname_tok.text;
      pmt.mt.loc = mname_tok.loc;
      pmt.mt.template_params = std::move(inner_def.params);
      pmt.mt.result = std::move(parsed_res);
      pmt.mt.deduced_result = deduced_result;
      pmt.mt.constraint_expr = std::move(constraint_expr);
      pmt.mt.access = current_access;
      pmt.mt.is_static = saw_static;
      pmt.mt.is_const = is_const;
      pmt.mt.is_constexpr = saw_constexpr;
      pmt.mt.is_consteval = saw_consteval;
      pmt.mt.is_noexcept = is_noexcept;
      pmt.mt.ref_qualifier = ref_qualifier;
      pmt.condition = condition;
      pmt.combined_def = std::move(combined_def);
      auto plist = members.subspan(open_p + 1, close_p - (open_p + 1));
      if (!pmt.params.parse(ctx, pmt.combined_def, plist, pmt.mt.params,
                            ParameterForm::MemberTemplate, body[1].text,
                            visible))
        return {};
      pmt.ret_tokens.assign(members.begin() + tail + 1,
                            members.begin() + close_b);
      local.insert(pmt.mt.name);
      pending_member_templates.push_back(std::move(pmt));
      size_t next_pos = close_b + 1;
      if (next_pos < members.size() && members[next_pos].is(";"))
        ++next_pos;
      members = members.subspan(next_pos);
      continue;
    }
    if (!members.empty() && !members[0].is("[") && !members[0].is("alignas") &&
        !members[0].is("mutable") && !members[0].is("using") &&
        !members[0].is("friend") && !members[0].is("virtual") &&
        !members[0].is("static")) {
      size_t s = 0;
      bool saw_explicit = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false, dup_spec = false;
      ValuePattern explicit_expr;
      while (s < members.size() &&
             (members[s].is("explicit") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        if (members[s].is("explicit")) {
          if (saw_explicit || explicit_expr) {
            dup_spec = true;
            break;
          }
          if (s + 1 < members.size() && members[s + 1].is("(")) {
            ++s;
            if (!parse_paren_value(ctx, def, members, s, explicit_expr,
                                   visible))
              return {};
            continue;
          }
          saw_explicit = true;
          ++s;
          continue;
        }
        bool &flag = members[s].is("constexpr")   ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag) {
          dup_spec = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) && !saw_explicit &&
          !explicit_expr && !saw_consteval && s + 5 < members.size() &&
          members[s].is("~") && members[s + 1].is(body[1].text) &&
          members[s + 2].is("(") && members[s + 3].is(")")) {
        size_t tail = s + 4;
        bool is_noexcept = false;
        PendingException condition;
        if (!condition.read(members, tail, is_noexcept))
          return {};
        ValuePattern constraint_expr;
        if (tail < members.size() && members[tail].is("requires")) {
          if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                   false, visible))
            return {};
        }
        if (tail < members.size() && members[tail].is("{")) {
          int bdepth = 0;
          size_t close_b = tail;
          while (close_b < members.size()) {
            if (members[close_b].is("{"))
              ++bdepth;
            else if (members[close_b].is("}")) {
              if (--bdepth == 0)
                break;
            }
            ++close_b;
          }
          if (close_b >= members.size() || bdepth != 0)
            return {};
          Tokens btoks(members.begin() + tail + 1, members.begin() + close_b);
          pending_dtors.push_back({SpecialDtor{members[s].loc,
                                               current_access,
                                               saw_constexpr,
                                               is_noexcept,
                                               false,
                                               false,
                                               {},
                                               {},
                                               std::move(constraint_expr),
                                               nullptr},
                                   std::move(btoks), condition});
          size_t next = close_b + 1;
          if (next < members.size() && members[next].is(";"))
            ++next;
          members = members.subspan(next);
          continue;
        }
        string del_reason;
        size_t del_next = 0;
        bool is_del = parse_delete_tail(tail, del_reason, del_next);
        if (!is_del &&
            (tail + 2 >= members.size() || !members[tail].is("=") ||
             !members[tail + 1].is("default") || !members[tail + 2].is(";")))
          return {};
        SpecialDtor sd{members[s].loc,
                       current_access,
                       saw_constexpr,
                       is_noexcept,
                       !is_del,
                       is_del,
                       std::move(del_reason),
                       {},
                       std::move(constraint_expr)};
        pending_dtors.push_back({std::move(sd), {}, condition});
        members = members.subspan(is_del ? del_next : tail + 3);
        continue;
      }
      if (!result->is_union && !dup_spec && !(saw_constexpr && saw_consteval) &&
          !saw_explicit && !explicit_expr && !saw_consteval &&
          s + 8 < members.size() && members[s].is(body[1].text) &&
          members[s + 1].is("&") && members[s + 2].is("operator") &&
          members[s + 3].is("=") && members[s + 4].is("(")) {
        const auto &cname = body[1].text;
        int pdepth = 0;
        size_t close_p = s + 4;
        while (close_p < members.size()) {
          if (members[close_p].is("("))
            ++pdepth;
          else if (members[close_p].is(")")) {
            if (--pdepth == 0)
              break;
          }
          ++close_p;
        }
        if (close_p >= members.size() || pdepth != 0)
          return {};
        auto plist = members.subspan(s + 5, close_p - (s + 5));
        bool is_move = false;
        if (plist.size() >= 3 && plist[0].is("const") && plist[1].is(cname) &&
            plist[2].is("&") &&
            (plist.size() == 3 ||
             (plist.size() == 4 && plist[3].id() && !keyword(plist[3].text)))) {
          is_move = false;
        } else if (plist.size() >= 2 && plist[0].is(cname) &&
                   plist[1].is("&&") &&
                   (plist.size() == 2 || (plist.size() == 3 && plist[2].id() &&
                                          !keyword(plist[2].text)))) {
          is_move = true;
        } else
          return {};
        size_t tail = close_p + 1;
        bool is_noexcept = false;
        PendingException condition;
        if (!condition.read(members, tail, is_noexcept))
          return {};
        ValuePattern constraint_expr;
        if (tail < members.size() && members[tail].is("requires")) {
          if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                   false, visible))
            return {};
        }
        string del_reason;
        size_t del_next = 0;
        bool is_del = parse_delete_tail(tail, del_reason, del_next);
        if (!is_del &&
            (tail + 2 >= members.size() || !members[tail].is("=") ||
             !members[tail + 1].is("default") || !members[tail + 2].is(";")))
          return {};
        SpecialAssign sa{members[s].loc,
                         current_access,
                         is_move,
                         saw_constexpr,
                         is_noexcept,
                         !is_del,
                         is_del,
                         std::move(del_reason),
                         {},
                         std::move(constraint_expr)};
        PendingAssignment pending{std::move(sa), condition};
        if (!pending.params.special(plist, cname))
          return {};
        pending_assignments.push_back(std::move(pending));
        members = members.subspan(is_del ? del_next : tail + 3);
        continue;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) &&
          s + 1 < members.size() && members[s].is(body[1].text) &&
          members[s + 1].is("(")) {
        const auto &cname = body[1].text;
        int pdepth = 0;
        size_t close_p = s + 1;
        while (close_p < members.size()) {
          if (members[close_p].is("("))
            ++pdepth;
          else if (members[close_p].is(")")) {
            if (--pdepth == 0)
              break;
          }
          ++close_p;
        }
        if (close_p >= members.size() || pdepth != 0)
          return {};
        auto plist = members.subspan(s + 2, close_p - (s + 2));
        size_t tail = close_p + 1;
        bool is_noexcept = false;
        PendingException condition;
        if (!condition.read(members, tail, is_noexcept))
          return {};
        ValuePattern constraint_expr;
        if (tail < members.size() && members[tail].is("requires")) {
          if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                   true, visible))
            return {};
        }
        string del_reason;
        size_t del_next = 0;
        bool is_del = parse_delete_tail(tail, del_reason, del_next);
        bool is_def =
            !is_del && tail + 2 < members.size() && members[tail].is("=") &&
            members[tail + 1].is("default") && members[tail + 2].is(";");
        if (is_del || is_def) {
          Ctor ctor;
          ctor.loc = members[s].loc;
          ctor.access = current_access;
          ctor.is_explicit = saw_explicit;
          ctor.is_constexpr = saw_constexpr;
          ctor.is_consteval = saw_consteval;
          ctor.is_noexcept = is_noexcept;
          ctor.explicit_expr = std::move(explicit_expr);
          ctor.constraint_expr = std::move(constraint_expr);
          ctor.is_defaulted = is_def;
          ctor.is_deleted = is_del;
          ctor.deletion_message = std::move(del_reason);
          if (plist.empty()) {
            ctor.is_copy = false;
            ctor.is_move = false;
          } else if (plist[0].is("const") && plist.size() >= 3 &&
                     plist[1].is(cname) && plist[2].is("&") &&
                     (plist.size() == 3 ||
                      (plist.size() == 4 && plist[3].id() &&
                       !keyword(plist[3].text)))) {
            ctor.is_copy = true;
          } else if (plist[0].is(cname) && plist.size() >= 2 &&
                     plist[1].is("&&") &&
                     (plist.size() == 2 ||
                      (plist.size() == 3 && plist[2].id() &&
                       !keyword(plist[2].text)))) {
            ctor.is_move = true;
          } else
            return {};
          PendingCtor pending;
          pending.ctor = std::move(ctor);
          pending.condition = condition;
          if (!pending.params.special(plist, cname))
            return {};
          pending_ctors.push_back(std::move(pending));
          members = members.subspan(is_del ? del_next : tail + 3);
          continue;
        }
        if (tail < members.size() &&
            (members[tail].is(":") || members[tail].is("{"))) {
          PendingCtor pc;
          pc.ctor.loc = members[s].loc;
          pc.ctor.access = current_access;
          pc.ctor.is_explicit = saw_explicit;
          pc.ctor.is_constexpr = saw_constexpr;
          pc.ctor.is_consteval = saw_consteval;
          pc.ctor.is_noexcept = is_noexcept;
          pc.ctor.explicit_expr = std::move(explicit_expr);
          pc.condition = condition;
          pc.ctor.constraint_expr = std::move(constraint_expr);
          if (!pc.params.parse(ctx, def, plist, pc.ctor.params,
                               ParameterForm::Ordinary, body[1].text, visible))
            return {};
          if (members[tail].is(":")) {
            ++tail;
            for (;;) {
              auto id_start = tail;
              int id_ang = 0;
              while (tail < members.size() &&
                     (id_ang > 0 ||
                      (!members[tail].is("(") && !members[tail].is("{") &&
                       !members[tail].is(";")))) {
                if (members[tail].is("<"))
                  ++id_ang;
                else if (members[tail].is(">") && id_ang > 0)
                  --id_ang;
                else if (members[tail].is(">>") && id_ang > 0)
                  id_ang = id_ang >= 2 ? id_ang - 2 : 0;
                ++tail;
              }
              if (tail == id_start || tail >= members.size() || id_ang != 0 ||
                  members[tail].is(";"))
                return {};
              auto name_toks = members.subspan(id_start, tail - id_start);
              string target;
              std::optional<size_t> base_index;
              bool delegating = false;
              bool has_angle = std::ranges::any_of(
                  name_toks, [](auto &t) { return t.is("<"); });
              if (has_angle) {
                auto parsed_base =
                    DependentType::parse(ctx, def, name_toks, 0, body[1].text);
                if (!parsed_base || !parsed_base->layers.empty() ||
                    parsed_base->cv != DependentType::Cv{} ||
                    !parsed_base->member_path.empty())
                  return {};
                if (parsed_base->self_type) {
                  delegating = true;
                } else {
                  for (size_t bi = 0; bi < result->bases.size(); ++bi) {
                    if (result->bases[bi].type.equivalent(ctx, *parsed_base)) {
                      base_index = bi;
                      break;
                    }
                  }
                  if (!base_index)
                    return {};
                }
              } else {
                bool qualified = false;
                size_t ni = 0;
                if (name_toks[ni].is("::")) {
                  qualified = true;
                  ++ni;
                }
                if (ni >= name_toks.size() || !name_toks[ni].id() ||
                    keyword(name_toks[ni].text))
                  return {};
                target = name_toks[ni++].text;
                while (ni + 1 < name_toks.size() && name_toks[ni].is("::") &&
                       name_toks[ni + 1].id() &&
                       !keyword(name_toks[ni + 1].text)) {
                  qualified = true;
                  target += "::" + name_toks[ni + 1].text;
                  ni += 2;
                }
                if (ni != name_toks.size())
                  return {};
                if (!qualified && target == body[1].text) {
                  delegating = true;
                } else {
                  for (size_t bi = 0; bi < result->bases.size(); ++bi) {
                    const auto &bt = result->bases[bi].type;
                    if (!qualified && bt.parameter &&
                        def.params[*bt.parameter].name == target) {
                      base_index = bi;
                      break;
                    }
                    if (bt.fixed) {
                      const auto &fname = bt.fixed->name;
                      if ((!qualified && unqualified(fname) == target) ||
                          (qualified && (fname == target ||
                                         fname.ends_with("::" + target)))) {
                        base_index = bi;
                        break;
                      }
                    }
                  }
                  if (!base_index && qualified)
                    return {};
                }
              }
              auto open_tok = members[tail].text;
              auto close_tok = open_tok == "(" ? ")" : "}";
              int d = 0;
              size_t close_init = tail;
              while (close_init < members.size()) {
                if (members[close_init].is(open_tok))
                  ++d;
                else if (members[close_init].is(close_tok)) {
                  if (--d == 0)
                    break;
                }
                ++close_init;
              }
              if (close_init >= members.size() || d != 0)
                return {};
              PendingCtorInit pci;
              pci.target = (base_index || delegating) ? string{} : target;
              pci.base_index = base_index;
              pci.delegating = delegating;
              pci.loc = name_toks.front().loc;
              auto arg_span =
                  members.subspan(tail + 1, close_init - (tail + 1));
              if (open_tok == "{") {
                // Keep the whole list, including an empty list. Splitting it
                // into arguments loses designators and narrowing checks.
                pci.braced = true;
                pci.arg_tokens.emplace_back(members.begin() + tail,
                                            members.begin() + close_init + 1);
              } else {
                pci.arg_tokens =
                    split_arguments(Tokens(arg_span.begin(), arg_span.end()));
                if (std::ranges::any_of(pci.arg_tokens, &Tokens::empty))
                  return {};
              }
              pc.inits.push_back(std::move(pci));
              tail = close_init + 1;
              if (tail < members.size() && members[tail].is(",")) {
                ++tail;
                continue;
              }
              break;
            }
          }
          if (tail >= members.size() || !members[tail].is("{"))
            return {};
          int bd = 0;
          size_t close_b = tail;
          while (close_b < members.size()) {
            if (members[close_b].is("{"))
              ++bd;
            else if (members[close_b].is("}")) {
              if (--bd == 0)
                break;
            }
            ++close_b;
          }
          if (close_b >= members.size() || bd != 0)
            return {};
          if (close_b > tail + 1)
            pc.body_tokens.assign(members.begin() + tail + 1,
                                  members.begin() + close_b);
          pending_ctors.push_back(std::move(pc));
          size_t next_pos = close_b + 1;
          if (next_pos < members.size() && members[next_pos].is(";"))
            ++next_pos;
          members = members.subspan(next_pos);
          continue;
        }
        return {};
      }
      if (saw_explicit && !(s < members.size() && members[s].is("operator")))
        return {};
    }
    if (!members.empty() && !members[0].is("[") && !members[0].is("alignas") &&
        !members[0].is("mutable") && !members[0].is("using") &&
        !members[0].is("friend") && !members[0].is("virtual") &&
        !members[0].is("static")) {
      size_t s = 0;
      bool saw_explicit = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false, dup_spec = false;
      ValuePattern explicit_expr;
      while (s < members.size() &&
             (members[s].is("explicit") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        if (members[s].is("explicit")) {
          if (saw_explicit || explicit_expr) {
            dup_spec = true;
            break;
          }
          if (s + 1 < members.size() && members[s + 1].is("(")) {
            ++s;
            if (!parse_paren_value(ctx, def, members, s, explicit_expr,
                                   visible))
              return {};
            continue;
          }
          saw_explicit = true;
          ++s;
          continue;
        }
        bool &flag = members[s].is("constexpr")   ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag) {
          dup_spec = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) &&
          s + 3 < members.size() && members[s].is("operator")) {
        size_t type_end = s + 1;
        while (type_end < members.size() && !members[type_end].is("(") &&
               !members[type_end].is(";") && !members[type_end].is("{"))
          ++type_end;
        if (type_end > s + 1 && type_end + 1 < members.size() &&
            members[type_end].is("(") && members[type_end + 1].is(")")) {
          auto target_toks = members.subspan(s + 1, type_end - (s + 1));
          auto target_type = DependentType::parse(ctx, def, target_toks, 0, {},
                                                  nullptr, false, &visible);
          if (!target_type ||
              (target_type->fixed && target_type->fixed->k == K::Void &&
               target_type->layers.empty()) ||
              std::ranges::any_of(target_type->layers, [](auto &l) {
                return l.kind == K::Ref || l.kind == K::RRef;
              }))
            return {};
          size_t tail = type_end + 2;
          bool is_const = false, is_noexcept = false;
          PendingException condition;
          K ref_qualifier = K::Void;
          if (tail < members.size() && members[tail].is("const")) {
            is_const = true;
            ++tail;
          }
          if (tail < members.size() &&
              (members[tail].is("&") || members[tail].is("&&"))) {
            ref_qualifier = members[tail].is("&&") ? K::RRef : K::Ref;
            ++tail;
          }
          if (!condition.read(members, tail, is_noexcept))
            return {};
          ValuePattern constraint_expr;
          if (tail < members.size() && members[tail].is("requires")) {
            if (!parse_requires_expr(ctx, def, members, tail, constraint_expr,
                                     false, visible))
              return {};
          }
          if (tail + 3 < members.size() && members[tail].is("{")) {
            int bdepth = 0;
            size_t close_b = tail;
            while (close_b < members.size()) {
              if (members[close_b].is("{"))
                ++bdepth;
              else if (members[close_b].is("}")) {
                if (--bdepth == 0)
                  break;
              }
              ++close_b;
            }
            if (close_b >= members.size() || bdepth != 0 || close_b < tail + 4)
              return {};
            PendingMethod pm;
            pm.method.name = "";
            pm.method.loc = members[s].loc;
            pm.method.result = std::move(*target_type);
            pm.method.access = current_access;
            pm.method.is_static = false;
            pm.method.is_const = is_const;
            pm.method.is_constexpr = saw_constexpr;
            pm.method.is_consteval = saw_consteval;
            pm.method.is_noexcept = is_noexcept;
            pm.method.is_conversion = true;
            pm.method.is_explicit = saw_explicit;
            pm.method.ref_qualifier = ref_qualifier;
            pm.method.explicit_expr = std::move(explicit_expr);
            pm.condition = condition;
            pm.method.constraint_expr = std::move(constraint_expr);
            pm.ret_tokens.assign(members.begin() + tail + 1,
                                 members.begin() + close_b);
            pending_methods.push_back(std::move(pm));
            size_t next_pos = close_b + 1;
            if (next_pos < members.size() && members[next_pos].is(";"))
              ++next_pos;
            members = members.subspan(next_pos);
            continue;
          }
          return {};
        }
      }
    }
    if (!members.empty() && !members[0].is("[") && !members[0].is("alignas") &&
        !members[0].is("mutable") && !members[0].is("using") &&
        !members[0].is("friend") && !members[0].is("virtual") &&
        !members[0].is("explicit")) {
      size_t s = 0;
      bool saw_static = false, saw_constexpr = false, saw_consteval = false,
           saw_inline = false, dup_spec = false;
      while (s < members.size() &&
             (members[s].is("static") || members[s].is("constexpr") ||
              members[s].is("consteval") || members[s].is("inline"))) {
        bool &flag = members[s].is("static")      ? saw_static
                     : members[s].is("constexpr") ? saw_constexpr
                     : members[s].is("consteval") ? saw_consteval
                                                  : saw_inline;
        if (flag) {
          dup_spec = true;
          break;
        }
        flag = true;
        ++s;
      }
      if (!dup_spec && !(saw_constexpr && saw_consteval) &&
          s < members.size()) {
        auto scan = s;
        while (scan < members.size() && !members[scan].is(";") &&
               !members[scan].is("=") && !members[scan].is("{") &&
               !members[scan].is("(")) {
          if (members[scan].is("decltype") && scan + 1 < members.size() &&
              members[scan + 1].is("(")) {
            int pd = 1;
            scan += 2;
            while (scan < members.size() && pd > 0) {
              if (members[scan].is("("))
                ++pd;
              else if (members[scan].is(")"))
                --pd;
              ++scan;
            }
            continue;
          }
          ++scan;
        }
        if (scan < members.size() && members[scan].is("(") && scan >= s + 2) {
          string mname;
          Loc mloc;
          size_t name_start = scan - 1;
          size_t open_p = scan;
          bool is_op = false;
          bool valid_name = false;
          auto supported_mem_op = [](string_view op) {
            return op == "+" || op == "-" || op == "*" || op == "/" ||
                   op == "%" || op == "^" || op == "&" || op == "|" ||
                   op == "~" || op == "!" || op == "<" || op == ">" ||
                   op == "<=" || op == ">=" || op == "==" || op == "!=" ||
                   op == "<<" || op == ">>" || op == "+=" || op == "-=" ||
                   op == "*=" || op == "/=" || op == "%=" || op == "&=" ||
                   op == "|=" || op == "^=" || op == "<<=" || op == ">>=" ||
                   op == "++" || op == "--" || op == "->" || op == "<=>";
          };
          if (scan + 2 < members.size() && members[scan - 1].is("operator") &&
              members[scan + 1].is(")") && members[scan + 2].is("(")) {
            mname = "operator()";
            mloc = members[scan - 1].loc;
            name_start = scan - 1;
            open_p = scan + 2;
            is_op = true;
            valid_name = !saw_static || ctx.opt.dialect.year >= 23;
          } else if (scan >= s + 4 && members[scan - 3].is("operator") &&
                     members[scan - 2].is("[") && members[scan - 1].is("]")) {
            mname = "operator[]";
            mloc = members[scan - 3].loc;
            name_start = scan - 3;
            open_p = scan;
            is_op = true;
            valid_name = !saw_static || ctx.opt.dialect.year >= 23;
          } else if (scan >= s + 3 && members[scan - 2].is("operator") &&
                     members[scan - 1].kind == Kind::Punct &&
                     supported_mem_op(members[scan - 1].text)) {
            mname = "operator" + members[scan - 1].text;
            mloc = members[scan - 2].loc;
            name_start = scan - 2;
            open_p = scan;
            is_op = true;
            valid_name = !saw_static;
          } else {
            auto &mname_tok = members[scan - 1];
            check_method_binding(def, members.first(scan));
            valid_name =
                mname_tok.id() && !keyword(mname_tok.text) &&
                mname_tok.text != body[1].text &&
                mname_tok.text != "operator" &&
                std::ranges::find(def.params, mname_tok.text,
                                  &TemplateParam::name) == def.params.end();
            mname = mname_tok.text;
            mloc = mname_tok.loc;
          }
          (void)is_op;
          if (valid_name) {
            int pdepth = 0;
            size_t close_p = open_p;
            while (close_p < members.size()) {
              if (members[close_p].is("("))
                ++pdepth;
              else if (members[close_p].is(")")) {
                if (--pdepth == 0)
                  break;
              }
              ++close_p;
            }
            if (close_p < members.size() && pdepth == 0) {
              size_t tail = close_p + 1;
              bool is_const = false, is_noexcept = false;
              PendingException condition;
              K ref_qualifier = K::Void;
              if (!saw_static && tail < members.size() &&
                  members[tail].is("const")) {
                is_const = true;
                ++tail;
              }
              if (!saw_static && tail < members.size() &&
                  (members[tail].is("&") || members[tail].is("&&"))) {
                ref_qualifier = members[tail].is("&&") ? K::RRef : K::Ref;
                ++tail;
              }
              if (!condition.read(members, tail, is_noexcept))
                return {};
              bool has_trailing_ret = false;
              size_t tr_start = 0, tr_end = 0;
              if (tail < members.size() && members[tail].is("->")) {
                if (name_start - s != 1 || !members[s].is("auto"))
                  return {};
                if (!parse_trailing_ret(members, tail, tr_start, tr_end))
                  return {};
                has_trailing_ret = true;
              }
              ValuePattern constraint_expr;
              if (tail < members.size() && members[tail].is("requires")) {
                if (!parse_requires_expr(ctx, def, members, tail,
                                         constraint_expr, false, visible))
                  return {};
              }
              string del_reason;
              size_t del_next = 0;
              if (tail < members.size() &&
                  parse_delete_tail(tail, del_reason, del_next)) {
                auto ret_type_toks =
                    has_trailing_ret
                        ? members.subspan(tr_start, tr_end - tr_start)
                        : members.subspan(s, name_start - s);
                auto res_type = DependentType::parse(ctx, def, ret_type_toks, 0,
                                                     body[1].text, nullptr,
                                                     false, &visible);
                if (!res_type)
                  return {};
                Method dm;
                dm.name = std::move(mname);
                dm.loc = mloc;
                dm.result = std::move(*res_type);
                dm.access = current_access;
                dm.is_static = saw_static;
                dm.is_const = is_const;
                dm.is_constexpr = saw_constexpr;
                dm.is_consteval = saw_consteval;
                dm.is_noexcept = is_noexcept;
                dm.is_deleted = true;
                dm.deletion_message = std::move(del_reason);
                dm.ref_qualifier = ref_qualifier;
                dm.constraint_expr = std::move(constraint_expr);
                auto plist =
                    members.subspan(open_p + 1, close_p - (open_p + 1));
                ParameterNames params;
                bool allow_obj = !saw_static && !is_const &&
                                 ref_qualifier == K::Void &&
                                 ctx.opt.dialect.year >= 23;
                auto form = allow_obj ? ParameterForm::ExplicitObject
                                      : ParameterForm::Ordinary;
                if (!params.parse(ctx, def, plist, dm.params, form,
                                  body[1].text, visible))
                  return {};
                local.insert(dm.name);
                pending_methods.push_back(
                    {std::move(dm), std::move(params), {}, condition});
                members = members.subspan(del_next);
                continue;
              }
              if (tail + 1 < members.size() && members[tail].is("{")) {
                int bdepth = 0;
                size_t close_b = tail;
                while (close_b < members.size()) {
                  if (members[close_b].is("{"))
                    ++bdepth;
                  else if (members[close_b].is("}")) {
                    if (--bdepth == 0)
                      break;
                  }
                  ++close_b;
                }
                if (close_b < members.size() && bdepth == 0 &&
                    close_b >= tail + 1) {
                  auto ret_type_toks =
                      has_trailing_ret
                          ? members.subspan(tr_start, tr_end - tr_start)
                          : members.subspan(s, name_start - s);
                  DeducedType deduced_result = DeducedType::None;
                  DependentType parsed_res;
                  if (!has_trailing_ret && ret_type_toks.size() == 1 &&
                      ret_type_toks[0].is("auto")) {
                    deduced_result = DeducedType::Auto;
                  } else if (!has_trailing_ret && ret_type_toks.size() == 4 &&
                             ret_type_toks[0].is("decltype") &&
                             ret_type_toks[1].is("(") &&
                             ret_type_toks[2].is("auto") &&
                             ret_type_toks[3].is(")")) {
                    deduced_result = DeducedType::DecltypeAuto;
                  } else {
                    auto res_type = DependentType::parse(
                        ctx, def, ret_type_toks, 0, body[1].text, nullptr,
                        false, &visible);
                    if (!res_type)
                      return {};
                    parsed_res = std::move(*res_type);
                  }
                  PendingMethod pm;
                  pm.method.name = std::move(mname);
                  pm.method.loc = mloc;
                  pm.method.result = std::move(parsed_res);
                  pm.method.deduced_result = deduced_result;
                  pm.method.access = current_access;
                  pm.method.is_static = saw_static;
                  pm.method.is_const = is_const;
                  pm.method.is_constexpr = saw_constexpr;
                  pm.method.is_consteval = saw_consteval;
                  pm.method.is_noexcept = is_noexcept;
                  pm.method.ref_qualifier = ref_qualifier;
                  pm.condition = condition;
                  pm.method.constraint_expr = std::move(constraint_expr);
                  auto plist =
                      members.subspan(open_p + 1, close_p - (open_p + 1));
                  bool allow_obj = !saw_static && !is_const &&
                                   ref_qualifier == K::Void &&
                                   ctx.opt.dialect.year >= 23;
                  auto form = allow_obj ? ParameterForm::ExplicitObject
                                        : ParameterForm::Ordinary;
                  if (!pm.params.parse(ctx, def, plist, pm.method.params, form,
                                       body[1].text, visible))
                    return {};
                  pm.ret_tokens.assign(members.begin() + tail + 1,
                                       members.begin() + close_b);
                  local.insert(pm.method.name);
                  pending_methods.push_back(std::move(pm));
                  size_t next_pos = close_b + 1;
                  if (next_pos < members.size() && members[next_pos].is(";"))
                    ++next_pos;
                  members = members.subspan(next_pos);
                  continue;
                }
              }
            }
          }
        }
      }
    }
    bool no_unique_address = false;
    ValuePattern align_expr;
    while (!members.empty()) {
      if (members.size() >= 5 && members[0].is("[") && members[1].is("[") &&
          members[2].is("no_unique_address") && members[3].is("]") &&
          members[4].is("]")) {
        if (no_unique_address)
          return {};
        no_unique_address = true;
        members = members.subspan(5);
        continue;
      }
      if (members.size() >= 4 && members[0].is("alignas") &&
          members[1].is("(")) {
        if (align_expr)
          return {};
        int depth = 1;
        size_t close = 2;
        while (close < members.size() && depth > 0) {
          if (members[close].is("("))
            ++depth;
          else if (members[close].is(")"))
            --depth;
          if (depth > 0)
            ++close;
        }
        if (depth != 0 || close == 2)
          return {};
        align_expr =
            DependentValue::parse(ctx, def, members.subspan(2, close - 2),
                                  ValueForm::Expression, visible);
        if (!align_expr)
          return {};
        members = members.subspan(close + 1);
        continue;
      }
      break;
    }
    if (members.empty())
      return {};
    bool mut = members.front().is("mutable");
    if (mut)
      members = members.subspan(1);
    auto end = data_end(members);
    if (end == members.end() || end - members.begin() < 2)
      return {};
    std::optional<DependentType> specifiers;
    for (auto part : split_argument_views(std::span(members.begin(), end))) {
      auto data = parse_data(
          ctx, def, part, DataKind::Field, body[1].text, &local, &specifiers,
          result->is_union ? static_data : visible_data, visible);
      if (!data || (data->bit_width && (align_expr || no_unique_address)))
        return {};
      if (result->is_union && data->value && ++initialized_fields > 1)
        return {};
      auto &name = data->name;
      auto delimiter = size_t(part.data() - members.data()) + part.size();
      local.insert(name.text);
      earlier_fields.push_back(name.text);
      visible_data.push_back(name.text);
      result->fields.push_back(
          {name.text, name.loc, mut, std::move(data->type), data->init_loc,
           std::move(data->value), current_access, no_unique_address,
           std::move(data->bit_width), align_expr,
           packed ? uint8_t{1} : members[delimiter].packing});
    }
    members = members.subspan(size_t(end - members.begin()) + 1);
  }
  auto method_fields = std::move(visible_data);
  vector<string> member_methods;
  vector<string> static_methods;
  for (auto &pm : pending_methods) {
    if (pm.method.is_deleted || pm.method.is_conversion ||
        pm.method.name.empty() || pm.method.name.starts_with("operator"))
      continue;
    if (std::ranges::find(member_methods, pm.method.name) ==
        member_methods.end())
      member_methods.push_back(pm.method.name);
    if (pm.method.is_static &&
        std::ranges::find(static_methods, pm.method.name) ==
            static_methods.end())
      static_methods.push_back(pm.method.name);
  }
  if (!result->bases.empty()) {
    vector<const Record *> queue;
    std::unordered_set<const Record *> visited;
    for (auto &b : result->bases) {
      if (b.type.fixed && b.type.fixed->object() &&
          b.type.fixed->record->complete &&
          visited.insert(b.type.fixed->record).second)
        queue.push_back(b.type.fixed->record);
    }
    for (size_t qi = 0; qi < queue.size(); ++qi) {
      const Record *rec = queue[qi];
      for (auto *f : rec->fields) {
        if (f->is_base) {
          if (f->type && f->type->object() && f->type->record->complete &&
              visited.insert(f->type->record).second)
            queue.push_back(f->type->record);
        } else if (!f->name.empty() &&
                   std::ranges::find(method_fields, f->name) ==
                       method_fields.end()) {
          method_fields.push_back(f->name);
        }
      }
      for (auto *m : rec->methods) {
        if (m->ctor || m->dtor || m->local || m->name.empty())
          continue;
        auto mname = string(unqualified(m->name));
        if (mname.empty() || mname.starts_with("operator"))
          continue;
        if (std::ranges::find(member_methods, mname) == member_methods.end())
          member_methods.push_back(mname);
        if (m->is_static &&
            std::ranges::find(static_methods, mname) == static_methods.end())
          static_methods.push_back(mname);
      }
    }
  }
  bool has_bases = !result->bases.empty();
  auto member_scope = [&](const ParameterNames &params,
                          bool object) -> ValueScope {
    return {.fields = object ? method_fields : static_data,
            .method_params = params.names,
            .methods = object ? member_methods : static_methods,
            .allow_this_fields = object && has_bases,
            .allow_this = object,
            .method_packs = params.packs,
            .aliases = result->aliases,
            .injected_name = body[1].text,
            .class_head = class_head,
            .static_members = static_data,
            .class_lookup = &lookup};
  };
  for (auto &pending : pending_equalities) {
    auto &eq = pending.eq;
    if (!pending.condition.bind(ctx, def,
                                member_scope(pending.params, !eq.is_friend),
                                eq.noexcept_expr))
      return {};
    result->defaulted_eqs.push_back(std::move(eq));
  }
  for (auto &pending : pending_assignments) {
    if (!pending.condition.bind(ctx, def, member_scope(pending.params, true),
                                pending.op.noexcept_expr))
      return {};
    result->assigns.push_back(std::move(pending.op));
  }
  for (auto &pc : pending_ctors) {
    auto names = member_scope(pc.params, true);
    if (!pc.params.bind_defaults(ctx, def, pc.ctor.params,
                                 member_scope(pc.params, false)) ||
        !pc.condition.bind(ctx, def, names, pc.ctor.noexcept_expr))
      return {};
    if (result->is_union && pc.inits.size() > 1)
      return {};
    FileSet seen_fields;
    vector<bool> seen_bases(result->bases.size(), false);
    for (auto &pci : pc.inits) {
      if (pci.delegating) {
        if (pc.inits.size() != 1)
          return {};
      } else if (pci.base_index) {
        if (seen_bases[*pci.base_index])
          return {};
        seen_bases[*pci.base_index] = true;
      } else {
        if (std::ranges::find(earlier_fields, pci.target) ==
                earlier_fields.end() ||
            !seen_fields.insert(pci.target).second)
          return {};
      }
      DependentCtorInit ci;
      ci.target = std::move(pci.target);
      ci.base_index = pci.base_index;
      ci.loc = pci.loc;
      ci.value_init = pci.arg_tokens.empty();
      ci.delegating = pci.delegating;
      for (auto &arg_toks : pci.arg_tokens) {
        auto parsed = DependentValue::parse(
            ctx, def, arg_toks,
            pci.braced ? ValueForm::DirectInit : ValueForm::CopyInit, names);
        if (!parsed)
          return {};
        ci.args.push_back(std::move(parsed));
      }
      pc.ctor.inits.push_back(std::move(ci));
    }
    if (!pc.body_tokens.empty()) {
      pc.ctor.body = DependentValue::parse_return_body(
          ctx, def, pc.body_tokens,
          {.names = names, .class_name = body[1].text, .allow_void = true});
      if (!pc.ctor.body)
        return {};
    }
    result->ctors.push_back(std::move(pc.ctor));
  }
  for (auto &pd : pending_dtors) {
    auto names = member_scope({}, true);
    if (!pd.condition.bind(ctx, def, names, pd.dtor.noexcept_expr))
      return {};
    if (!pd.dtor.is_deleted && !pd.dtor.is_defaulted) {
      pd.dtor.body = DependentValue::parse_return_body(
          ctx, def, pd.body_tokens,
          {.names = names, .class_name = body[1].text, .allow_void = true});
      if (!pd.dtor.body)
        return {};
    }
    result->dtors.push_back(std::move(pd.dtor));
  }
  auto parse_method = [&](auto &method, const Template &head,
                          const Tokens &tokens, const ParameterNames &params,
                          const PendingException &condition,
                          bool deleted = false) {
    bool object = !method.is_static &&
                  (method.params.empty() || !method.params[0].is_object_param);
    auto names = member_scope(params, object);
    if (!params.bind_defaults(ctx, head, method.params,
                              member_scope(params, false)) ||
        !condition.bind(ctx, head, names, method.noexcept_expr))
      return false;
    if (deleted)
      return true;
    bool deduced = method.deduced_result != DeducedType::None;
    bool is_void = !deduced && method.result.fixed &&
                   method.result.fixed->k == K::Void &&
                   method.result.layers.empty();
    method.return_expr = DependentValue::parse_return_body(
        ctx, head, tokens,
        {.names = names,
         .class_name = body[1].text,
         .returns_self =
             method.result.self_type && method.result.layers.empty(),
         .allow_void = is_void,
         .allow_deduced = deduced});
    return bool(method.return_expr);
  };
  for (auto &pm : pending_methods) {
    if (!parse_method(pm.method, def, pm.ret_tokens, pm.params, pm.condition,
                      pm.method.is_deleted))
      return {};
    result->methods.push_back(std::move(pm.method));
  }
  for (auto &pmt : pending_member_templates) {
    if (!parse_method(pmt.mt, pmt.combined_def, pmt.ret_tokens, pmt.params,
                      pmt.condition))
      return {};
    result->member_templates.push_back(std::move(pmt.mt));
  }
  return result;
}

std::shared_ptr<const DependentVariable>
DependentVariable::parse(Context &ctx, const Template &def) {
  auto body = std::span(def.body);
  if (!def.variable || def.is_concept || def.forward || def.owner ||
      def.params.empty() || body.size() < 5 || !body.back().is(";"))
    return {};
  if (!supported_template_parameters(def.params))
    return {};
  bool saw_constexpr = false, saw_inline = false;
  size_t s = 0;
  while (s < body.size() && (body[s].is("constexpr") || body[s].is("inline"))) {
    bool &flag = body[s].is("constexpr") ? saw_constexpr : saw_inline;
    if (flag)
      return {};
    flag = true;
    ++s;
  }
  if (!saw_constexpr || s >= body.size() - 1)
    return {};
  auto data = parse_data(ctx, def, body.subspan(s, body.size() - s - 1),
                         DataKind::Constant);
  if (!data || !data->name.is(unqualified(def.name)))
    return {};
  return std::make_shared<DependentVariable>(
      DependentVariable{data->name.loc, std::move(data->type),
                        std::move(data->value), saw_inline});
}

std::shared_ptr<const DependentFunction>
DependentFunction::parse(Context &ctx, const Template &def) {
  auto body = std::span(def.body);
  if (def.record || def.alias || def.variable || def.guide || def.constructor ||
      def.partial || def.owner || def.friend_class || def.params.empty() ||
      body.size() < 5)
    return {};
  if (!supported_template_parameters(def.params, true))
    return {};
  size_t s = 0;
  bool saw_constexpr = false, saw_consteval = false, saw_inline = false;
  while (s < body.size() && (body[s].is("constexpr") ||
                             body[s].is("consteval") || body[s].is("inline"))) {
    bool &flag = body[s].is("constexpr")   ? saw_constexpr
                 : body[s].is("consteval") ? saw_consteval
                                           : saw_inline;
    if (flag)
      return {};
    flag = true;
    ++s;
  }
  if ((saw_constexpr && saw_consteval) || s >= body.size())
    return {};
  size_t scan = s;
  while (scan < body.size() && !body[scan].is(";") && !body[scan].is("=") &&
         !body[scan].is("{") && !body[scan].is("(")) {
    if (body[scan].is("decltype") && scan + 1 < body.size() &&
        body[scan + 1].is("(")) {
      int pd = 1;
      scan += 2;
      while (scan < body.size() && pd > 0) {
        if (body[scan].is("("))
          ++pd;
        else if (body[scan].is(")"))
          --pd;
        ++scan;
      }
      continue;
    }
    ++scan;
  }
  if (scan >= body.size() || !body[scan].is("(") || scan < s + 2)
    return {};
  auto &fname_tok = body[scan - 1];
  if (!fname_tok.id() || !fname_tok.is(unqualified(def.name)) ||
      keyword(fname_tok.text))
    return {};
  int pdepth = 0;
  size_t close_p = scan;
  while (close_p < body.size()) {
    if (body[close_p].is("("))
      ++pdepth;
    else if (body[close_p].is(")")) {
      if (--pdepth == 0)
        break;
    }
    ++close_p;
  }
  if (close_p >= body.size() || pdepth != 0)
    return {};
  auto fn = std::make_shared<DependentFunction>();
  auto plist = body.subspan(scan + 1, close_p - (scan + 1));
  ParameterNames params;
  if (!params.parse(ctx, def, plist, fn->params, ParameterForm::FreeTemplate) ||
      !params.bind_defaults(ctx, def, fn->params, {}))
    return {};
  ValueScope names{.method_params = params.names, .method_packs = params.packs};
  size_t tail = close_p + 1;
  bool is_noexcept = false;
  ValuePattern noexcept_expr;
  if (tail < body.size() && body[tail].is("noexcept")) {
    ++tail;
    if (tail < body.size() && body[tail].is("(")) {
      if (!parse_paren_value(ctx, def, body, tail, noexcept_expr, names))
        return {};
    } else {
      is_noexcept = true;
    }
  }
  bool has_trailing_ret = false;
  size_t tr_start = 0, tr_end = 0;
  if (tail < body.size() && body[tail].is("->")) {
    if ((scan - 1) - s != 1 || !body[s].is("auto"))
      return {};
    if (!parse_trailing_ret(body, tail, tr_start, tr_end))
      return {};
    has_trailing_ret = true;
  }
  if (!def.trailing.empty()) {
    if (tail >= body.size() || !body[tail].is("requires"))
      return {};
    ++tail;
    int pd = 0, bd = 0, brd = 0;
    while (tail < body.size() && (pd || bd || brd ||
                                  (!body[tail].is("{") && !body[tail].is("=") &&
                                   !body[tail].is(";")))) {
      if (body[tail].is("("))
        ++pd;
      else if (body[tail].is(")") && pd > 0)
        --pd;
      else if (body[tail].is("["))
        ++bd;
      else if (body[tail].is("]") && bd > 0)
        --bd;
      else if (body[tail].is("{"))
        ++brd;
      else if (body[tail].is("}") && brd > 0)
        --brd;
      ++tail;
    }
    if (pd || bd || brd)
      return {};
  }
  bool declaration_only = tail + 1 == body.size() && body[tail].is(";");
  bool is_deleted = false;
  string deletion_message;
  size_t ret_start = 0, ret_end = 0;
  if (tail + 2 < body.size() && body[tail].is("=") &&
      body[tail + 1].is("delete")) {
    size_t k = tail + 2;
    if (k < body.size() && body[k].is("(")) {
      if (ctx.opt.dialect.year < 26)
        return {};
      ++k;
      if (k >= body.size() || body[k].kind != Kind::String)
        return {};
      while (k < body.size() && body[k].kind == Kind::String) {
        try {
          auto text = decode(body[k], ctx.opt.dialect);
          if (!text.suffix.empty() || !text.prefix.empty() ||
              text.numeric_escape)
            return {};
          deletion_message += text.bytes;
        } catch (const Error &) {
          return {};
        }
        ++k;
      }
      if (k >= body.size() || !body[k].is(")"))
        return {};
      ++k;
    }
    if (k + 1 != body.size() || !body[k].is(";"))
      return {};
    is_deleted = true;
  } else if (!declaration_only) {
    if (tail + 1 >= body.size() || !body[tail].is("{"))
      return {};
    int bdepth = 0;
    size_t close_b = tail;
    while (close_b < body.size()) {
      if (body[close_b].is("{"))
        ++bdepth;
      else if (body[close_b].is("}")) {
        if (--bdepth == 0)
          break;
      }
      ++close_b;
    }
    if (close_b >= body.size() || bdepth != 0 || close_b < tail + 1)
      return {};
    size_t after = close_b + 1;
    if (after < body.size() && body[after].is(";"))
      ++after;
    if (after != body.size())
      return {};
    ret_start = tail + 1;
    ret_end = close_b;
  }
  auto ret_type_toks = has_trailing_ret
                           ? body.subspan(tr_start, tr_end - tr_start)
                           : body.subspan(s, (scan - 1) - s);
  DeducedType deduced_result = DeducedType::None;
  DependentType parsed_res;
  if (!has_trailing_ret && ret_type_toks.size() == 1 &&
      ret_type_toks[0].is("auto")) {
    deduced_result = DeducedType::Auto;
  } else if (!has_trailing_ret && ret_type_toks.size() == 4 &&
             ret_type_toks[0].is("decltype") && ret_type_toks[1].is("(") &&
             ret_type_toks[2].is("auto") && ret_type_toks[3].is(")")) {
    deduced_result = DeducedType::DecltypeAuto;
  } else {
    auto res_type = DependentType::parse(ctx, def, ret_type_toks);
    if (!res_type)
      return {};
    parsed_res = std::move(*res_type);
  }
  fn->loc = fname_tok.loc;
  fn->result = std::move(parsed_res);
  fn->deduced_result = deduced_result;
  fn->is_constexpr = saw_constexpr;
  fn->is_consteval = saw_consteval;
  fn->is_inline = saw_inline;
  fn->is_noexcept = is_noexcept;
  fn->is_deleted = is_deleted;
  fn->deletion_message = std::move(deletion_message);
  fn->noexcept_expr = std::move(noexcept_expr);
  if (!def.trailing.empty()) {
    fn->trailing_constraint = DependentValue::parse(
        ctx, def, def.trailing, ValueForm::Expression, names);
    if (!fn->trailing_constraint)
      return {};
  }
  if (!is_deleted && !declaration_only) {
    auto ret_tokens = body.subspan(ret_start, ret_end - ret_start);
    bool is_deduced = fn->deduced_result != DeducedType::None;
    bool is_void = !is_deduced && fn->result.fixed &&
                   fn->result.fixed->k == K::Void && fn->result.layers.empty();
    fn->return_expr = DependentValue::parse_return_body(
        ctx, def, ret_tokens,
        {.names = names, .allow_void = is_void, .allow_deduced = is_deduced});
    if (!fn->return_expr)
      return {};
  }
  return fn;
}

namespace {
void emit_canonical_id(Tokens &out, const string &s, const Loc &l,
                       bool is_param = false) {
  Token tok{Kind::Id, s, l};
  tok.template_parameter = is_param;
  out.push_back(std::move(tok));
}

void emit_canonical_qualified(Tokens &out, const string &full, const Loc &l) {
  if (full.contains(' ')) {
    size_t pos = 0;
    while (pos < full.size()) {
      while (pos < full.size() && full[pos] == ' ')
        ++pos;
      if (pos >= full.size())
        break;
      size_t start = pos;
      while (pos < full.size() && full[pos] != ' ')
        ++pos;
      emit_canonical_id(out, full.substr(start, pos - start), l);
    }
    return;
  }
  if (full.contains("::"))
    out.push_back({Kind::Punct, "::", l});
  size_t pos = 0;
  while (pos < full.size()) {
    auto next = full.find("::", pos);
    if (next == string::npos) {
      emit_canonical_id(out, full.substr(pos), l);
      break;
    }
    if (next > pos)
      emit_canonical_id(out, full.substr(pos, next - pos), l);
    out.push_back({Kind::Punct, "::", l});
    pos = next + 2;
  }
}

// A declaration image stores the literal's type and bits. Project a
// spelling that recovers both when a template argument is parsed again.
void emit_canonical_number(Tokens &out, const DependentValue &v) {
  auto punct = [&](string text) {
    out.push_back({Kind::Punct, std::move(text), v.loc});
  };
  auto k = v.literal_kind;
  if (DependentValue::real_kind(k)) {
    // Keep all significand bits, including those of subnormals. The
    // compiler's long double currently has a binary64 value representation.
    bool small = k == K::Float || k == K::Float32;
    int fraction = small ? 23 : 52;
    int bias = small ? 127 : 1023;
    if (v.literal >> (small ? 31 : 63))
      punct("-");
    int exponent = int(v.literal >> fraction) & (2 * bias + 1);
    uint64_t leading = uint64_t(1) << fraction;
    uint64_t digits = v.literal & (leading - 1);
    if (exponent)
      digits |= leading;
    int power = (exponent ? exponent : 1) - bias - fraction;
    char buf[16];
    auto end = std::to_chars(buf, buf + sizeof(buf), digits, 16).ptr;
    string suffix = k == K::Float        ? "f"
                    : k == K::LongDouble ? "L"
                    : k == K::Float32    ? "f32"
                    : k == K::Float64    ? "f64"
                                         : "";
    out.push_back({Kind::Number,
                   "0x" + string(buf, end) + "p" + to_string(power) + suffix,
                   v.loc});
    return;
  }
  bool negative = DependentValue::signed_kind(k) && int64_t(v.literal) < 0;
  uint64_t magnitude = negative ? uint64_t(0) - v.literal : v.literal;
  string suffix = k == K::UInt     ? "U"
                  : k == K::Long   ? "L"
                  : k == K::ULong  ? "UL"
                  : k == K::LLong  ? "LL"
                  : k == K::ULLong ? "ULL"
                                   : "";
  if (v.is_character || (k != K::Int && suffix.empty()) ||
      (negative && magnitude >= (uint64_t(1) << 31))) {
    // An enum or narrow integral value has no matching integer suffix.
    // A cast also handles the magnitude of the most negative signed value.
    emit_canonical_id(out, "static_cast", v.loc);
    punct("<");
    emit_canonical_qualified(
        out,
        k == K::Enum ? v.enum_name : string(DependentValue::integral_name(k)),
        v.loc);
    punct(">");
    punct("(");
    out.push_back({Kind::Number, to_string(v.literal) + "ULL", v.loc});
    punct(")");
    return;
  }
  if (negative)
    punct("-");
  out.push_back({Kind::Number, to_string(magnitude) + suffix, v.loc});
}

void emit_canonical_value(Tokens &out, const Template &def,
                          const DependentValue &v) {
  auto emit_type = [&](const Template &scope,
                       const DependentValue::LocalType &rt, const Loc &l) {
    if (rt.is_const)
      emit_canonical_id(out, "const", l);
    if (!rt.member_path.empty())
      emit_canonical_id(out, "typename", l);
    if (rt.type_param)
      emit_canonical_id(out, scope.params[*rt.type_param].name, l, true);
    else
      emit_canonical_qualified(
          out, string(DependentValue::scalar_name(*rt.scalar_type)), l);
    for (const auto &m : rt.member_path) {
      out.push_back({Kind::Punct, "::", l});
      emit_canonical_id(out, m, l);
    }
    if (rt.ref_or_ptr == K::Ptr)
      out.push_back({Kind::Punct, "*", l});
    else if (rt.ref_or_ptr == K::Ref)
      out.push_back({Kind::Punct, "&", l});
    else if (rt.ref_or_ptr == K::RRef)
      out.push_back({Kind::Punct, "&&", l});
  };
  auto emit_value_template = [&](const DependentValue::ValueTemplateRef &ref,
                                 const Loc &l) {
    if (ref.parameter) {
      emit_canonical_id(out, def.params[*ref.parameter].name, l, true);
      return;
    }
    // The provider recorded a declaration, even when a class or member
    // parameter has the same spelling. Keep global lookup anchored.
    if (!ref.name.contains("::"))
      out.push_back({Kind::Punct, "::", l});
    emit_canonical_qualified(out, ref.name, l);
  };
  auto emit_pattern = [&](const DependentValue::TypePattern &pattern) {
    auto tokens = DependentValue::pattern_type(pattern).canonical_tokens(def);
    out.insert(out.end(), tokens.begin(), tokens.end());
  };
  auto emit_argument = [&](const DependentValue::TemplateOperand &a,
                           const Loc &l) {
    if (a.type)
      emit_type(def, *a.type, l);
    else if (a.pattern)
      emit_pattern(a.pattern);
    else if (!a.concept_ref.empty()) {
      emit_value_template(a.concept_ref, l);
    } else if (a.is_decltype) {
      emit_canonical_id(out, "decltype", l);
      out.push_back({Kind::Punct, "(", l});
      emit_canonical_value(out, def, *a.expression);
      out.push_back({Kind::Punct, ")", l});
    } else
      emit_canonical_value(out, def, *a.expression);
    if (!a.expansion.empty())
      out.push_back({Kind::Punct, "...", l});
  };
  if (v.lambda) {
    // Capture initializers refer to the enclosing template. The signature,
    // exception specification and body use a longer head that also includes
    // every explicit and invented parameter of the closure's call operator.
    auto &lambda = *v.lambda;
    auto punct = [&](const string &text) {
      out.push_back({Kind::Punct, text, v.loc});
    };
    punct("[");
    for (size_t i = 0; i < lambda.captures.size(); ++i) {
      if (i)
        punct(",");
      auto &capture = lambda.captures[i];
      if (capture.by_ref)
        punct("&");
      emit_canonical_id(out, capture.name, capture.loc);
      punct("=");
      emit_canonical_value(out, def, *v.call_args[i]);
    }
    if (lambda.captures_this) {
      if (!lambda.captures.empty())
        punct(",");
      if (lambda.copy_this)
        punct("*");
      emit_canonical_id(out, "this", v.loc);
    }
    punct("]");
    Template inner;
    inner.name = def.name;
    inner.params = def.params;
    if (!lambda.template_parameters.empty()) {
      punct("<");
      for (auto &name : lambda.template_parameters) {
        if (inner.params.size() > def.params.size())
          punct(",");
        inner.params.push_back({name});
        emit_canonical_id(out, "class", v.loc);
        emit_canonical_id(out, name, v.loc, true);
      }
      punct(">");
    }
    punct("(");
    for (size_t i = 0; i < lambda.parameters.size(); ++i) {
      if (i)
        punct(",");
      auto &p = lambda.parameters[i];
      emit_type(inner, p.type, p.loc);
      emit_canonical_id(out, "__cf_mp_" + to_string(i), p.loc);
    }
    punct(")");
    if (lambda.is_static)
      emit_canonical_id(out, "static", v.loc);
    if (lambda.is_mutable)
      emit_canonical_id(out, "mutable", v.loc);
    if (lambda.is_consteval)
      emit_canonical_id(out, "consteval", v.loc);
    if (lambda.is_noexcept) {
      emit_canonical_id(out, "noexcept", v.loc);
      if (v.right) {
        punct("(");
        emit_canonical_value(out, inner, *v.right);
        punct(")");
      }
    }
    if (lambda.result) {
      punct("->");
      emit_type(inner, *lambda.result, v.loc);
    } else if (lambda.deduced_result == DeducedType::DecltypeAuto) {
      punct("->");
      emit_canonical_id(out, "decltype", v.loc);
      punct("(");
      emit_canonical_id(out, "auto", v.loc);
      punct(")");
    }
    punct("{");
    emit_canonical_id(out, "return", v.loc);
    emit_canonical_value(out, inner, *v.left);
    punct(";");
    punct("}");
  } else if (v.op == "invoke" && v.left) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "(", v.loc});
    for (size_t i = 0; i < v.call_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      emit_canonical_value(out, def, *v.call_args[i]);
    }
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.is_init) {
    out.push_back({Kind::Punct, "{", v.loc});
    for (size_t i = 0; i < v.elements.size(); ++i) {
      const auto &clause = v.elements[i];
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      if (!clause.designator.empty()) {
        out.push_back({Kind::Punct, ".", clause.loc});
        emit_canonical_id(out, clause.designator, clause.loc);
        if (!clause.value->direct_init)
          out.push_back({Kind::Punct, "=", clause.loc});
      }
      emit_canonical_value(out, def, *clause.value);
    }
    out.push_back({Kind::Punct, "}", v.loc});
  } else if (v.parameter) {
    emit_canonical_id(out, def.params[*v.parameter].name, v.loc, true);
  } else if (v.method_param) {
    emit_canonical_id(out, "__cf_mp_" + to_string(*v.method_param), v.loc);
  } else if (!v.object_name.empty()) {
    // The image stores a path relative to the module. A global object
    // can be hidden by a template parameter or a class member when the
    // spelling is used again for constraint ordering.
    if (!v.object_name.contains("::"))
      out.push_back({Kind::Punct, "::", v.loc});
    emit_canonical_qualified(out, v.object_name, v.loc);
  } else if (v.op.empty() && !v.field_name.empty()) {
    emit_canonical_id(out, v.field_name, v.loc);
  } else if (v.op == "pack-expansion" && v.expansion && v.left) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "...", v.loc});
  } else if (v.op == "fold" && v.expansion && v.left) {
    out.push_back({Kind::Punct, "(", v.loc});
    if (v.right && !v.fold_right) {
      emit_canonical_value(out, def, *v.right);
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      out.push_back({Kind::Punct, "...", v.loc});
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      emit_canonical_value(out, def, *v.left);
    } else if (v.right && v.fold_right) {
      emit_canonical_value(out, def, *v.left);
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      out.push_back({Kind::Punct, "...", v.loc});
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      emit_canonical_value(out, def, *v.right);
    } else if (!v.fold_right) {
      out.push_back({Kind::Punct, "...", v.loc});
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      emit_canonical_value(out, def, *v.left);
    } else {
      emit_canonical_value(out, def, *v.left);
      out.push_back({Kind::Punct, v.fold_op, v.loc});
      out.push_back({Kind::Punct, "...", v.loc});
    }
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.pack_index_param && v.left) {
    if (v.pack_index_is_method)
      emit_canonical_id(out, "__cf_mp_" + to_string(*v.pack_index_param),
                        v.loc);
    else
      emit_canonical_id(out, def.params[*v.pack_index_param].name, v.loc, true);
    out.push_back({Kind::Punct, "...", v.loc});
    out.push_back({Kind::Punct, "[", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "]", v.loc});
  } else if (v.pack_size_method_param) {
    emit_canonical_id(out, "sizeof", v.loc);
    out.push_back({Kind::Punct, "...", v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_id(out, "__cf_mp_" + to_string(*v.pack_size_method_param),
                      v.loc);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.pack_size_param) {
    emit_canonical_id(out, "sizeof", v.loc);
    out.push_back({Kind::Punct, "...", v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_id(out, def.params[*v.pack_size_param].name, v.loc, true);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "requires") {
    emit_canonical_id(out, "requires", v.loc);
    if (!v.req_params.empty()) {
      out.push_back({Kind::Punct, "(", v.loc});
      for (size_t i = 0; i < v.req_params.size(); ++i) {
        if (i)
          out.push_back({Kind::Punct, ",", v.loc});
        auto &param = v.req_params[i];
        if (param.type_pattern)
          emit_pattern(param.type_pattern);
        else
          emit_type(def, param.type, param.loc);
        emit_canonical_id(out, param.name, param.loc);
      }
      out.push_back({Kind::Punct, ")", v.loc});
    }
    out.push_back({Kind::Punct, "{", v.loc});
    for (const auto &req : v.requirements) {
      if (req.kind == DependentValue::Requirement::Kind::Type) {
        bool qualified = req.type_pattern
                             ? !DependentValue::pattern_type(req.type_pattern)
                                    .member_path.empty()
                             : !req.type.member_path.empty();
        if (!qualified)
          emit_canonical_id(out, "typename", req.loc);
        if (req.type_pattern)
          emit_pattern(req.type_pattern);
        else
          emit_type(def, req.type, req.loc);
      } else if (req.kind == DependentValue::Requirement::Kind::Nested) {
        emit_canonical_id(out, "requires", req.loc);
        emit_canonical_value(out, def, *req.expr);
      } else if (req.kind == DependentValue::Requirement::Kind::Compound) {
        out.push_back({Kind::Punct, "{", req.loc});
        emit_canonical_value(out, def, *req.expr);
        out.push_back({Kind::Punct, "}", req.loc});
        if (req.is_noexcept)
          emit_canonical_id(out, "noexcept", req.loc);
        if (!req.return_concept.empty()) {
          out.push_back({Kind::Punct, "->", req.loc});
          emit_value_template(req.return_concept, req.loc);
          if (!req.return_concept_args.empty()) {
            out.push_back({Kind::Punct, "<", req.loc});
            for (size_t i = 0; i < req.return_concept_args.size(); ++i) {
              if (i)
                out.push_back({Kind::Punct, ",", req.loc});
              emit_argument(req.return_concept_args[i], req.loc);
            }
            out.push_back({Kind::Punct, ">", req.loc});
          }
        }
      } else {
        emit_canonical_value(out, def, *req.expr);
      }
      out.push_back({Kind::Punct, ";", req.loc});
    }
    out.push_back({Kind::Punct, "}", v.loc});
  } else if (v.op == "template-id" && !v.value_template.empty()) {
    emit_value_template(v.value_template, v.loc);
    out.push_back({Kind::Punct, "<", v.loc});
    for (size_t i = 0; i < v.value_arguments.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      emit_argument(v.value_arguments[i], v.loc);
    }
    out.push_back({Kind::Punct, ">", v.loc});
  } else if (v.is_destruction()) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, v.op == ".~" ? "." : "->", v.loc});
    auto emit_name = [&] {
      if (!v.type_query) {
        emit_canonical_id(out, def.params[*v.type_query_param].name, v.loc,
                          true);
        return;
      }
      // Only the terminal template-id can follow the tilde. Qualifiers
      // inside its argument list belong to those arguments.
      auto id =
          DependentValue::pattern_type(v.type_query).canonical_tokens(def);
      auto first = std::ranges::find(id, "<", &Token::text);
      if (first != id.begin())
        --first;
      out.insert(out.end(), first, id.end());
    };
    if (v.qualified_destroy) {
      emit_name();
      out.push_back({Kind::Punct, "::", v.loc});
    }
    out.push_back({Kind::Punct, "~", v.loc});
    emit_name();
    out.push_back({Kind::Punct, "(", v.loc});
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "::" && (v.type_query_param || v.type_query) &&
             !v.field_name.empty()) {
    if (v.type_query)
      emit_pattern(v.type_query);
    else
      emit_canonical_id(out, def.params[*v.type_query_param].name, v.loc, true);
    out.push_back({Kind::Punct, "::", v.loc});
    emit_canonical_id(out, v.field_name, v.loc);
  } else if (((v.type_query_param || v.type_query) && v.op != "cast") ||
             ((v.op == "sizeof" || v.op == "alignof") && v.cast_kind)) {
    emit_canonical_id(out, v.op, v.loc);
    out.push_back({Kind::Punct, "(", v.loc});
    if (v.type_query)
      emit_pattern(v.type_query);
    else if (v.type_query_param)
      emit_canonical_id(out, def.params[*v.type_query_param].name, v.loc, true);
    else
      emit_canonical_qualified(
          out, string(DependentValue::scalar_name(*v.cast_kind)), v.loc);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "decay_copy" && v.left) {
    emit_canonical_id(out, "auto", v.loc);
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.op == "cast" && (v.functional_cast || v.left)) {
    // A single parenthesized operand has the equivalent C-style spelling,
    // including when a scalar alias expands into several specifiers.
    bool single = v.functional_cast && v.left && !v.left->is_init;
    if (single)
      out.push_back({Kind::Punct, "(", v.loc});
    else if (!v.functional_cast) {
      emit_canonical_id(out, "static_cast", v.loc);
      out.push_back({Kind::Punct, "<", v.loc});
    }
    if (v.type_query)
      emit_pattern(v.type_query);
    else if (v.cast_param)
      emit_canonical_id(out, def.params[*v.cast_param].name, v.loc, true);
    else if (v.cast_kind == K::Enum && v.enum_type)
      emit_canonical_qualified(out, v.enum_type->name, v.loc);
    else if (v.cast_kind == K::Void)
      emit_canonical_id(out, "void", v.loc);
    else if (v.cast_kind)
      emit_canonical_qualified(
          out, string(DependentValue::scalar_name(*v.cast_kind)), v.loc);
    if (single || !v.functional_cast)
      out.push_back({Kind::Punct, single ? ")" : ">", v.loc});
    if (v.left && v.left->is_init)
      emit_canonical_value(out, def, *v.left);
    else {
      out.push_back({Kind::Punct, "(", v.loc});
      if (v.left)
        emit_canonical_value(out, def, *v.left);
      else
        for (size_t i = 0; i < v.call_args.size(); ++i) {
          if (i)
            out.push_back({Kind::Punct, ",", v.loc});
          emit_canonical_value(out, def, *v.call_args[i]);
        }
      out.push_back({Kind::Punct, ")", v.loc});
    }
  } else if (!v.callee_name.empty() &&
             (!v.is_member_call || ((v.op == "." || v.op == "->") && v.left))) {
    if (v.is_member_call) {
      emit_canonical_value(out, def, *v.left);
      out.push_back({Kind::Punct, v.op, v.loc});
      if (v.callee_template_args)
        emit_canonical_id(out, "template", v.loc);
      emit_canonical_id(out, v.callee_name, v.loc);
    } else if (v.call_lookup != DependentValue::CallLookup::Qualified)
      emit_canonical_id(out, unqualified(v.callee_name), v.loc);
    else {
      if (!v.callee_name.contains("::"))
        out.push_back({Kind::Punct, "::", v.loc});
      emit_canonical_qualified(out, v.callee_name, v.loc);
    }
    if (v.callee_template_args) {
      const auto &args = *v.callee_template_args;
      out.push_back({Kind::Punct, "<", v.loc});
      for (size_t i = 0; i < args.size(); ++i) {
        if (i)
          out.push_back({Kind::Punct, ",", v.loc});
        emit_argument(args[i], v.loc);
      }
      out.push_back({Kind::Punct, ">", v.loc});
    }
    out.push_back({Kind::Punct, "(", v.loc});
    for (size_t i = 0; i < v.call_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", v.loc});
      emit_canonical_value(out, def, *v.call_args[i]);
    }
    out.push_back({Kind::Punct, ")", v.loc});
  } else if ((v.op == "." || v.op == "->") && v.left && !v.field_name.empty()) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, v.op, v.loc});
    emit_canonical_id(out, v.field_name, v.loc);
  } else if (v.op == "[]" && v.left && v.right) {
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "[", v.loc});
    emit_canonical_value(out, def, *v.right);
    out.push_back({Kind::Punct, "]", v.loc});
  } else if (v.op == "?:" && v.left && v.right && v.third) {
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, "?", v.loc});
    emit_canonical_value(out, def, *v.right);
    out.push_back({Kind::Punct, ":", v.loc});
    emit_canonical_value(out, def, *v.third);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.left && !v.right) {
    if (v.op == "sizeof-expr")
      emit_canonical_id(out, "sizeof", v.loc);
    else
      out.push_back({Kind::Punct, v.op, v.loc});
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.left && v.right) {
    out.push_back({Kind::Punct, "(", v.loc});
    emit_canonical_value(out, def, *v.left);
    out.push_back({Kind::Punct, v.op, v.loc});
    emit_canonical_value(out, def, *v.right);
    out.push_back({Kind::Punct, ")", v.loc});
  } else if (v.literal_kind == K::Bool) {
    emit_canonical_id(out, v.literal ? "true" : "false", v.loc);
  } else if (v.literal_kind == K::Null) {
    emit_canonical_id(out, "nullptr", v.loc);
  } else
    emit_canonical_number(out, v);
}

void emit_canonical_type_named(Tokens &out, const Template &def,
                               const DependentType &dt, string_view name,
                               const Loc &name_loc) {
  if (dt.cv.constant)
    emit_canonical_id(out, "const", dt.loc);
  if (dt.cv.vol)
    emit_canonical_id(out, "volatile", dt.loc);
  if (dt.cv.unaligned)
    emit_canonical_id(out, "__unaligned", dt.loc);
  if (!dt.member_path.empty())
    emit_canonical_id(out, "typename", dt.loc);
  if (dt.self_type) {
    emit_canonical_id(out, string(unqualified(def.name)), dt.loc);
  } else if (dt.ttp_param) {
    emit_canonical_id(out, def.params[*dt.ttp_param].name, dt.loc, true);
    out.push_back({Kind::Punct, "<", dt.loc});
    for (size_t i = 0; i < dt.ttp_args.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", dt.loc});
      if (auto *t = std::get_if<DependentType>(&dt.ttp_args[i]))
        emit_canonical_type_named(out, def, *t, {}, t->loc);
      else
        emit_canonical_value(out, def, *std::get<ValuePattern>(dt.ttp_args[i]));
      if (!dt.ttp_expansions[i].empty())
        out.push_back({Kind::Punct, "...", dt.loc});
    }
    out.push_back({Kind::Punct, ">", dt.loc});
  } else if (dt.decltype_expr) {
    emit_canonical_id(out, "decltype", dt.loc);
    out.push_back({Kind::Punct, "(", dt.loc});
    emit_canonical_value(out, def, *dt.decltype_expr);
    out.push_back({Kind::Punct, ")", dt.loc});
  } else if (dt.parameter && dt.pack_index) {
    emit_canonical_id(out, def.params[*dt.parameter].name, dt.loc, true);
    out.push_back({Kind::Punct, "...", dt.loc});
    out.push_back({Kind::Punct, "[", dt.loc});
    emit_canonical_value(out, def, *dt.pack_index);
    out.push_back({Kind::Punct, "]", dt.loc});
  } else if (dt.parameter) {
    emit_canonical_id(out, def.params[*dt.parameter].name, dt.loc, true);
  } else if (dt.fixed) {
    emit_canonical_qualified(out, dt.fixed->name, dt.loc);
  } else if (dt.nested) {
    emit_canonical_qualified(out, dt.nested->pattern->name, dt.loc);
    out.push_back({Kind::Punct, "<", dt.loc});
    for (size_t i = 0; i < dt.nested->arguments.size(); ++i) {
      if (i)
        out.push_back({Kind::Punct, ",", dt.loc});
      if (auto *t = std::get_if<DependentType>(&dt.nested->arguments[i]))
        emit_canonical_type_named(out, def, *t, {}, t->loc);
      else
        emit_canonical_value(out, def,
                             *std::get<ValuePattern>(dt.nested->arguments[i]));
      if (i < dt.nested->expansions.size() && !dt.nested->expansions[i].empty())
        out.push_back({Kind::Punct, "...", dt.loc});
    }
    out.push_back({Kind::Punct, ">", dt.loc});
  }
  for (const auto &mem : dt.member_path) {
    out.push_back({Kind::Punct, "::", dt.loc});
    emit_canonical_id(out, mem, dt.loc);
  }
  Tokens decl;
  if (!name.empty())
    emit_canonical_id(decl, string(name), name_loc);
  bool need_paren = false;
  for (size_t i = dt.layers.size(); i > 0; --i) {
    const auto &l = dt.layers[i - 1];
    if (l.kind == K::Array) {
      if (need_paren) {
        Tokens wrapped;
        wrapped.push_back({Kind::Punct, "(", l.loc});
        wrapped.insert(wrapped.end(), decl.begin(), decl.end());
        wrapped.push_back({Kind::Punct, ")", l.loc});
        decl = std::move(wrapped);
        need_paren = false;
      }
      decl.push_back({Kind::Punct, "[", l.loc});
      if (l.bound)
        emit_canonical_value(decl, def, *l.bound);
      decl.push_back({Kind::Punct, "]", l.loc});
    } else {
      Tokens prefix;
      if (l.kind == K::Ptr) {
        prefix.push_back({Kind::Punct, "*", l.loc});
        if (l.cv.constant)
          emit_canonical_id(prefix, "const", l.loc);
        if (l.cv.vol)
          emit_canonical_id(prefix, "volatile", l.loc);
        if (l.cv.unaligned)
          emit_canonical_id(prefix, "__unaligned", l.loc);
      } else if (l.kind == K::Ref)
        prefix.push_back({Kind::Punct, "&", l.loc});
      else if (l.kind == K::RRef)
        prefix.push_back({Kind::Punct, "&&", l.loc});
      prefix.insert(prefix.end(), decl.begin(), decl.end());
      decl = std::move(prefix);
      need_paren = true;
    }
  }
  out.insert(out.end(), decl.begin(), decl.end());
}

void emit_canonical_type(Tokens &out, const Template &def,
                         const DependentType &dt) {
  emit_canonical_type_named(out, def, dt, {}, dt.loc);
}
} // namespace

Tokens DependentValue::canonical_tokens(const Template &def) const {
  Tokens out;
  emit_canonical_value(out, def, *this);
  return out;
}

bool DependentType::dependent(const Template &def) const {
  if (parameter || ttp_param || self_type || deduced())
    return true;
  if (fixed &&
      std::ranges::none_of(layers, [](auto &l) { return bool(l.bound); }))
    return false;
  // Test the pattern, before substitution erases the distinction between
  // an argument such as Box<Box<int>> and Box<Box<T>> for T = int.
  return std::ranges::any_of(canonical_tokens(def),
                             &Token::dependent_component);
}

Tokens DependentType::canonical_tokens(const Template &def) const {
  Tokens out;
  emit_canonical_type(out, def, *this);
  return out;
}

Tokens DependentFunction::canonical_signature(const Template &def) const {
  Tokens out;
  if (is_static)
    emit_canonical_id(out, "static", loc);
  if (is_constexpr)
    emit_canonical_id(out, "constexpr", loc);
  if (is_consteval)
    emit_canonical_id(out, "consteval", loc);
  if (is_inline)
    emit_canonical_id(out, "inline", loc);
  if (deduced_result == DeducedType::Auto) {
    emit_canonical_id(out, "auto", loc);
  } else if (deduced_result == DeducedType::DecltypeAuto) {
    emit_canonical_id(out, "decltype", loc);
    out.push_back({Kind::Punct, "(", loc});
    emit_canonical_id(out, "auto", loc);
    out.push_back({Kind::Punct, ")", loc});
  } else {
    emit_canonical_type(out, def, result);
  }
  emit_canonical_id(out, string(unqualified(def.name)), loc);
  out.push_back({Kind::Punct, "(", loc});
  for (size_t i = 0; i < params.size(); ++i) {
    if (i)
      out.push_back({Kind::Punct, ",", loc});
    if (!params[i].expansion.empty()) {
      emit_canonical_type_named(out, def, params[i].type, {}, params[i].loc);
      out.push_back({Kind::Punct, "...", params[i].loc});
      if (!params[i].name.empty())
        emit_canonical_id(out, params[i].name, params[i].loc);
    } else {
      emit_canonical_type_named(out, def, params[i].type, params[i].name,
                                params[i].loc);
    }
    if (params[i].default_value) {
      out.push_back({Kind::Punct, "=", params[i].default_value->loc});
      emit_canonical_value(out, def, *params[i].default_value);
    }
  }
  out.push_back({Kind::Punct, ")", loc});
  if (is_const)
    emit_canonical_id(out, "const", loc);
  if (ref_qualifier == K::Ref)
    out.push_back({Kind::Punct, "&", loc});
  else if (ref_qualifier == K::RRef)
    out.push_back({Kind::Punct, "&&", loc});
  if (noexcept_expr) {
    emit_canonical_id(out, "noexcept", loc);
    out.push_back({Kind::Punct, "(", loc});
    emit_canonical_value(out, def, *noexcept_expr);
    out.push_back({Kind::Punct, ")", loc});
  } else if (is_noexcept)
    emit_canonical_id(out, "noexcept", loc);
  if (trailing_constraint) {
    emit_canonical_id(out, "requires", trailing_constraint->loc);
    emit_canonical_value(out, def, *trailing_constraint);
  }
  out.push_back({Kind::Punct, ";", loc});
  return out;
}
} // namespace cf::front
