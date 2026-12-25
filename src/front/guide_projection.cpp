#include "front/guide.hpp"
#include "front/match.hpp"
#include <algorithm>
#include <ranges>

namespace cf::front {
// Preserve the locations of parameter names while argument substitution
// changes the number of tokens in their types.
void DeductionGuide::substitute(Tokens &tokens, const Map<Tokens> &replacements,
                                vector<size_t> *positions) {
  Tokens out;
  size_t pos = 0;
  for (size_t i = 0; i < tokens.size(); ++i) {
    auto &t = tokens[i];
    if (positions && pos < positions->size() && (*positions)[pos] == i)
      (*positions)[pos++] = out.size();
    auto it = replacements.find(t.text);
    if (!t.id() || it == replacements.end() ||
        (i && (tokens[i - 1].is("::") || tokens[i - 1].is(".") ||
               tokens[i - 1].is("->")))) {
      out.push_back(t);
      continue;
    }
    auto &value = it->second;
    if (out.size() + value.size() > 2000000)
      fail(t.loc, "deduction guide expansion limit exceeded", "E.template");
    if (i + 1 < tokens.size() && tokens[i + 1].is("...") &&
        (value.empty() || value.back().is("...") ||
         std::ranges::find(value, ",", &Token::text) != value.end())) {
      ++i;
      if (value.empty() && !out.empty() && out.back().is(","))
        out.pop_back();
    }
    out.insert(out.end(), value.begin(), value.end());
  }
  tokens = std::move(out);
}

namespace {
bool same_form(const Tokens &a, const Tokens &b) {
  return std::ranges::equal(a, b, {}, &Token::text, &Token::text);
}
// Deduce a parameter in a return type from a symbolic argument, before
// any initializer is available. Nested specializations and pointer
// layers can expose several independent template parameters.
bool infer(const Template &guide, const Tokens &form, const Tokens &arg,
           Map<Tokens> &values) {
  if (form.empty() || arg.empty())
    return false;
  if (form.size() == 1) {
    auto p = std::ranges::find(guide.params, form.front().text,
                               &TemplateParam::name);
    if (p == guide.params.end())
      return same_form(form, arg);
    auto [it, added] = values.emplace(p->name, arg);
    return added || same_form(it->second, arg);
  }
  if (form.size() == arg.size() && same_form(form, arg))
    return true;
  if (form.back().is("*") || form.back().is("&") || form.back().is("&&") ||
      form.back().is("const") || form.back().is("volatile"))
    return form.back().text == arg.back().text &&
           infer(guide, Tokens(form.begin(), form.end() - 1),
                 Tokens(arg.begin(), arg.end() - 1), values);
  if (form.front().is("const") || form.front().is("volatile"))
    return form.front().text == arg.front().text &&
           infer(guide, Tokens(form.begin() + 1, form.end()),
                 Tokens(arg.begin() + 1, arg.end()), values);
  auto left = std::ranges::find(form, "<", &Token::text);
  auto right = std::ranges::find(arg, "<", &Token::text);
  if (!form.back().is(">") || !arg.back().is(">") || left == form.end() ||
      right == arg.end() ||
      !same_form(Tokens(form.begin(), left), Tokens(arg.begin(), right)))
    return false;
  auto x = split_arguments(Tokens(left + 1, form.end() - 1));
  auto y = split_arguments(Tokens(right + 1, arg.end() - 1));
  bool trailing_pack =
      !x.empty() && !x.back().empty() && x.back().back().is("...");
  if (!trailing_pack) {
    if (x.size() != y.size())
      return false;
    for (size_t i = 0; i < x.size(); ++i)
      if (!infer(guide, x[i], y[i], values))
        return false;
    return true;
  }
  size_t fixed = x.size() - 1;
  if (y.size() < fixed)
    return false;
  for (size_t i = 0; i < fixed; ++i)
    if (!infer(guide, x[i], y[i], values))
      return false;
  Tokens elem_pattern(x.back().begin(), x.back().end() - 1);
  if (elem_pattern.empty())
    return false;
  Tokens pack_name;
  for (auto &t : elem_pattern)
    if (t.id()) {
      auto p = std::ranges::find(guide.params, t.text, &TemplateParam::name);
      if (p != guide.params.end() && p->pack) {
        pack_name = {t};
        break;
      }
    }
  if (pack_name.empty())
    return false;
  Tokens pack_elements;
  for (size_t j = fixed; j < y.size(); ++j) {
    Map<Tokens> elem_values;
    if (!infer(guide, elem_pattern, y[j], elem_values))
      return false;
    auto it = elem_values.find(pack_name.front().text);
    if (it == elem_values.end())
      return false;
    if (!pack_elements.empty())
      pack_elements.push_back({Kind::Punct, ",", y[j].front().loc});
    pack_elements.insert(pack_elements.end(), it->second.begin(),
                         it->second.end());
  }
  auto [it, added] = values.emplace(pack_name.front().text, pack_elements);
  return added || same_form(it->second, pack_elements);
}
} // namespace

void DeductionGuide::transform(Parser &use, const Template &target,
                               const Loc &loc) {
  // [over.match.class.deduct] A constructor's implicit return type
  // must undergo exactly the same substitution as an explicit guide.
  if (!pattern.guide && !pattern.constructor) {
    pattern.body.push_back({Kind::Punct, "->", loc});
    pattern.body.insert(pattern.body.end(), injected.begin(), injected.end());
    pattern.body.push_back({Kind::Punct, ";", loc});
  }
  if (pattern.params.empty())
    return;
  Parser signature(use.ctx, pattern.body);
  if (signature.take("explicit") && signature.is("("))
    signature.group("(", ")");
  signature.need(unqualified(source->name));
  signature.group("(", ")");
  signature.need("->");
  signature.need(unqualified(source->name));
  auto forms = signature.template_args();

  // Keep constructor parameters separate from parameters of the alias,
  // even if their original identifiers are identical.
  Map<Tokens> renamed;
  for (auto &p : target.params)
    renamed[p.name] = {{Kind::Id, "$A" + to_string(renamed.size()), loc}};
  // The argument of a base template can also name a parameter of an
  // enclosing class, or a type from the alias declaration's namespace.
  // Retain the binding without hiding declarations in the source guide.
  Parser lexical(use.ctx, {});
  lexical.scopes = target.environment;
  lexical.ns = target.scope;
  lexical.owner = target.owner;
  Scope captured;
  for (auto &a : projection)
    for (size_t i = 0; i < a.size(); ++i) {
      auto &t = a[i];
      if (!t.id() || renamed.contains(t.text) || keyword(t.text) ||
          (i && (a[i - 1].is("::") || a[i - 1].is("."))) ||
          (i + 1 < a.size() && (a[i + 1].is("<") || a[i + 1].is("::"))))
        continue;
      string id = "$G" + to_string(renamed.size());
      if (auto value = lexical.lookup(t.text))
        captured.vars[id] = value;
      else if (auto type = lexical.lookup_type(t.text))
        captured.names[id] = type;
      else
        continue;
      renamed[t.text] = {{Kind::Id, id, t.loc}};
    }
  if (!captured.names.empty() || !captured.vars.empty())
    pattern.environment.push_back(std::move(captured));

  auto actual = projection;
  for (auto &a : actual)
    substitute(a, renamed);
  // An omitted class argument participates with its default, so that
  // a fixed parameter accepts conversions during overload resolution.
  Map<Tokens> previous;
  for (size_t i = 0; i < source->params.size(); ++i) {
    auto &p = source->params[i];
    if (p.pack)
      break;
    if (i == actual.size()) {
      if (p.fallback.empty())
        break;
      auto value = p.fallback;
      substitute(value, previous);
      actual.push_back(std::move(value));
    }
    previous[p.name] = actual[i];
  }
  Map<Tokens> values;
  for (size_t i = 0; i < forms.size(); ++i) {
    auto &f = forms[i];
    if (!f.empty() && f.back().is("...")) {
      Tokens elem_pattern(f.begin(), f.end() - 1);
      if (elem_pattern.size() == 1) {
        auto p = std::ranges::find(pattern.params, elem_pattern.front().text,
                                   &TemplateParam::name);
        if (p != pattern.params.end() && p->pack) {
          Tokens pack;
          for (size_t j = i; j < actual.size(); ++j) {
            if (!pack.empty())
              pack.push_back({Kind::Punct, ",", loc});
            pack.insert(pack.end(), actual[j].begin(), actual[j].end());
          }
          values[elem_pattern.front().text] = std::move(pack);
          break;
        }
      } else {
        string pack_name;
        for (auto &t : elem_pattern)
          if (t.id()) {
            auto p =
                std::ranges::find(pattern.params, t.text, &TemplateParam::name);
            if (p != pattern.params.end() && p->pack) {
              pack_name = t.text;
              break;
            }
          }
        if (!pack_name.empty()) {
          Tokens pack;
          bool ok = true;
          for (size_t j = i; j < actual.size(); ++j) {
            Map<Tokens> elem_values;
            if (!infer(pattern, elem_pattern, actual[j], elem_values)) {
              ok = false;
              break;
            }
            auto it = elem_values.find(pack_name);
            if (it == elem_values.end()) {
              ok = false;
              break;
            }
            if (!pack.empty())
              pack.push_back({Kind::Punct, ",", loc});
            pack.insert(pack.end(), it->second.begin(), it->second.end());
          }
          if (ok) {
            values[pack_name] = std::move(pack);
            break;
          }
          values.clear();
          break;
        }
      }
    }
    if (i >= actual.size())
      break;
    if (!infer(pattern, f, actual[i], values)) {
      // Failed deduction retains the unmodified candidate. Its actual
      // return type still needs to match the projection after the call.
      values.clear();
      break;
    }
  }
  if (values.empty())
    return;

  std::unordered_set<string> used;
  auto remember = [&](const Tokens &tokens) {
    for (auto &t : tokens)
      if (t.id())
        used.insert(t.text);
  };
  for (auto &[name, value] : values)
    remember(value);
  vector<TemplateParam> params;
  for (auto &p : target.params | std::views::reverse) {
    auto name = renamed.at(p.name).front().text;
    if (!used.contains(name))
      continue;
    auto &added = params.emplace_back(p);
    added.name = name;
    added.class_parameter = !pattern.guide;
    // Projection changes parameter positions. Reuse the rewritten syntax.
    added.default_type.reset();
    substitute(added.fallback, renamed);
    substitute(added.declared, renamed);
    remember(added.fallback);
    remember(added.declared);
  }
  std::ranges::reverse(params);
  for (auto &p : pattern.params) {
    if (values.contains(p.name))
      continue;
    auto &added = params.emplace_back(p);
    added.default_type.reset();
    substitute(added.fallback, values);
    substitute(added.declared, values);
  }
  pattern.params = std::move(params);
  substitute(pattern.body, values, &parameter_names);
  substitute(pattern.constraint, values);
  substitute(pattern.trailing, values);
  substitute(head, values);
  substitute(injected, values);
  for (auto &member : members)
    substitute(member.spelling, values);
}

string DeductionGuide::result(Parser &bound, const Template &target,
                              const Loc &loc) const {
  // Substitute the return type in the immediate context. Delay class
  // completion until overload resolution has selected one candidate.
  bound.need("->");
  bound.need(unqualified(source->name));
  auto arguments = bound.template_args();
  if (bound.is("requires"))
    bound.requires_clause();
  bound.need(";");
  Parser result(bound.ctx, {});
  result.template_depth = bound.template_depth;
  result.scopes = bound.scopes;
  result.ns = source->scope;
  result.push();
  auto key = result.bind(*source, std::move(arguments), {}, loc, bound);
  if (key.empty())
    return {};
  if (source == &target) {
    bound.scopes.back() = std::move(result.scopes.back());
    return key;
  }

  // Reverse deduction is a partial specialization match. It rejects
  // unbound parameters and disagreements with fixed template arguments.
  auto actual = template_instance(*source, result.scopes.back());
  Template partial = target;
  partial.partial = true;
  TemplateMatch match{bound, partial};
  Scope binding;
  if (!match.template_id(projection, actual) ||
      !match.bind_partial(binding, loc))
    return {};

  vector<Tokens> deduced;
  for (auto &param : target.params) {
    if (param.pack) {
      for (auto &n : binding.packs.at(param.name).names)
        deduced.push_back({{Kind::Id, n, loc}});
    } else
      deduced.push_back({{Kind::Id, param.name, loc}});
  }
  result.scopes = target.environment;
  result.ns = target.scope;
  result.owner = target.owner;
  result.push();
  bound.scopes.back() = std::move(binding);
  key = result.bind(target, std::move(deduced), {}, loc, bound);
  bound.scopes.back() = std::move(result.scopes.back());
  if (target.alias && !key.empty()) {
    // An intervening alias may impose its own constraints. Form the
    // alias in the immediate context, leaving the class body pending.
    Parser alias(bound.ctx, target.body);
    alias.scopes.back() = bound.scopes.back();
    alias.template_depth = bound.template_depth;
    if (std::ranges::any_of(target.params, &TemplateParam::pack))
      alias.expand_packs();
    alias.instantiate_class(target, key, loc);
  }
  return key;
}
} // namespace cf::front
