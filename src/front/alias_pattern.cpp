#include "front/match.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// The matcher consumes declarator shapes. A type-only alias can supply
// its shape from the bound tree even if no declaration tokens survived
// the module boundary. Leave dependent arguments in the caller's scope.
std::optional<Tokens> projected(Context &ctx, const Template &alias,
                                const vector<Tokens> &args) {
  auto pattern = alias.alias_type->projection(ctx, alias, args.size());
  if (!pattern || pattern->nested ||
      std::ranges::any_of(pattern->layers,
                          [](auto &layer) { return layer.kind == K::Array; }))
    return {};
  Tokens result;
  if (pattern->parameter)
    result = args.at(*pattern->parameter);
  else if (auto fixed = pattern->fixed)
    result.push_back({Kind::Id,
                      fixed->object() ? "::" + fixed->name : fixed->name,
                      pattern->loc});
  else
    return {};
  auto qualify = [&](DependentType::Cv cv, const Loc &loc) {
    if (!result.empty() && (result.back().is("&") || result.back().is("&&")))
      return;
    if (cv.constant)
      result.push_back({Kind::Id, "const", loc});
    if (cv.vol)
      result.push_back({Kind::Id, "volatile", loc});
  };
  qualify(pattern->cv, pattern->loc);
  for (auto &layer : pattern->layers) {
    if (layer.kind != K::Ptr && !result.empty() &&
        (result.back().is("&") || result.back().is("&&"))) {
      if (layer.kind == K::Ref)
        result.back().text = "&";
      continue;
    }
    auto op = layer.kind == K::Ptr ? "*" : layer.kind == K::Ref ? "&" : "&&";
    result.push_back({Kind::Punct, op, layer.loc});
    qualify(layer.cv, layer.loc);
  }
  return result;
}

// [temp.alias] The type-id of an alias, not the alias name, supplies
// the pattern. Preserve the enclosing function's still-dependent tokens.
// A forwarded pack may itself be a single unexpanded argument pack.
std::optional<Tokens> substitute_alias(Context &ctx, const Template &alias,
                                       const vector<Tokens> &args) {
  if (alias.alias_type)
    if (auto form = projected(ctx, alias, args))
      return form;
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

// Use the lexical context of the template-id for both pattern deduction
// and the alias nodes retained for substitution.
const Template *TemplateMatch::primary(Parser &scope,
                                       std::span<const Token> head) {
  string name;
  for (const auto &token : head) {
    if (token.is("::") && !name.empty())
      if (auto path = scope.namespace_target(name, token.loc))
        name = "::" + *path;
    name += token.text;
  }
  auto context = scope.semantic_context();
  for (auto &path : scope.ordinary_paths(name, &head.back().loc, true)) {
    auto found = scope.ctx.generic.find(path);
    if (found == scope.ctx.generic.end())
      continue;
    for (auto candidate : found->second) {
      if (context.later(path, candidate, context.definition))
        continue;
      if ((candidate->record && !candidate->partial) || candidate->alias)
        return candidate;
    }
    break;
  }
  return nullptr;
}

std::shared_ptr<const DependentApplication>
TemplateMatch::nested_application(Context &ctx, const Template &def,
                                  std::span<const Token> &tokens,
                                  unsigned depth) {
  size_t end = tokens.front().is("::") ? 1 : 0;
  while (end < tokens.size() && tokens[end].id()) {
    if (std::ranges::find(def.params, tokens[end].text, &TemplateParam::name) !=
        def.params.end())
      return {};
    ++end;
    if (end == tokens.size() || !tokens[end].is("::"))
      break;
    ++end;
  }
  if (!end || end == tokens.size() || !tokens[end].is("<") ||
      !tokens[end - 1].id() || depth >= 96)
    return {};
  Parser p(ctx, Tokens(tokens.begin() + end, tokens.end()));
  p.ns = def.scope;
  p.owner = def.owner;
  p.scopes = def.environment;
  auto alias = primary(p, tokens.first(end));
  if (!alias || (!alias->record && !alias->alias_type))
    return {};
  auto args = p.template_args();
  auto use = DependentApplication::bind(ctx, def, *alias, tokens[end - 1].loc,
                                        args, depth + 1);
  if (!use)
    return {};
  use->template_site = tokens[end].template_site;
  tokens = tokens.last(p.tokens.size() - p.pos);
  return std::make_shared<DependentApplication>(std::move(*use));
}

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
    auto alias = primary(p, std::span(form).subspan(start, end - start));
    if (!alias || alias->record)
      return alias;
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
        written->alias = DependentApplication::bind(parser.ctx, def, *alias,
                                                    form[end - 1].loc, args);
      written->pattern = std::move(form);
    }
    form = std::move(*type);
    context = alias;
  }
  fail(form.front().loc, "alias expansion depth exceeded", "E.template");
}
} // namespace cf::front
