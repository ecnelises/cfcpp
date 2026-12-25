#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// [temp.alias] The type-id of an alias, not the alias name, supplies
// the pattern. Preserve the enclosing function's still-dependent tokens.
// A forwarded pack may itself be a single unexpanded argument pack.
std::optional<Tokens> substitute_alias(const Context &ctx,
                                       const Template &alias,
                                       const vector<Tokens> &args) {
  size_t index = 0;
  Map<Tokens> replacements;
  string pack;
  for (auto &p : alias.params) {
    auto &part = replacements[p.name];
    if (p.pack) {
      pack = p.name;
      for (; index < args.size(); ++index) {
        if (!part.empty())
          part.push_back({Kind::Punct, ",", alias.loc});
        part.insert(part.end(), args[index].begin(), args[index].end());
      }
    } else if (index < args.size()) {
      part = args[index++];
    } else if (!p.fallback.empty()) {
      for (auto &token : p.fallback) {
        auto found = replacements.find(token.text);
        if (found == replacements.end())
          part.push_back(token);
        else if (found->first != p.name)
          part.insert(part.end(), found->second.begin(), found->second.end());
        else
          return {};
      }
    } else
      return {};
  }
  if (index != args.size())
    return {};
  auto it = std::ranges::find(alias.body, "=", &Token::text);
  if (it == alias.body.end())
    return {};
  Tokens type;
  for (++it; it != alias.body.end() && !it->is(";"); ++it) {
    auto value = replacements.find(it->text);
    if (!it->id() || value == replacements.end()) {
      auto &token = type.emplace_back(*it);
      // Non-dependent names in the type-id belong to the alias's
      // defining scope, even for a specialization in another namespace.
      if (token.id() && !alias.scope.empty() && !(it - 1)->is("::") &&
          it + 1 != alias.body.end() && !(it + 1)->is("::")) {
        auto qualified = alias.scope + "::" + token.text;
        if (ctx.names.contains(qualified) ||
            ((it + 1)->is("<") && ctx.generic.contains(qualified)))
          token.text = "::" + qualified;
      }
      continue;
    }
    if (it->text == pack) {
      // More involved pack transformations require deduction against
      // the expansion pattern itself.
      if (it + 1 == alias.body.end() || !(it + 1)->is("..."))
        return {};
      ++it;
      if (value->second.empty() && !type.empty() && type.back().is(","))
        type.pop_back();
    }
    if (type.size() + value->second.size() > 2000000)
      fail(it->loc, "alias expansion token limit exceeded", "E.template");
    type.insert(type.end(), value->second.begin(), value->second.end());
  }
  return type;
}
} // namespace

const Template *TemplateMatch::expand_alias(Tokens &form,
                                            PendingArgument *written) const {
  const Template *context = &def;
  for (unsigned depth = 0; depth < 96; ++depth) {
    size_t start = 0;
    while (start < form.size() &&
           (form[start].is("const") || form[start].is("volatile") ||
            form[start].is("typename")))
      ++start;
    size_t end = start;
    if (end < form.size() && form[end].is("::"))
      ++end;
    while (end < form.size() && form[end].id()) {
      if (parameter(form[end]))
        return nullptr;
      ++end;
      if (end == form.size() || !form[end].is("::"))
        break;
      ++end;
    }
    if (end == form.size() || !form[end].is("<") || end == start)
      return nullptr;
    Parser p(parser.ctx, Tokens(form.begin() + end, form.end()));
    p.ns = context->scope;
    p.owner = context->owner;
    p.scopes = context->environment;
    // Resolve the primary in the declaration that supplied the
    // template-id, including after following a chain of aliases.
    string name;
    for (size_t i = start; i < end; ++i) {
      if (form[i].is("::") && i > start) {
        if (auto scope = p.namespace_target(name))
          name = "::" + *scope;
      }
      name += form[i].text;
    }
    const Template *alias = nullptr;
    for (auto &path : p.paths(name, true)) {
      auto found = parser.ctx.generic.find(path);
      if (found == parser.ctx.generic.end())
        continue;
      for (auto candidate : found->second) {
        if (candidate->record && !candidate->partial)
          return candidate;
        if (candidate->alias)
          alias = candidate;
      }
      break;
    }
    if (!alias)
      return nullptr;
    auto args = p.template_args();
    if (p.is("::"))
      return nullptr;
    auto type = substitute_alias(parser.ctx, *alias, args);
    if (!type || type->empty())
      return nullptr;
    // Preserve the original cv-qualifiers, references and declarator.
    type->insert(type->begin(), form.begin(), form.begin() + start);
    type->insert(type->end(), p.tokens.begin() + p.pos, p.tokens.end());
    if (written && !depth) {
      if (start == 0 && p.done())
        written->alias = DependentAlias::bind(parser.ty, def, *alias,
                                              form[end - 1].loc, args);
      written->pattern = std::move(form);
    }
    form = std::move(*type);
    context = alias;
  }
  fail(form.front().loc, "alias expansion depth exceeded", "E.template");
}
} // namespace cf::front
