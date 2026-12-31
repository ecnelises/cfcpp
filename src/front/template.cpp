#include "front/allocation.hpp"
#include "front/builtin.hpp"
#include "front/constraints.hpp"
#include "front/diagnostic.hpp"
#include "front/function_pattern.hpp"
#include "front/immediate.hpp"
#include "front/lexical.hpp"
#include "front/match.hpp"
#include "front/odr.hpp"
#include "front/precedence.hpp"
#include "front/reflection.hpp"
#include "front/type_intrinsic.hpp"
#include <algorithm>

namespace cf::front {
vector<std::span<const Token>> split_argument_views(std::span<const Token> ts) {
  if (ts.empty())
    return {};
  vector<std::span<const Token>> result;
  TemplateNesting nesting;
  size_t first = 0;
  for (size_t i = 0; i < ts.size(); ++i) {
    auto &t = ts[i];
    if (t.is(",") && nesting.top_level()) {
      result.push_back(ts.subspan(first, i - first));
      first = i + 1;
    } else
      nesting.advance(t, ts.subspan(first, i - first));
  }
  result.push_back(ts.subspan(first));
  return result;
}

vector<Tokens> split_arguments(const Tokens &ts) {
  vector<Tokens> result;
  for (auto part : split_argument_views(ts))
    result.emplace_back(part.begin(), part.end());
  return result;
}
vector<Tokens> Parser::template_args() {
  auto open = need("<").loc;
  vector<Tokens> result(1);
  int nesting = 0;
  while (!done()) {
    if (is(">>")) {
      // [temp.names] A pair of closers frequently ends a nested argument.
      // Splitting it in the source vector would move the rest of the
      // translation unit on every occurrence. Keep both halves local if
      // they are consumed by this call.
      auto more = peek();
      more.text = ">";
      if (nesting) {
        ++pos;
        result.back().push_back(more);
        if (--nesting == 0)
          return result;
        ++more.loc.column;
        more.space = false;
        result.back().push_back(std::move(more));
        --nesting;
        continue;
      }
      // A surrounding parser will consume the second half. Preserve the
      // first token for clients that capture the entire argument list.
      ++more.loc.column;
      more.space = false;
      tokens[pos].text = ">";
      tokens.insert(tokens.begin() + pos + 1, std::move(more));
    }
    if (is(">") && !nesting) {
      ++pos;
      if (result.size() == 1 && result.front().empty())
        return {};
      return result;
    }
    if (!nesting && take(",")) {
      result.emplace_back();
      continue;
    }
    if (is("(") || is("{") || is("[") || is("[:")) {
      auto g = is("(")    ? group("(", ")", true)
               : is("{")  ? group("{", "}", true)
               : is("[:") ? group("[:", ":]", true)
                          : group("[", "]", true);
      result.back().insert(result.back().end(),
                           std::make_move_iterator(g.begin()),
                           std::make_move_iterator(g.end()));
      continue;
    }
    if (is("<") && template_opener(result.back()))
      ++nesting;
    if (is(">"))
      --nesting;
    result.back().push_back(pop());
  }
  diagnostic(open, "unterminated template argument list", "E.parse");
}
Ty Template::placeholder(TypeSystem &types) {
  if (!template_name) {
    template_name = types.add({K::Deduced, name});
    template_name->deduction = this;
    template_name->unit_local =
        scope.contains("__anonymous") || (owner && owner->type->unit_local);
  }
  return template_name;
}

Ty Parser::template_argument(const TemplateParam &param,
                             bool default_argument) {
  if (!param.template_params)
    return type_id(true, default_argument ? SpecifierUse::Type
                                          : SpecifierUse::Operand);
  if (is("[:") || (is("template") && is("[:", 1))) {
    auto saved = pos;
    auto loc = peek().loc;
    bool had_template = take("template");
    auto id = splice();
    auto &r = reflections(ctx).get(id, loc);
    if (!had_template && is("::")) {
      pos = saved;
    } else {
      if (r.kind != Entity::Template || r.pattern->partial ||
          r.pattern->kind() != param.template_kind)
        return nullptr;
      require_access(r.pattern->owner, r.pattern->access, r.pattern->name, loc);
      auto it = ctx.generic.find(r.pattern->name);
      if (it == ctx.generic.end())
        return nullptr;
      Template *found = nullptr;
      for (auto *candidate : it->second)
        if (candidate == r.pattern)
          found = candidate;
      return found ? found->placeholder(ty) : nullptr;
    }
  }
  if ((!peek().id() || keyword(peek().text)) && !is("::") && !is("decltype") &&
      !is("[:"))
    return nullptr;
  auto loc = peek().loc;
  auto name = qualified_id();
  if (auto type = lookup_type(name, true)) {
    if (type->k == K::Deduced)
      return type;
    // [temp.local] In this position an injected-class-name denotes
    // the primary template, including inside its own specialization.
    auto it = ctx.instances.find(type->plain);
    if (it == ctx.instances.end() ||
        unqualified(it->second.name) != unqualified(name))
      return nullptr;
    name = "::" + it->second.name;
  }
  for (auto &path : paths(name, true)) {
    auto found = ctx.generic.find(path);
    if (found == ctx.generic.end())
      continue;
    for (auto candidate : found->second)
      if (!candidate->partial && candidate->kind() == param.template_kind &&
          !later_member(candidate)) {
        require_access(candidate->owner, candidate->access, candidate->name,
                       loc);
        return candidate->placeholder(ty);
      }
    break;
  }
  return nullptr;
}

Template TemplateParam::parameter_head(const Loc &loc) const {
  Template head;
  head.name = name;
  head.loc = loc;
  head.record = true;
  head.params = *template_params;
  head.constraint = template_constraint;
  head.constraint_expr = template_constraint_expr;
  head.constraint_context = template_constraint_context;
  head.scope = template_scope;
  head.owner = template_owner;
  return head;
}

// [temp.param, temp.names] Bind the arguments against the parameter
// before applying the supplied template. Its own scope determines the
// defaults, conversions and constraints. Pass the resulting bindings to
// the second application by name so no expression is pasted or re-evaluated.
std::unique_ptr<Parser> Parser::parameter_arguments(const string &name,
                                                    vector<Tokens> &args,
                                                    const Loc &loc) const {
  for (auto scope = scopes.rbegin(); scope != scopes.rend(); ++scope) {
    auto found = scope->template_heads.find(name);
    if (found == scope->template_heads.end()) {
      if (scope->names.contains(name))
        break;
      continue;
    }
    auto &param = *found->second;
    const auto &params = *param.template_params;
    if (args.size() > params.size() && (params.empty() || !params.back().pack))
      diagnostic(loc,
                 "too many arguments for template parameter '" + name + "'",
                 "E.template");
    // A head made up of plain type parameters can pass all its
    // supplied arguments straight through.
    if (param.template_constraint.empty() && !param.template_constraint_expr &&
        (args.size() >= params.size() ||
         (args.size() + 1 == params.size() && params.back().pack)) &&
        std::ranges::all_of(
            params, [](auto &p) { return p.type && !p.template_params; }))
      break;
    auto head = param.parameter_head(loc);
    head.environment.assign(scopes.begin(), scope.base());
    auto use = std::make_unique<Parser>(ctx, Tokens{});
    use->template_depth = template_depth + 1;
    use->ns = head.scope;
    use->owner = head.owner;
    if (use->bind(head, args, {}, loc, *this).empty())
      diagnostic(loc, "invalid arguments for template parameter '" + name + "'",
                 "E.template");
    args.clear();
    auto add = [&](const string &id) { args.push_back({{Kind::Id, id, loc}}); };
    for (auto &p : params)
      if (p.pack) {
        for (auto &id : use->scopes.back().packs.at(p.name).names)
          add(id);
      } else
        add(p.name);
    return use;
  }
  return {};
}
namespace {
// [temp.param] Form the declared type as soon as its head is visible.
// A later nested head can use this parameter in its own default before
// the enclosing template has finished parsing.
void resolve_parameter_type(Context &ctx, const Template &def,
                            std::span<const TemplateParam> outer,
                            TemplateParam &param) {
  if (param.value_type ||
      !std::ranges::all_of(param.declared, [](const Token &t) {
        return t.id() || t.is("*") || t.is("&") || t.is("::");
      }))
    return;
  auto root = std::ranges::find_if(param.declared, [](const Token &t) {
    return !t.object_qualifier() && !t.is("typename");
  });
  if (root == param.declared.end() || !root->id() || keyword(root->text))
    return;
  std::shared_ptr<Template> enclosing;
  if (std::ranges::find(outer, root->text, &TemplateParam::name) !=
      outer.end()) {
    enclosing = std::make_shared<Template>();
    enclosing->scope = def.scope;
    enclosing->owner = def.owner;
    enclosing->params.assign(outer.begin(), outer.end());
  } else if (std::ranges::find(def.params, root->text, &TemplateParam::name) ==
             def.params.end())
    return;
  const auto &head = enclosing ? *enclosing : def;
  auto type = DependentType::parse(ctx, head, param.declared);
  if (type && type->parameter && !type->pack_index &&
      !head.params[*type->parameter].pack) {
    param.value_pattern = std::make_shared<DependentType>(std::move(*type));
    param.value_context = std::move(enclosing);
  }
}

void resolve_parameter_defaults(Context &ctx, Template &def,
                                std::span<const TemplateParam> outer = {}) {
  std::shared_ptr<Template> combined;
  auto context_for =
      [&](const Tokens &tokens) -> std::shared_ptr<const Template> {
    // A lexical binding takes precedence over a namespace declaration
    // with the same spelling. Inner-only expressions retain local indices.
    if (outer.empty() || !std::ranges::any_of(tokens, [&](const Token &token) {
          return token.id() &&
                 std::ranges::find(outer, token.text, &TemplateParam::name) !=
                     outer.end();
        }))
      return {};
    if (!combined) {
      combined = std::make_shared<Template>(def);
      combined->params.insert(combined->params.begin(), outer.begin(),
                              outer.end());
    }
    return combined;
  };
  if (!outer.empty())
    def.constraint_context = context_for(def.constraint);
  // Each default has its own context. A later redeclaration may
  // rename these parameters, so retain positions and declaration sites.
  for (size_t i = 0; i < def.params.size(); ++i) {
    auto &param = def.params[i];
    if (param.pack || param.fallback.empty())
      continue;
    auto hidden = std::span(def.params).subspan(i);
    if (!param.template_params &&
        std::ranges::any_of(param.fallback, [&](const auto &token) {
          return token.id() &&
                 std::ranges::find(hidden, token.text, &TemplateParam::name) !=
                     hidden.end();
        }))
      continue;
    param.default_context = context_for(param.fallback);
    const auto &context = param.default_context ? *param.default_context : def;
    if (param.template_params) {
      if (auto ref = TemplateMatch::template_reference(
              ctx, context, param, param.fallback,
              context.params.size() - hidden.size())) {
        if (ref->fixed)
          param.default_context.reset();
        param.default_type = std::make_shared<DependentType>(std::move(*ref));
      }
    } else if (param.type) {
      if (auto type = DependentType::parse(ctx, context, param.fallback))
        param.default_type = std::make_shared<DependentType>(std::move(*type));
    } else if (DependentValue::supported(param))
      param.default_value = DependentValue::parse(ctx, context, param.fallback);
  }
}

bool concept_parameter(const Template &def, const string &name) {
  auto p = std::ranges::find(def.params, name, &TemplateParam::name);
  return p != def.params.end() && p->template_kind == TemplateKind::Concept;
}

void check_parameters(const Template &def, std::span<const Token> list) {
  for (auto decl : split_argument_views(list))
    if (auto id = parameter_id(decl); id < decl.size())
      check_template_binding(def, decl[id]);
}

// [temp.constr.normal] A fold over a concept template parameter pack
// cannot simultaneously expand another kind of template parameter pack.
// Check the constraint at declaration, even for an unused overload.
void check_fold_parameters(const Template &def, const ConstraintForm &form,
                           int year, int depth = 0) {
  for (auto &child : form.operands)
    check_fold_parameters(def, child, year, depth + 1);
  if (form.fold == std::dynamic_extent)
    return;
  auto check = [&](std::span<const Token> operand) {
    bool concepts = false, other = false;
    for (auto index : ConstraintForm::unexpanded_packs(def, operand)) {
      if (def.params[index].template_kind == TemplateKind::Concept)
        concepts = true;
      else
        other = true;
    }
    if (concepts && other)
      fail(form.tokens[form.fold].loc,
           "a constraint fold cannot expand a concept pack with another kind "
           "of template parameter pack",
           "E.template.fold");
    if (std::ranges::any_of(operand, [](auto &t) { return t.is("..."); }))
      check_fold_parameters(def,
                            ConstraintForm::parse(operand, year, depth + 1),
                            year, depth + 1);
  };
  if (form.fold)
    check(form.tokens.first(form.fold - 1));
  if (form.fold + 1 < form.tokens.size())
    check(form.tokens.subspan(form.fold + 2));
}

// Look inside the predicate even if it has no dependent expression
// representation. The leading 'requires' of a clause is not part of it.
void check_requirements(const Template &def, std::span<const Token> predicate,
                        int year) {
  if (year >= 26 && !predicate.empty() &&
      std::ranges::any_of(def.params, [](const auto &p) {
        return p.pack && p.template_kind == TemplateKind::Concept;
      }))
    check_fold_parameters(def, ConstraintForm::parse(predicate, year), year);
  for (size_t i = 0; i + 1 < predicate.size(); ++i) {
    if (!predicate[i].is("requires") || !predicate[i + 1].is("("))
      continue;
    size_t rp = i + 2;
    int level = 1;
    for (; rp < predicate.size(); ++rp) {
      if (predicate[rp].is("("))
        ++level;
      if (predicate[rp].is(")") && !--level)
        break;
    }
    if (rp + 1 < predicate.size() && predicate[rp + 1].is("{"))
      check_parameters(def, predicate.subspan(i + 2, rp - i - 2));
  }
}
} // namespace

// [temp.local] This check is on bindings, including those in nested
// scopes. In particular a friend declaration need not bind its name.
void check_template_binding(const Template &def, const Token &name) {
  if (std::ranges::find(def.params, name.text, &TemplateParam::name) !=
      def.params.end())
    fail(name.loc,
         "declaration of '" + name.text + "' hides a template parameter",
         "E.template.shadow");
}

void Parser::template_parameters(Template &def,
                                 std::span<const TemplateParam> outer) {
  auto loc = def.loc;
  auto parameters = template_args();
  for (auto &part : parameters) {
    if (part.empty())
      diagnostic(loc, "empty template parameter");
    TemplateParam param;
    if (part.front().is("template")) {
      Parser nested(ctx, part);
      nested.ns = ns;
      nested.owner = owner;
      nested.scopes = scopes;
      nested.scopes.emplace_back().parameter_head = &def;
      nested.pop();
      Template signature;
      signature.loc = loc;
      signature.scope = scope_name();
      signature.owner = owner;
      vector<TemplateParam> enclosing(outer.begin(), outer.end());
      enclosing.insert(enclosing.end(), def.params.begin(), def.params.end());
      nested.template_parameters(signature, enclosing);
      if (nested.is("requires"))
        nested.add_constraint(signature, nested.requires_clause());
      resolve_parameter_defaults(ctx, signature, enclosing);
      if (nested.is("auto") || nested.is("concept")) {
        since(26, nested.peek().loc, "variable or concept template parameter");
        param.template_kind =
            nested.is("auto") ? TemplateKind::Variable : TemplateKind::Concept;
        if (nested.is("concept") && !signature.constraint.empty())
          diagnostic(nested.peek().loc,
                     "a concept template parameter cannot be constrained",
                     "E.template.parameter");
      } else if (!nested.is("class") && !nested.is("typename"))
        nested.error("expected a template parameter kind");
      if (!signature.constraint.empty()) {
        param.template_constraint_context = signature.constraint_context;
        const auto &context = signature.constraint_context
                                  ? *signature.constraint_context
                                  : signature;
        param.template_constraint_expr =
            DependentValue::parse(ctx, context, signature.constraint);
      }
      param.template_constraint = std::move(signature.constraint);
      param.template_scope = scope_name();
      param.template_owner = owner;
      for (auto &token : param.template_constraint)
        if (concept_parameter(def, token.text))
          diagnostic(
              token.loc,
              "concept-dependent constraint on a template template parameter",
              "E.template.parameter");
      param.template_params = std::move(signature.params);
      part.assign(nested.tokens.begin() + nested.pos, nested.tokens.end());
    }
    size_t end = 0;
    while (end < part.size() && !part[end].is("="))
      ++end;
    if (end == 0)
      diagnostic(loc, "invalid template parameter");
    // [temp.param] A type-parameter-key may be followed only by an
    // ellipsis and an identifier. In 'typename T::type N' the entire
    // typename-specifier instead declares the type of a constant parameter.
    size_t after_key = 1;
    if (after_key < end && part[after_key].is("..."))
      ++after_key;
    if (after_key < end && part[after_key].id() &&
        !keyword(part[after_key].text))
      ++after_key;
    param.type =
        param.template_params ||
        ((part[0].is("class") || part[0].is("typename")) && after_key == end);
    size_t name_index = end;
    if (param.type) {
      if (end > 1 && part[end - 1].id() && !keyword(part[end - 1].text))
        name_index = end - 1;
    } else
      name_index = parameter_id(std::span(part).first(end));
    if (name_index != end) {
      check_template_binding(def, part[name_index]);
      for (const auto &scope : scopes)
        if (scope.parameter_head)
          check_template_binding(*scope.parameter_head, part[name_index]);
      param.name = part[name_index].text;
    } else
      param.name = "__cf_unnamed_" + to_string(def.params.size());
    param.pack = name_index && part[name_index - 1].is("...");
    if (!param.type && (name_index == end || name_index == end - 1)) {
      size_t stop = name_index - size_t(param.pack);
      bool is_placeholder_nttp =
          stop > 0 && (part[stop - 1].is("auto") ||
                       (stop >= 4 && part[stop - 4].is("decltype") &&
                        part[stop - 3].is("(") && part[stop - 2].is("auto") &&
                        part[stop - 1].is(")")));
      string name;
      if (!is_placeholder_nttp) {
        for (size_t k = 0; k < stop && !part[k].is("<"); ++k)
          name += part[k].text;
      }
      if (!name.empty() &&
          (concept_parameter(def, name) ||
           (std::ranges::find(def.params, name, &TemplateParam::name) ==
                def.params.end() &&
            concept_name(name)))) {
        param.type = true;
        add_constraint(
            def, applied_constraint(Tokens(part.begin(), part.begin() + stop),
                                    {Kind::Id, param.name, part[end - 1].loc},
                                    param.pack));
      }
    }
    auto introduce_tag = [&](const Tokens &part) {
      size_t i = 0;
      while (i < part.size() && part[i].object_qualifier())
        ++i;
      if (i + 1 >= part.size() ||
          (!part[i].is("class") && !part[i].is("struct") &&
           !part[i].is("union")) ||
          !part[i + 1].id() ||
          (i + 2 < part.size() &&
           (part[i + 2].is("::") || part[i + 2].is("<"))))
        return;
      auto &id = part[i + 1];
      auto is_type_parameter = [&](const TemplateParam &p) {
        return p.type && id.is(p.name);
      };
      if (std::ranges::any_of(def.params, is_type_parameter) ||
          std::ranges::any_of(outer, is_type_parameter))
        diagnostic(id.loc, "elaborated type cannot name a template parameter",
                   "E.type.elaborated");
      Parser declaration(ctx, Tokens{part[i], id});
      declaration.ns = ns;
      declaration.owner = owner;
      declaration.scopes = scopes;
      declaration.module_scope = module_scope;
      declaration.linkage_spec = linkage_spec;
      declaration.record(SpecifierUse::Type);
    };
    if (!param.type) {
      param.declared = Tokens(part.begin(), part.begin() + end);
      if (name_index != end)
        param.declared.erase(param.declared.begin() + name_index);
      if (param.pack)
        param.declared.erase(param.declared.begin() + name_index - 1);
      introduce_tag(param.declared);
      // [temp.param] A constrained placeholder non-type parameter
      // `C auto N` or `C decltype(auto) N` introduces C<decltype(N)>.
      size_t placeholder_pos = param.declared.size();
      for (size_t pi = 0; pi < param.declared.size(); ++pi) {
        if (param.declared[pi].is("auto")) {
          placeholder_pos = pi;
          break;
        }
        if (pi + 3 < param.declared.size() &&
            param.declared[pi].is("decltype") &&
            param.declared[pi + 1].is("(") &&
            param.declared[pi + 2].is("auto") &&
            param.declared[pi + 3].is(")")) {
          placeholder_pos = pi;
          break;
        }
      }
      if (placeholder_pos != param.declared.size() && placeholder_pos > 0) {
        size_t concept_end = placeholder_pos;
        while (concept_end > 0 &&
               param.declared[concept_end - 1].object_qualifier())
          --concept_end;
        size_t last = concept_end;
        if (last > 0 && (param.declared[last - 1].is(">") ||
                         param.declared[last - 1].is(">>"))) {
          int angles = 0;
          do {
            auto &token = param.declared[--last];
            if (token.is("<"))
              --angles;
            if (token.is(">") || token.is(">>"))
              angles += token.is(">>") ? 2 : 1;
          } while (last && angles);
        }
        if (last > 0 && param.declared[last - 1].id()) {
          size_t start = last - 1;
          while (start >= 2 && param.declared[start - 1].is("::") &&
                 param.declared[start - 2].id())
            start -= 2;
          if (start && param.declared[start - 1].is("::"))
            --start;
          string prefix;
          for (size_t j = start; j < last; ++j)
            prefix += param.declared[j].text;
          if (!prefix.empty() &&
              (concept_parameter(def, prefix) ||
               (std::ranges::find(def.params, prefix, &TemplateParam::name) ==
                    def.params.end() &&
                concept_name(prefix)))) {
            Tokens concept_toks(param.declared.begin() + start,
                                param.declared.begin() + concept_end);
            Loc ploc = param.declared[placeholder_pos].loc;
            Tokens arg_toks{{Kind::Id, "decltype", ploc},
                            {Kind::Punct, "(", ploc},
                            {Kind::Id, param.name, ploc},
                            {Kind::Punct, ")", ploc}};
            add_constraint(def,
                           applied_constraint(std::move(concept_toks),
                                              std::move(arg_toks), param.pack));
            param.declared.erase(param.declared.begin() + start,
                                 param.declared.begin() + concept_end);
          }
        }
      }
      auto resolve_nontype_param = [&]() -> Ty {
        // An enclosing template parameter can hide a fixed type of the
        // same name. Resolve it with the outer arguments at substitution.
        for (auto &token : param.declared)
          if (token.id() &&
              std::ranges::find(outer, token.text, &TemplateParam::name) !=
                  outer.end())
            return nullptr;
        Tokens tokens_copy = param.declared;
        // Strip trailing top-level cv-qualifiers on the parameter itself.
        while (!tokens_copy.empty() && tokens_copy.back().object_qualifier())
          tokens_copy.pop_back();
        if (tokens_copy.empty())
          return nullptr;
        bool has_fn_ptr = false;
        for (size_t ti = 0; ti + 2 < tokens_copy.size(); ++ti)
          if (tokens_copy[ti].is("(") && tokens_copy[ti + 1].is("*") &&
              tokens_copy[ti + 2].is(")"))
            has_fn_ptr = true;
        // A non-dependent decltype-specifier can supply the same fixed
        // constant parameter type as a typedef. Names from either head
        // must stay dependent until their own arguments are available.
        bool decltype_type =
            tokens_copy.front().is("decltype") &&
            std::ranges::none_of(tokens_copy,
                                 [](const Token &t) { return t.is("auto"); });
        if (((has_fn_ptr && !param.pack) || decltype_type) &&
            std::ranges::none_of(tokens_copy, [&](const auto &tok) {
              return tok.id() && std::ranges::find(def.params, tok.text,
                                                   &TemplateParam::name) !=
                                     def.params.end();
            })) {
          try {
            Parser probe(ctx, tokens_copy);
            probe.ns = ns;
            probe.scopes = scopes;
            probe.owner = owner;
            probe.template_depth = template_depth;
            Ty parsed = probe.type_id();
            if (probe.done() && parsed && decltype_type) {
              auto t = parsed->plain;
              if (t->integral() || t->real() || t->k == K::Null ||
                  (t->k == K::Enum && !t->unit_local))
                return t;
            }
            if (probe.done() && parsed && parsed->plain->k == K::Ptr &&
                parsed->plain->elem && parsed->plain->elem->k == K::Fn)
              return parsed->plain;
          } catch (const Error &) {
          }
          return nullptr;
        }
        K indirection = K::Void;
        if (tokens_copy.back().is("*") || tokens_copy.back().is("&")) {
          indirection = tokens_copy.back().is("*") ? K::Ptr : K::Ref;
          tokens_copy.pop_back();
          if (tokens_copy.empty())
            return nullptr;
        }
        bool pointee_c = false, pointee_v = false, pointee_u = false;
        Tokens spec;
        for (auto &tok : tokens_copy) {
          if (tok.is("const")) {
            pointee_c = true;
            continue;
          }
          if (tok.is("volatile")) {
            pointee_v = true;
            continue;
          }
          if (ctx.opt.target.windows_x64() && tok.is("__unaligned")) {
            pointee_u = true;
            continue;
          }
          if (tok.is("*") || tok.is("&") || tok.is("&&") || tok.is("[") ||
              tok.is("]") || tok.is("auto"))
            return nullptr;
          spec.push_back(tok);
        }
        if (spec.empty())
          return nullptr;
        auto finish = [&](Ty base) -> Ty {
          if (!base)
            return nullptr;
          if (indirection == K::Void)
            return base->plain;
          if (indirection == K::Ref && base->plain->k == K::Void)
            return nullptr;
          if (base->plain->unit_local ||
              base->plain->name.contains(".__local."))
            return nullptr;
          auto qualified =
              ty.qualify(base->plain, pointee_c, pointee_v, pointee_u);
          return indirection == K::Ptr ? ty.ptr(qualified)
                                       : ty.ref(qualified, false);
        };
        if (spec.size() == 1) {
          if (auto it = ty.builtins.find(spec[0].text);
              it != ty.builtins.end() &&
              (it->second->integral() || it->second->real() ||
               (indirection == K::Ptr && it->second->k == K::Void)))
            return finish(it->second->plain);
        }
        if (spec.size() == 2 && spec[0].is("long") && spec[1].is("double"))
          return finish(ty[K::LongDouble]);
        if (spec.size() == 4 && spec[0].is("decltype") && spec[1].is("(") &&
            spec[2].is("nullptr") && spec[3].is(")"))
          return finish(ty[K::Null]);
        bool has_sign = false, unsign = false, is_short = false,
             has_int = false, other = false;
        int longs = 0;
        string base_key;
        for (auto &tok : spec) {
          if (tok.is("signed"))
            has_sign ? other = true : has_sign = true;
          else if (tok.is("unsigned"))
            unsign ? other = true : unsign = true;
          else if (tok.is("short"))
            is_short ? other = true : is_short = true;
          else if (tok.is("long"))
            ++longs;
          else if (tok.is("int"))
            has_int ? other = true : has_int = true;
          else if (tok.is("char")) {
            if (base_key.empty())
              base_key = "char";
            else
              other = true;
          } else {
            other = true;
            break;
          }
        }
        if (!other && !(has_sign && unsign) && !(is_short && longs) &&
            longs <= 2 &&
            !(base_key == "char" && (is_short || longs || has_int))) {
          if (base_key == "char")
            return finish(ty[unsign     ? K::UChar
                             : has_sign ? K::SChar
                                        : K::Char]);
          if (is_short)
            return finish(ty[unsign ? K::UShort : K::Short]);
          if (longs == 2)
            return finish(ty[unsign ? K::ULLong : K::LLong]);
          if (longs == 1)
            return finish(ty[unsign ? K::ULong : K::Long]);
          if (has_int || has_sign || unsign)
            return finish(ty[unsign ? K::UInt : K::Int]);
        }
        // Try a simple qualified/unqualified type alias, enum, or record.
        string path;
        size_t idx = 0;
        if (spec[idx].is("::")) {
          path = "::";
          ++idx;
        }
        for (; idx < spec.size(); ++idx) {
          auto &tok = spec[idx];
          if (!tok.id() || keyword(tok.text) ||
              std::ranges::find(def.params, tok.text, &TemplateParam::name) !=
                  def.params.end())
            return nullptr;
          path += tok.text;
          if (idx + 1 == spec.size())
            break;
          if (!spec[++idx].is("::") || idx + 1 == spec.size())
            return nullptr;
          path += "::";
        }
        if (auto found = lookup_type(path, false)) {
          auto plain = found->plain;
          if (plain->integral() || plain->real() || plain->k == K::Null ||
              (plain->k == K::Enum && !plain->unit_local) ||
              (indirection != K::Void &&
               ((indirection == K::Ptr && plain->k == K::Void) ||
                (plain->object() && !plain->unit_local))) ||
              (indirection == K::Void && plain->object() &&
               !plain->unit_local && structural(plain)))
            return finish(plain);
        }
        return nullptr;
      };
      param.value_type = resolve_nontype_param();
      resolve_parameter_type(ctx, def, outer, param);
    }
    if (end < part.size()) {
      if (param.pack)
        diagnostic(part[end].loc,
                   "a template parameter pack cannot have a default",
                   "E.template.parameter");
      if (end + 1 == part.size())
        diagnostic(part[end].loc, "missing default template argument",
                   "E.template.parameter");
      param.fallback = Tokens(part.begin() + end + 1, part.end());
      if (param.type)
        introduce_tag(param.fallback);
    }
    def.params.push_back(std::move(param));
  }
}
bool Parser::DefinitionClass::fundamental(string_view word) {
  return word == "bool" || word == "char" || word == "char8_t" ||
         word == "char16_t" || word == "char32_t" || word == "wchar_t" ||
         word == "short" || word == "int" || word == "long" ||
         word == "signed" || word == "unsigned" || word == "float" ||
         word == "double" || word == "void";
}

// [temp.res] Check non-dependent name uses at the definition, without forming
// the template's signature or instantiating its body. Handles multi-statement
// bodies, simple local declarations, qualified namespace names (no ADL), and
// calls whose arguments are strictly non-dependent.
void Parser::check_definition_names(const Template &def,
                                    const vector<Tokens> &forms, size_t body,
                                    bool bindings_only,
                                    const DefinitionClass *enclosing) const {
  if (def.guide || body >= def.body.size() || !def.body[body].is("{"))
    return;
  // The class-level scan checks bindings. The member scan has all
  // class declarations, including those after its function body.
  bool class_body = def.record && !enclosing;
  bindings_only |= class_body || def.owner || def.friend_class || fn || owner;
  if (bindings_only && def.params.empty())
    return;
  size_t close = body + 1;
  for (int depth = 1; close < def.body.size() && depth; ++close) {
    if (def.body[close].is("{"))
      ++depth;
    else if (def.body[close].is("}"))
      --depth;
  }
  if (close == body + 1 || !def.body[close - 1].is("}"))
    return;
  auto body_end = close - 1;
  if (class_body)
    check_class_template_names(
        def, std::span(def.body).subspan(body + 1, body_end - body - 1));

  auto is_tparam = [&](string_view name) {
    return std::ranges::any_of(def.params,
                               [&](const auto &p) { return p.name == name; });
  };
  auto is_builtin_type = [](string_view word) {
    return DefinitionClass::fundamental(word);
  };
  auto is_qualifier = [](string_view word) {
    return word == "const" || word == "volatile" || word == "constexpr" ||
           word == "consteval" || word == "constinit" || word == "static" ||
           word == "inline" || word == "mutable" || word == "register" ||
           word == "extern" || word == "thread_local" || word == "virtual";
  };

  FileSet all_params, nondep_params;
  for (auto &form : forms) {
    auto eq = std::find_if(form.begin(), form.end(),
                           [](const Token &t) { return t.is("="); });
    auto decl = std::span(form.begin(), eq);
    if (decl.empty())
      continue;
    bool dependent = false;
    bool has_builtin = false;
    bool has_other_type = false;
    for (auto &t : decl) {
      if (t.is("auto") || t.is("...") || t.is("decltype") ||
          (t.id() && is_tparam(t.text)))
        dependent = true;
      else if (is_builtin_type(t.text))
        has_builtin = true;
      else if (!is_qualifier(t.text) && !t.is("*") && !t.is("&") &&
               !t.is("&&") && &t != &decl.back())
        has_other_type = true;
    }
    if (auto id = parameter_id(decl); id < decl.size()) {
      all_params.insert(decl[id].text);
      if (!dependent && has_builtin && !has_other_type)
        nondep_params.insert(decl[id].text);
    } else if (decl.back().id() && !keyword(decl.back().text)) {
      all_params.insert(decl.back().text);
      if (!dependent && has_builtin && !has_other_type)
        nondep_params.insert(decl.back().text);
    } else if (decl.back().is("]") || decl.back().is(")")) {
      // Extract names from array (`T data[]`, `T (&a)[N]`) and function
      // pointer (`U (*fn)(int)`) parameter declarators.
      size_t idx = decl.size();
      while (idx > 0 && (decl[idx - 1].is("]") || decl[idx - 1].is(")"))) {
        size_t group_end = idx - 1;
        string_view close_tok = decl[group_end].text;
        string_view open_tok = close_tok == "]" ? "[" : "(";
        int depth = 1;
        --idx;
        while (idx > 0 && depth) {
          --idx;
          if (decl[idx].is(close_tok))
            ++depth;
          else if (decl[idx].is(open_tok))
            --depth;
        }
        if (idx > 0 && decl[idx].is("(") && close_tok == ")") {
          // Only extract a declarator name from a pointer/reference declarator
          // such as `(*fn)` or a parenthesized name followed by `[`/`(`, never
          // from a trailing function parameter list such as
          // `(std::atomic<T*>*)`.
          if (idx + 1 < group_end &&
              (decl[idx + 1].is("*") || decl[idx + 1].is("&") ||
               decl[idx + 1].is("&&"))) {
            for (size_t j = idx + 1; j < group_end; ++j) {
              if (decl[j].is("[") || decl[j].is("("))
                break;
              if (decl[j].is("*") || decl[j].is("&") || decl[j].is("&&") ||
                  decl[j].object_qualifier())
                continue;
              if (decl[j].id() && !keyword(decl[j].text)) {
                all_params.insert(decl[j].text);
                idx = 0;
                break;
              }
            }
          } else if (group_end == idx + 2 && decl[idx + 1].id() &&
                     !keyword(decl[idx + 1].text) &&
                     group_end + 1 < decl.size() &&
                     (decl[group_end + 1].is("[") ||
                      decl[group_end + 1].is("("))) {
            all_params.insert(decl[idx + 1].text);
            idx = 0;
          }
          if (!idx)
            break;
        }
      }
      if (idx > 0 && decl[idx - 1].is(")") && idx >= 2 && decl[idx - 2].id() &&
          !keyword(decl[idx - 2].text))
        all_params.insert(decl[idx - 2].text);
      else if (idx > 0 && decl[idx - 1].id() && !keyword(decl[idx - 1].text))
        all_params.insert(decl[idx - 1].text);
    }
  }

  auto resolve_ns = [&](const string &id) -> string {
    if (id == "::")
      return "::";
    // The global namespace of a module can have a storage prefix.
    // Use the same paths as qualified lookup, including namespace
    // aliases and names from the global module fragment.
    for (auto &path : paths(id)) {
      if (ctx.namespaces.contains(path))
        return path;
      if (auto it = ctx.namespace_alias.find(path);
          it != ctx.namespace_alias.end())
        return it->second;
    }
    return {};
  };

  auto exists_name = [&](const string &name, const Loc &loc) {
    if (lookup(name, &loc) || lookup_type(name, true, &loc) ||
        !function_paths(name).empty())
      return true;
    for (auto &p : paths(name))
      if (ctx.namespaces.contains(p) || ctx.namespace_alias.contains(p) ||
          ctx.generic.contains(p))
        return true;
    return false;
  };

  auto is_type_template = [&](string_view name) {
    for (auto &p : paths(string(name))) {
      if (auto it = ctx.generic.find(p); it != ctx.generic.end()) {
        for (auto *t : it->second)
          if (t && (t->record || t->alias))
            return true;
      }
    }
    return false;
  };

  auto skip_angles = [&](size_t open) -> size_t {
    int angles = 1;
    size_t a = open + 1;
    for (; a < body_end && angles; ++a) {
      if (def.body[a].is("<"))
        ++angles;
      else if (def.body[a].is(">"))
        --angles;
      else if (def.body[a].is(">>"))
        angles -= 2;
      else if (def.body[a].is(";"))
        break;
    }
    return angles == 0 ? a : open;
  };

  auto skip_nested_type_tail = [&](size_t k) -> size_t {
    while (k + 1 < body_end && def.body[k].is("::")) {
      size_t n = k + 1;
      if (n < body_end && def.body[n].is("template"))
        ++n;
      if (n >= body_end || !def.body[n].id() || keyword(def.body[n].text))
        break;
      ++n;
      if (n < body_end && def.body[n].is("<")) {
        size_t after = skip_angles(n);
        if (after == n)
          break;
        n = after;
      }
      k = n;
    }
    return k;
  };

  auto exists_qualified = [&](const string &full, const Loc &loc) {
    string trimmed = full.starts_with("::") ? full.substr(2) : full;
    if (trimmed == def.name || full == def.name || lookup(full, &loc) ||
        lookup_type(full, true, &loc) || !function_paths(full).empty() ||
        ctx.namespaces.contains(trimmed) ||
        ctx.namespace_alias.contains(trimmed) ||
        ctx.generic.contains(trimmed) || ctx.globals.contains(trimmed) ||
        ctx.names.contains(trimmed) || ctx.overloads.contains(trimmed))
      return true;
    if (full.starts_with("::")) {
      if (trimmed.starts_with("__") &&
          (builtin_expression(trimmed, ctx.opt.target) ||
           builtin_type_template(trimmed)))
        return true;
      if (ctx.generic.contains(full) || ctx.globals.contains(full) ||
          ctx.names.contains(full) || ctx.overloads.contains(full))
        return true;
    }
    return false;
  };

  auto match_delim = [&](size_t open, string_view l, string_view r) -> size_t {
    int depth = 1;
    for (size_t k = open + 1; k < body_end && depth; ++k) {
      if (def.body[k].is(l))
        ++depth;
      else if (def.body[k].is(r)) {
        if (--depth == 0)
          return k;
      }
    }
    return body_end;
  };

  auto skip_pack_index = [&](size_t j) -> size_t {
    if (j + 1 < body_end && def.body[j].is("...") && def.body[j + 1].is("[")) {
      auto rb = match_delim(j + 1, "[", "]");
      return rb < body_end ? rb + 1 : body_end;
    }
    return j;
  };

  struct LocalBinding {
    size_t first;
    bool type, fixed;
  };
  struct LocalScope {
    Map<LocalBinding> names;
    bool opaque = false, lambda = false;
    size_t end = 0;
    size_t control_close = 0;
  };
  vector<LocalScope> local_scopes(1);
  auto bind_local = [&](const Token &name, bool type = false,
                        bool fixed = false, size_t first = 0) {
    check_template_binding(def, name);
    if (!first)
      first = size_t(&name - def.body.data());
    local_scopes.back().names[name.text] = LocalBinding{first, type, fixed};
  };
  // A declaration discovered while scanning ahead in a comma-separated
  // list cannot hide a parameter or outer local in an earlier initializer.
  auto local_binding = [&](const string &name,
                           size_t at) -> const LocalBinding * {
    for (auto it = local_scopes.rbegin(); it != local_scopes.rend(); ++it) {
      auto p = it->names.find(name);
      if (p != it->names.end() && p->second.first <= at)
        return &p->second;
    }
    return nullptr;
  };
  auto is_local = [&](const string &name, size_t at) {
    return all_params.contains(name) || local_binding(name, at);
  };
  auto known_type = [&](const string &name) {
    if (auto local = local_binding(name, body_end))
      return local->type;
    if (enclosing && !all_params.contains(name)) {
      // A dependent type alias can start a declaration even though its
      // eventual type is unknown. For example, the second identifier
      // in 'position fail(-1)' declares an object.
      auto kind = enclosing->kind(name);
      if (kind == DefinitionClass::TypeName ||
          kind == DefinitionClass::ScalarType)
        return true;
      for (auto base : enclosing->bases)
        if (auto r = member_owner(base, name, def.loc, false, true,
                                  LookupKind::TypeOnly))
          if (ctx.names.contains(r->name + "::" + name))
            return true;
    }
    auto p = std::ranges::find(def.params, name, &TemplateParam::name);
    if (p != def.params.end())
      return p->type;
    return lookup_type(name, false) || is_type_template(name);
  };
  auto fixed_alias = [&](const string &name) {
    auto local = local_binding(name, body_end);
    if (local)
      return local->type && local->fixed;
    return enclosing && enclosing->kind(name) == DefinitionClass::ScalarType &&
           !all_params.contains(name);
  };
  auto scalar_type = [&](std::span<const Token> type) {
    bool fixed = false;
    for (auto &t : type) {
      if (is_builtin_type(t.text) || fixed_alias(t.text))
        fixed = true;
      else if (!is_qualifier(t.text) && !t.is("*") && !t.is("&") && !t.is("&&"))
        return false;
    }
    return fixed;
  };
  auto fixed_value = [&](const Token &t, size_t at) {
    if (t.is("true") || t.is("false") || t.is("nullptr"))
      return true;
    if (t.kind == Kind::Number)
      return t.text.find_first_not_of("0123456789.'eEpPxXbBaAcCdDfFlLuUzZ+-") ==
             string::npos;
    if (t.kind == Kind::Character)
      return t.text.ends_with('\'');
    if (t.kind == Kind::String)
      return t.text.ends_with('"');
    if (!t.id())
      return false;
    if (auto local = local_binding(t.text, at))
      return !local->type && local->fixed;
    if (all_params.contains(t.text))
      return nondep_params.contains(t.text);
    return enclosing && enclosing->kind(t.text) == DefinitionClass::ScalarValue;
  };
  // Return the first token after an expression whose scalar type is
  // known independently of its operand. Use the same rule for arguments,
  // placeholder declarations and lambda init-captures.
  auto fixed_expression = [&](size_t k, size_t limit) {
    auto &t = def.body[k];
    if (fixed_value(t, k))
      return k + 1;
    size_t init = k + 1;
    if (t.is("sizeof") && init < limit && def.body[init].is("..."))
      ++init;
    if ((t.is("sizeof") || t.is("alignof") || t.is("noexcept")) &&
        init < limit && def.body[init].is("(")) {
      auto last = match_delim(init, "(", ")");
      return last < limit ? last + 1 : k;
    }
    auto tokens = std::span(def.body);
    if (t.is("(") && init < limit &&
        (is_builtin_type(def.body[init].text) ||
         fixed_alias(def.body[init].text))) {
      auto last = match_delim(k, "(", ")");
      if (last + 1 < limit && scalar_type(tokens.subspan(init, last - init))) {
        auto &operand = def.body[last + 1];
        if (operand.id() && !keyword(operand.text))
          return last + 2;
        if (operand.is("(")) {
          auto end = match_delim(last + 1, "(", ")");
          if (end < limit)
            return end + 1;
        }
      }
      return k;
    }
    bool cast = is_builtin_type(t.text) || fixed_alias(t.text);
    if ((t.is("static_cast") || t.is("const_cast") ||
         t.is("reinterpret_cast") || t.is("dynamic_cast")) &&
        init < limit && def.body[init].is("<")) {
      auto after = skip_angles(init);
      if (after <= init + 1 || after >= limit)
        return k;
      cast = scalar_type(tokens.subspan(init + 1, after - init - 2));
      init = after;
    }
    if (cast && init < limit &&
        (def.body[init].is("(") || def.body[init].is("{"))) {
      auto last = def.body[init].is("(") ? match_delim(init, "(", ")")
                                         : match_delim(init, "{", "}");
      if (last < limit)
        return last + 1;
    }
    return k;
  };
  auto nondep_args = [&](size_t lparen, size_t rparen) {
    for (size_t k = lparen + 1; k < rparen; ++k) {
      auto &t = def.body[k];
      auto after = fixed_expression(k, rparen);
      if (after != k) {
        k = after - 1;
        continue;
      }
      if (t.is(",") || t.is("(") || t.is(")") || t.is("[") || t.is("]"))
        continue;
      if (t.kind == Kind::Punct &&
          (t.is("+") || t.is("-") || t.is("*") || t.is("/") || t.is("%") ||
           t.is("~") || t.is("!") || t.is("&") || t.is("|") || t.is("^") ||
           t.is("<<") || t.is(">>") || t.is("<") || t.is("<=") || t.is(">") ||
           t.is(">=") || t.is("==") || t.is("!=") || t.is("&&") || t.is("||") ||
           t.is("?") || t.is(":")))
        continue;
      return false;
    }
    return true;
  };
  // [temp.dep.expr] A fixed type stays fixed even when the initializer
  // depends on a template argument. Leave functions, member pointers,
  // complex deductions and dependent array bounds for instantiation.
  auto fixed_declarator = [&](size_t k, bool deduced) {
    auto j = k + 1;
    if (j >= body_end)
      return false;
    auto &next = def.body[j];
    if (deduced || next.is("(")) {
      if (!(next.is("=") || next.is("{") || next.is("(")) || j + 2 >= body_end)
        return false;
      auto after = fixed_expression(j + 1, body_end);
      if (after == j + 1 || after >= body_end)
        return false;
      auto &end = def.body[after];
      return next.is("{") ? end.is("}")
             : next.is("(")
                 ? end.is(")")
                 : end.is(",") || end.is(";") || end.is(")") || end.is("]");
    }
    while (j < body_end && def.body[j].is("[")) {
      if (j + 2 >= body_end || def.body[j + 1].kind != Kind::Number ||
          !def.body[j + 2].is("]"))
        return false;
      j += 3;
    }
    return j < body_end &&
           (def.body[j].is("=") || def.body[j].is(";") || def.body[j].is(",") ||
            def.body[j].is("{") || def.body[j].is(":") || def.body[j].is(")"));
  };
  auto defer_lookup = [&]() {
    return bindings_only ||
           std::ranges::any_of(local_scopes, &LocalScope::lambda);
  };
  auto skip_member_prev = [&](size_t i) {
    if (i <= body)
      return false;
    auto &prev = def.body[i - 1];
    return prev.is(".") || prev.is("->") || prev.is(".*") || prev.is("->*") ||
           prev.is("::") || prev.is("template") || prev.is("~") ||
           prev.is("operator") || prev.is("goto") || prev.is("struct") ||
           prev.is("class") || prev.is("union") || prev.is("enum") ||
           prev.is("typename") || prev.is("namespace");
  };
  auto class_name = class_body ? unqualified(def.name) : string{};
  size_t after_prefix = 0;
  auto is_stmt_boundary = [&](size_t i) {
    if (i <= body + 1 || i == after_prefix)
      return true;
    auto &prev = def.body[i - 1];
    return prev.is("{") || prev.is("}") || prev.is(";") ||
           (prev.is(":") &&
            (def.body[i - 2].is("public") || def.body[i - 2].is("private") ||
             def.body[i - 2].is("protected"))) ||
           (prev.is("(") && i >= body + 2 &&
            (def.body[i - 2].is("for") || def.body[i - 2].is("if") ||
             def.body[i - 2].is("while") || def.body[i - 2].is("switch"))) ||
           (prev.is("(") && i >= body + 3 && def.body[i - 2].is("constexpr") &&
            def.body[i - 3].is("if"));
  };
  auto looks_like_lambda = [&](size_t rbracket) {
    if (rbracket + 1 >= body_end)
      return false;
    auto &next = def.body[rbracket + 1];
    return next.is("(") || next.is("{") || next.is("<") || next.is("mutable") ||
           next.is("constexpr") || next.is("consteval") || next.is("->") ||
           next.is("noexcept") || next.is("static") || next.is("requires") ||
           next.is("[[");
  };

  vector<size_t> control_ends;
  size_t offset_member = body_end;
  for (size_t i = body + 1; i < body_end; ++i) {
    auto &tok = def.body[i];
    while (local_scopes.size() > 1 && local_scopes.back().end &&
           local_scopes.back().end <= i)
      local_scopes.pop_back();
    if (!bindings_only && (tok.is("if") || tok.is("for") || tok.is("while") ||
                           tok.is("switch"))) {
      auto open = i + 1;
      if (tok.is("if") && open < body_end && def.body[open].is("constexpr"))
        ++open;
      if (open < body_end && def.body[open].is("(")) {
        auto tokens = std::span(def.body).first(body_end);
        if (control_ends.empty())
          control_ends = StatementRange::matching(tokens);
        auto &scope = local_scopes.emplace_back();
        scope.end = StatementRange{tokens, control_ends}.statement_end(i);
        scope.control_close = control_ends[open];
      }
    }
    // [support.types.layout] The first identifier in an offsetof
    // designator is a member of the named type. Keep checking names
    // inside the type-id and any array subscripts in the usual way.
    if (i == offset_member)
      continue;
    if ((tok.is("__builtin_cfcpp_offsetof") || tok.is("__builtin_offsetof")) &&
        i + 1 < body_end && def.body[i + 1].is("(")) {
      auto close = match_delim(i + 1, "(", ")");
      for (size_t k = i + 2; k < close; ++k) {
        if (def.body[k].is("("))
          k = match_delim(k, "(", ")");
        else if (def.body[k].is("<"))
          k = std::max(k, skip_angles(k) - 1);
        else if (def.body[k].is(",")) {
          offset_member = k + 1;
          break;
        }
      }
    }
    if (tok.is("{")) {
      local_scopes.emplace_back();
      continue;
    }
    if (tok.is("}")) {
      if (local_scopes.size() > 1)
        local_scopes.pop_back();
      continue;
    }
    if (tok.is("alignas") && is_stmt_boundary(i) && i + 1 < body_end &&
        def.body[i + 1].is("(")) {
      // [dcl.align] Like a leading attribute, an alignment-specifier
      // precedes the decl-specifier-seq. Still walk its type-id or
      // expression so non-dependent names are checked at definition.
      auto close = match_delim(i + 1, "(", ")");
      if (close < body_end)
        after_prefix = close + 1;
      continue;
    }
    if (tok.is("[") && i + 1 < body_end && def.body[i + 1].is("[")) {
      auto end = specifier_end(def.body, i);
      if (end > i) {
        // A leading attribute-specifier still leaves us at the start
        // of this declaration. Attributes on a declarator do not.
        if (is_stmt_boundary(i))
          after_prefix = end;
        i = end - 1;
      }
      continue;
    }
    if (class_body && is_stmt_boundary(i) && tok.is("template") &&
        i + 1 < body_end && def.body[i + 1].is("<")) {
      auto end = skip_angles(i + 1);
      if (end != i + 1) {
        Template head;
        size_t used = 0;
        parse_template_head(ctx, def, std::span(def.body).subspan(i, end - i),
                            head, used);
        after_prefix = end;
        i = end - 1;
        continue;
      }
    }
    if (class_body && local_scopes.size() == 1 && is_stmt_boundary(i) &&
        tok.is(class_name) && i + 1 < body_end && def.body[i + 1].is("(")) {
      auto rp = match_delim(i + 1, "(", ")");
      if (rp < body_end)
        check_parameters(def, std::span(def.body).subspan(i + 2, rp - i - 2));
    }
    if (tok.is("requires")) {
      // A trailing requires-clause may also end in (...) followed by
      // a function body. Its constraint is not a parameter list.
      auto &prev = def.body[i - 1];
      if (prev.is(")") || prev.is("const") || prev.is("noexcept") ||
          prev.is("&") || prev.is("&&") || prev.is("volatile") ||
          prev.is(">") || prev.is(">>") || (prev.id() && !keyword(prev.text)))
        continue;
      size_t k = i + 1;
      if (k < body_end && def.body[k].is("(")) {
        auto rp = match_delim(k, "(", ")");
        if (rp + 1 < body_end && def.body[rp + 1].is("{"))
          check_parameters(def, std::span(def.body).subspan(k + 1, rp - k - 1));
        k = rp + 1;
      }
      if (k < body_end && def.body[k].is("{"))
        i = match_delim(k, "{", "}");
      continue;
    }
    if (tok.is("using") || tok.is("typedef")) {
      auto first = i + 1;
      while (i < body_end && !def.body[i].is(";"))
        ++i;
      auto bind_alias = [&](const Token &name, size_t begin, size_t end) {
        bool fixed =
            scalar_type(std::span(def.body).subspan(begin, end - begin));
        bind_local(name, true, fixed);
        local_scopes.back().opaque |= !fixed;
      };
      if (tok.is("using") && first + 1 < i && def.body[first + 1].is("="))
        bind_alias(def.body[first], first + 2, i);
      else if (tok.is("typedef") && first < i) {
        auto decl = std::span(def.body).subspan(first, i - first);
        if (auto id = parameter_id(decl); id < decl.size())
          bind_alias(decl[id], first, first + id);
        else
          local_scopes.back().opaque = true;
      } else
        local_scopes.back().opaque = true;
      continue;
    }
    if (tok.is("struct") || tok.is("class") || tok.is("union") ||
        tok.is("enum")) {
      if (is_stmt_boundary(i)) {
        local_scopes.back().opaque = true;
        if (i + 2 < body_end &&
            (def.body[i + 2].is("{") || def.body[i + 2].is(";")))
          bind_local(def.body[i + 1], true);
      }
      continue;
    }
    if (tok.is("catch") && i + 1 < body_end && def.body[i + 1].is("(")) {
      auto rp = match_delim(i + 1, "(", ")");
      if (rp < body_end && rp > i + 2 && def.body[rp - 1].id() &&
          !keyword(def.body[rp - 1].text)) {
        if (rp + 1 < body_end && def.body[rp + 1].is("{")) {
          // Record the exception parameter inside the handler's own scope.
          local_scopes.emplace_back();
          auto decl = std::span(def.body).subspan(i + 2, rp - i - 2);
          if (auto id = parameter_id(decl); id < decl.size())
            bind_local(decl[id]);
          i = rp + 1;
          continue;
        }
      }
      i = rp;
      continue;
    }
    if (tok.is("[") && !skip_member_prev(i) &&
        !(def.body[i - 1].id() && !keyword(def.body[i - 1].text)) &&
        !def.body[i - 1].is(")") && !def.body[i - 1].is("]")) {
      auto rb = match_delim(i, "[", "]");
      if (rb < body_end && looks_like_lambda(rb)) {
        vector<std::pair<size_t, bool>> locals;
        for (auto capture : split_argument_views(
                 std::span(def.body).subspan(i + 1, rb - i - 1))) {
          if (!capture.empty() && capture.front().is("&"))
            capture = capture.subspan(1);
          if (!capture.empty() && capture.front().is("..."))
            capture = capture.subspan(1);
          if (capture.size() >= 2 && capture[0].id() &&
              (capture[1].is("=") || capture[1].is("(") ||
               capture[1].is("{"))) {
            auto index = size_t(capture.data() - def.body.data());
            locals.emplace_back(index, fixed_declarator(index, true));
          }
        }
        size_t k = rb + 1;
        vector<std::pair<string, bool>> template_parameters;
        if (def.body[k].is("<")) {
          auto after = skip_angles(k);
          if (after != k && after < body_end) {
            Template head;
            size_t used = 0;
            if (parse_template_head(ctx, def,
                                    std::span(def.body).subspan(k, after - k),
                                    head, used))
              for (auto &p : head.params)
                template_parameters.emplace_back(p.name, p.type);
            k = after;
          }
        }
        if (def.body[k].is("(")) {
          auto rp = match_delim(k, "(", ")");
          if (rp < body_end)
            for (auto param : split_argument_views(
                     std::span(def.body).subspan(k + 1, rp - k - 1))) {
              if (auto id = parameter_id(param); id < param.size()) {
                bool fixed = scalar_type(param.first(id)) &&
                             (id + 1 == param.size() || param[id + 1].is("="));
                locals.emplace_back(size_t(&param[id] - def.body.data()),
                                    fixed);
              }
            }
        }
        while (k < body_end && !def.body[k].is("{") && !def.body[k].is(";")) {
          if (def.body[k].is("("))
            k = match_delim(k, "(", ")");
          ++k;
        }
        if (k < body_end && def.body[k].is("{")) {
          local_scopes.emplace_back().lambda = true;
          for (auto &[name, type] : template_parameters)
            local_scopes.back().names[name] = LocalBinding{k, type, false};
          for (auto [id, fixed] : locals)
            bind_local(def.body[id], false, fixed);
          i = k;
        }
        continue;
      }
    }
    // Simple local variable declarations (auto, builtin types, known types,
    // class/alias templates, template type parameters, `typename ...::type`,
    // qualified types, or structured bindings).
    auto is_decl_start = [&]() {
      if (!is_stmt_boundary(i))
        return false;
      if (tok.is("auto") || tok.is("typename") || tok.is("decltype") ||
          tok.is("[:") ||
          (tok.is("template") && i + 1 < body_end &&
           def.body[i + 1].is("[:")) ||
          is_qualifier(tok.text) || is_builtin_type(tok.text))
        return true;
      if (tok.is("::") && i + 1 < body_end && def.body[i + 1].id())
        return true;
      if (!tok.id() || keyword(tok.text))
        return false;
      if (known_type(tok.text))
        return true;
      return i + 1 < body_end && def.body[i + 1].is("::") &&
             !is_local(tok.text, i);
    };
    if (is_decl_start()) {
      size_t k = i;
      bool saw_auto = false, saw_type = false, fixed_type = false;
      while (k < body_end && is_qualifier(def.body[k].text))
        ++k;
      bool explicit_type = k < body_end && def.body[k].is("typename");
      if (explicit_type) {
        ++k;
        if (k < body_end && def.body[k].is("::"))
          ++k;
      }
      if (k < body_end && def.body[k].is("decltype") && k + 1 < body_end &&
          def.body[k + 1].is("(")) {
        k = match_delim(k + 1, "(", ")");
        if (k < body_end)
          ++k;
        k = skip_nested_type_tail(k);
        saw_type = true;
      } else if (k < body_end &&
                 (def.body[k].is("[:") ||
                  (def.body[k].is("template") && k + 1 < body_end &&
                   def.body[k + 1].is("[:")))) {
        if (def.body[k].is("template"))
          ++k;
        auto end = match_delim(k, "[:", ":]");
        k = end < body_end ? end + 1 : body_end;
        if (k < body_end && def.body[k].is("<")) {
          size_t after = skip_angles(k);
          if (after != k)
            k = after;
        }
        k = skip_nested_type_tail(k);
        saw_type = true;
      } else if (explicit_type) {
        if (k < body_end && def.body[k].id() && !keyword(def.body[k].text)) {
          ++k;
          k = skip_pack_index(k);
          if (k < body_end && def.body[k].is("<")) {
            size_t after = skip_angles(k);
            if (after != k)
              k = after;
          }
          k = skip_nested_type_tail(k);
          saw_type = true;
        }
      } else if (k < body_end &&
                 (def.body[k].is("::") ||
                  (def.body[k].id() && !keyword(def.body[k].text) &&
                   k + 1 < body_end && def.body[k + 1].is("::")))) {
        size_t qstart = k;
        string ns_path;
        bool invalid_ns = false;
        bool valid_ns = false;
        if (def.body[k].is("::")) {
          ns_path = "::";
          ++k;
          valid_ns = true;
        } else {
          auto resolved = resolve_ns(def.body[k].text);
          if (!resolved.empty()) {
            ns_path = std::move(resolved);
            k += 2;
            valid_ns = true;
          }
        }
        if (valid_ns) {
          while (k < body_end) {
            if (def.body[k].is("template"))
              ++k;
            if (k == body_end || !def.body[k].id() || keyword(def.body[k].text))
              break;
            auto &seg = def.body[k];
            string full =
                ns_path == "::" ? "::" + seg.text : ns_path + "::" + seg.text;
            if (k + 1 < body_end && def.body[k + 1].is("::")) {
              auto nested = resolve_ns(full);
              if (!nested.empty()) {
                ns_path = std::move(nested);
                k += 2;
                continue;
              }
              if (!defer_lookup() && !exists_qualified(full, seg.loc)) {
                diagnostic(seg.loc,
                           "use of undeclared identifier '" + full + "'",
                           "E.lookup.name");
                invalid_ns = true;
              }
              ++k;
              if (k < body_end && def.body[k].is("<")) {
                size_t after = skip_angles(k);
                if (after != k)
                  k = after;
              }
              k = skip_nested_type_tail(k);
              saw_type = !invalid_ns;
              break;
            }
            if (!defer_lookup() && !exists_qualified(full, seg.loc)) {
              // Defer non-type lookups only if not a namespace-qualified error.
              diagnostic(seg.loc, "use of undeclared identifier '" + full + "'",
                         "E.lookup.name");
              invalid_ns = true;
              break;
            }
            ++k;
            if (k < body_end && def.body[k].is("<")) {
              size_t after = skip_angles(k);
              if (after != k)
                k = after;
            }
            k = skip_nested_type_tail(k);
            saw_type = !invalid_ns &&
                       (lookup_type(full, true, &seg.loc) != nullptr ||
                        is_type_template(full) || def.body[k - 1].is(">") ||
                        def.body[k - 1].is(">>"));
            break;
          }
          if (!saw_type && !invalid_ns)
            k = qstart;
        } else {
          // Dependent or class-qualified type name such as `T::type x;`.
          ++k;
          k = skip_nested_type_tail(k);
          saw_type = k > qstart + 1;
        }
        if (saw_type && k < body_end &&
            (def.body[k].is("*") || def.body[k].is("&") ||
             def.body[k].is("&&"))) {
          // [temp.res] A known type can introduce a pointer or reference.
          // Otherwise the operator in e.g. T::value * x does not declare x.
          auto &root = def.body[qstart];
          if (!root.is("::") &&
              (is_tparam(root.text) || is_local(root.text, i) ||
               (enclosing && enclosing->names.contains(root.text)))) {
            saw_type = false;
          } else {
            string path;
            for (auto q = qstart; q < k; ++q) {
              auto &part = def.body[q];
              if (!part.is("::") && (!part.id() || keyword(part.text))) {
                path.clear();
                break;
              }
              // Resolve aliases at each nested-name-specifier just as
              // qualified_id does for the same declaration at instantiation.
              if (part.is("::") && !path.empty())
                resolve_qualifier(path, def.body[q - 1].loc);
              path += part.text;
            }
            // Template-ids are handled by the namespace check above.
            saw_type =
                path.empty()
                    ? valid_ns
                    : lookup_type(path, false, &def.body[k - 1].loc) != nullptr;
          }
        }
      } else {
        while (k < body_end &&
               (is_qualifier(def.body[k].text) ||
                is_builtin_type(def.body[k].text) || def.body[k].is("auto") ||
                (!saw_type && !saw_auto && def.body[k].id() &&
                 !keyword(def.body[k].text) && known_type(def.body[k].text)))) {
          saw_auto |= def.body[k].is("auto");
          fixed_type |= is_builtin_type(def.body[k].text) ||
                        (!saw_type && fixed_alias(def.body[k].text));
          saw_type |= is_builtin_type(def.body[k].text) ||
                      (def.body[k].id() && !keyword(def.body[k].text));
          ++k;
        }
        if (saw_type)
          k = skip_pack_index(k);
        if (saw_type && k < body_end && def.body[k].is("<")) {
          size_t after = skip_angles(k);
          if (after != k)
            k = after;
        }
        if (saw_type)
          k = skip_nested_type_tail(k);
      }
      if (saw_auto || saw_type) {
        auto skip_member_ptr_prefix = [&](size_t j) -> size_t {
          size_t p = j;
          if (p < body_end && def.body[p].is("::"))
            ++p;
          if (p < body_end &&
              (def.body[p].is("[:") ||
               (def.body[p].is("template") && p + 1 < body_end &&
                def.body[p + 1].is("[:")))) {
            if (def.body[p].is("template"))
              ++p;
            auto end = match_delim(p, "[:", ":]");
            p = end < body_end ? end + 1 : body_end;
            if (p < body_end && def.body[p].is("<")) {
              size_t after = skip_angles(p);
              if (after != p)
                p = after;
            }
            if (p + 1 < body_end && def.body[p].is("::") &&
                def.body[p + 1].is("*"))
              return p + 2;
            if (p < body_end && def.body[p].is("::"))
              ++p;
            else
              return j;
          }
          while (p < body_end && def.body[p].id() &&
                 !keyword(def.body[p].text)) {
            ++p;
            p = skip_pack_index(p);
            if (p < body_end && def.body[p].is("<")) {
              size_t after = skip_angles(p);
              if (after != p)
                p = after;
            }
            if (p + 1 < body_end && def.body[p].is("::") &&
                def.body[p + 1].is("*"))
              return p + 2;
            if (p < body_end && def.body[p].is("::")) {
              ++p;
              if (p < body_end && def.body[p].is("template"))
                ++p;
            } else
              break;
          }
          return j;
        };
        bool member_pointer = false;
        while (k < body_end) {
          if (def.body[k].is("*") || def.body[k].is("&") ||
              def.body[k].is("&&") || is_qualifier(def.body[k].text)) {
            ++k;
            continue;
          }
          size_t mp = skip_member_ptr_prefix(k);
          if (mp > k) {
            member_pointer = true;
            k = mp;
            continue;
          }
          break;
        }
        if (saw_auto && k < body_end && def.body[k].is("[")) {
          auto rb = match_delim(k, "[", "]");
          for (size_t b = k + 1; b < rb; ++b) {
            if (def.body[b].is("["))
              b = match_delim(b, "[", "]");
            else if (def.body[b].id() && !keyword(def.body[b].text))
              bind_local(def.body[b]);
          }
          i = rb;
          continue;
        }
        // Parenthesized pointer/reference declarator such as `int (*p)(T) =
        // ...`.
        if (k + 3 < body_end && def.body[k].is("(") &&
            (def.body[k + 1].is("*") || def.body[k + 1].is("&") ||
             def.body[k + 1].is("&&")) &&
            def.body[k + 2].id() && !keyword(def.body[k + 2].text) &&
            def.body[k + 3].is(")")) {
          bind_local(def.body[k + 2]);
          i = k + 3;
          continue;
        }
        if (k < body_end && def.body[k].id() && !keyword(def.body[k].text) &&
            (k + 1 >= body_end || def.body[k + 1].is("=") ||
             def.body[k + 1].is(";") || def.body[k + 1].is(",") ||
             def.body[k + 1].is("{") || def.body[k + 1].is("(") ||
             def.body[k + 1].is(":") || def.body[k + 1].is(")") ||
             def.body[k + 1].is("["))) {
          size_t first_name = k;
          if (class_body && local_scopes.size() == 1 && k + 1 < body_end &&
              def.body[k + 1].is("(")) {
            bind_local(def.body[k]);
            auto rp = match_delim(k + 1, "(", ")");
            if (rp < body_end)
              check_parameters(def,
                               std::span(def.body).subspan(k + 2, rp - k - 2));
            i = k;
            continue;
          }
          // Record every declarator in comma-separated declarations such as
          // `bool dot = false, any = false, sticky = false;`.
          while (k < body_end) {
            while (k < body_end) {
              if (def.body[k].is("*") || def.body[k].is("&") ||
                  def.body[k].is("&&") || is_qualifier(def.body[k].text)) {
                ++k;
                continue;
              }
              size_t mp = skip_member_ptr_prefix(k);
              if (mp > k) {
                member_pointer = true;
                k = mp;
                continue;
              }
              break;
            }
            if (k >= body_end || !def.body[k].id() || keyword(def.body[k].text))
              break;
            size_t first = k;
            // A range declaration is not visible in its range-initializer.
            if (k + 1 < body_end && def.body[k + 1].is(":") &&
                local_scopes.back().control_close)
              first = local_scopes.back().control_close + 1;
            bool fixed = !bindings_only && !member_pointer &&
                         (fixed_type || saw_auto) &&
                         fixed_declarator(k, saw_auto);
            bind_local(def.body[k], false, fixed, first);
            member_pointer = false;
            ++k;
            int parens = 0, brackets = 0, braces = 0;
            while (k < body_end) {
              auto &cur = def.body[k];
              if (cur.is("<") && !parens && !brackets && !braces) {
                auto after = skip_angles(k);
                if (after != k) {
                  k = after;
                  continue;
                }
              }
              if (cur.is("("))
                ++parens;
              else if (cur.is(")") && parens)
                --parens;
              else if (cur.is("["))
                ++brackets;
              else if (cur.is("]") && brackets)
                --brackets;
              else if (cur.is("{"))
                ++braces;
              else if (cur.is("}") && braces)
                --braces;
              else if (!parens && !brackets && !braces &&
                       (cur.is(",") || cur.is(";") || cur.is(":") ||
                        cur.is(")")))
                break;
              ++k;
            }
            if (k >= body_end || !def.body[k].is(","))
              break;
            ++k;
          }
          // Skip past the first declarator name only so initializers are
          // checked.
          i = first_name;
          continue;
        }
      }
    }
    if (bindings_only || skip_member_prev(i))
      continue;
    // Restrict the extra checks in lambdas and complete-class contexts
    // to simple calls. Other names may still depend on an enclosing type.
    if (enclosing || defer_lookup()) {
      bool direct = tok.id() && i + 1 < body_end && def.body[i + 1].is("(") &&
                    (!enclosing || !enclosing->names.contains(tok.text));
      bool global = tok.is("::") && i + 2 < body_end && def.body[i + 1].id() &&
                    !def.body[i + 1].text.starts_with("__") &&
                    def.body[i + 2].is("(");
      if (!direct && !global)
        continue;
    }
    // Label: `id:` (single colon, not `::`).
    if (is_stmt_boundary(i) && tok.id() && !keyword(tok.text) &&
        i + 1 < body_end && def.body[i + 1].is(":")) {
      ++i;
      continue;
    }
    // Qualified namespace name (ADL never applies to qualified names).
    if ((tok.is("::") &&
         !(i > body &&
           (def.body[i - 1].is(">") || def.body[i - 1].is(">>") ||
            def.body[i - 1].is(")") || def.body[i - 1].is("]") ||
            def.body[i - 1].is(":]") ||
            (def.body[i - 1].id() && !keyword(def.body[i - 1].text))))) ||
        (tok.id() && !keyword(tok.text) && !is_tparam(tok.text) &&
         !is_local(tok.text, i) && i + 1 < body_end &&
         def.body[i + 1].is("::"))) {
      string ns_path;
      size_t k = i;
      if (tok.is("::")) {
        ns_path = "::";
        k = i + 1;
      } else {
        auto resolved = resolve_ns(tok.text);
        if (resolved.empty()) {
          // Class or dependent qualifier: skip the entire chain.
          k = i;
          while (k + 1 < body_end && def.body[k + 1].is("::")) {
            k += 2;
            if (k < body_end && def.body[k].is("template"))
              ++k;
          }
          i = k;
          continue;
        }
        ns_path = std::move(resolved);
        k = i + 2;
      }
      while (k < body_end) {
        if (def.body[k].is("template"))
          ++k;
        if (k == body_end || !def.body[k].id() || keyword(def.body[k].text))
          break;
        auto &seg = def.body[k];
        string full =
            ns_path == "::" ? "::" + seg.text : ns_path + "::" + seg.text;
        if (k + 1 < body_end && def.body[k + 1].is("::")) {
          auto nested = resolve_ns(full);
          if (!nested.empty()) {
            ns_path = std::move(nested);
            k += 2;
            continue;
          }
          if (!exists_qualified(full, seg.loc))
            diagnostic(seg.loc, "use of undeclared identifier '" + full + "'",
                       "E.lookup.name");
          k += 2;
          // Skip the rest of a class/dependent nested-name chain.
          while (k < body_end && (def.body[k].id() || def.body[k].is("::") ||
                                  def.body[k].is("template")))
            ++k;
          if (k > i)
            k -= 1;
          break;
        }
        if (!exists_qualified(full, seg.loc))
          diagnostic(seg.loc, "use of undeclared identifier '" + full + "'",
                     "E.lookup.name");
        break;
      }
      i = k;
      continue;
    }
    if (!tok.id() || keyword(tok.text) || tok.template_parameter ||
        tok.text.starts_with("__") || tok.is("true") || tok.is("false") ||
        tok.is("nullptr") || tok.is("this") || tok.is(unqualified(def.name)) ||
        is_tparam(tok.text) || is_local(tok.text, i) ||
        std::ranges::any_of(local_scopes, &LocalScope::opaque))
      continue;
    // Skip C++20 unqualified template-id calls (P0846R0 ADL template calls).
    if (i + 1 < body_end && def.body[i + 1].is("<")) {
      int angles = 1;
      size_t k = i + 2;
      for (; k < body_end && angles; ++k) {
        if (def.body[k].is("<"))
          ++angles;
        else if (def.body[k].is(">"))
          --angles;
        else if (def.body[k].is(">>"))
          angles -= 2;
        else if (def.body[k].is(";"))
          break;
      }
      if (angles == 0 && k < body_end && def.body[k].is("("))
        continue;
      if (angles == 0)
        continue;
    }
    if (i + 1 < body_end && def.body[i + 1].is("(")) {
      auto rp = match_delim(i + 1, "(", ")");
      if (rp == body_end || !nondep_args(i + 1, rp))
        continue;
    }
    if (enclosing && (enclosing->unresolved_base ||
                      std::ranges::any_of(enclosing->bases, [&](Record *base) {
                        return member_owner(base, tok.text, tok.loc) != nullptr;
                      })))
      continue;
    if (!exists_name(tok.text, tok.loc))
      diagnostic(tok.loc, "use of undeclared identifier '" + tok.text + "'",
                 "E.lookup.name");
  }
}

namespace {
// [dcl.spec.auto] Only a parameter's type can introduce a placeholder.
// In auto (*p)() -> R the first auto introduces the trailing return
// type. A default argument or a nested expression can have its own auto.
std::optional<size_t> parameter_placeholder(std::span<const Token> form) {
  std::optional<size_t> result;
  TemplateNesting nesting;
  for (size_t i = 0; i < form.size(); ++i) {
    auto &t = form[i];
    if (nesting.top_level()) {
      if (t.is("="))
        break;
      if (t.is("decltype") && i + 3 < form.size() && form[i + 1].is("(") &&
          form[i + 2].is("auto") && form[i + 3].is(")"))
        fail(t.loc, "decltype(auto) cannot declare a function parameter",
             "E.template.placeholder");
      if (t.is("auto"))
        result = i;
      if (t.is("->"))
        result.reset();
    }
    nesting.advance(t, form.first(i));
  }
  return result;
}
// [dcl.meaning] Extra parentheses around the declarator-id do not
// belong to either the return type or the parameter-declaration-clause.
// Recognize only that part, leaving (*p), (&f(T)) and other grouped
// declarators to the normal pointer and reference handling.
struct DeclaratorParens {
  size_t open = 0, close = 0, depth = 0;

  size_t before(size_t end) const { return end == close + depth ? close : end; }
};

DeclaratorParens declarator_parens(std::span<const Token> ts, size_t start) {
  size_t first = start;
  while (first < ts.size() && ts[first].is("("))
    ++first;
  size_t depth = first - start;
  bool name = false, op = false;
  TemplateNesting nesting;
  size_t i = first;
  for (; i < ts.size(); ++i) {
    auto &t = ts[i];
    if (nesting.top_level()) {
      if (t.is(")"))
        break;
      if (t.is("operator"))
        op = true;
      if (t.is(";") || t.is("{"))
        return {};
      if (t.id()) {
        if (name && !op)
          return {};
        name = true;
      } else if (t.is("::"))
        name = false;
      else if (!op && (!name || !t.is("<")))
        return {};
    }
    nesting.advance(t, ts.subspan(first, i - first));
  }
  if (!name || i + depth >= ts.size())
    return {};
  for (size_t j = 0; j < depth; ++j)
    if (!ts[i + j].is(")"))
      return {};
  return {start, i, depth};
}
} // namespace

void Parser::invent_parameters(Template &def, size_t body) {
  if (def.record || def.variable || def.alias)
    return;
  auto &tokens = def.body;
  auto name = unqualified(def.name);
  // The saved function signature has a single name token immediately
  // followed by its parameter list. Declarator attributes appertain to
  // the same function as prefix attributes. Preserve their source sites.
  for (size_t i = 0; i + 2 < tokens.size(); ++i)
    if (tokens[i].is(name) && tokens[i + 1].is("[") && tokens[i + 2].is("[")) {
      size_t end = i + 1;
      while (end + 1 < tokens.size() && tokens[end].is("[") &&
             tokens[end + 1].is("["))
        end = specifier_end(tokens, end);
      if (end < tokens.size() && tokens[end].is("("))
        std::rotate(tokens.begin(), tokens.begin() + i + 1,
                    tokens.begin() + end);
      break;
    }
  for (size_t i = 0; i + 1 < tokens.size(); ++i)
    if (tokens[i].is(name) &&
        i + 1 + def.conversion_type.size() < tokens.size() &&
        tokens[i + 1 + def.conversion_type.size()].is("(")) {
      i += def.conversion_type.size();
      // Check non-dependent restrictions even for an unused template.
      // Pack expansions in a template-id do not make the object a pack.
      size_t end = i + 2;
      int nesting = 1;
      for (; end < tokens.size() && nesting; ++end) {
        if (tokens[end].is("("))
          ++nesting;
        else if (tokens[end].is(")"))
          --nesting;
      }
      if (nesting)
        diagnostic(tokens[i].loc, "unclosed function parameter list");
      auto forms = split_arguments(
          Tokens(tokens.begin() + i + 2, tokens.begin() + end - 1));
      // [dcl.fct.def.general] A by-value parameter or result whose
      // class is already fixed must be complete at the definition.
      // An incomplete class is permitted in a declaration or under
      // indirection. Leave dependent declarators for substitution.
      if (body && !def.owner && !def.friend_class && !owner &&
          !def.constructor && def.conversion_type.empty()) {
        auto require_complete = [&](std::span<const Token> spec,
                                    bool parameter) {
          bool tag = false;
          size_t n = 0;
          while (n < spec.size() &&
                 (spec[n].is("inline") || spec[n].is("static") ||
                  spec[n].is("constexpr") || spec[n].is("consteval") ||
                  spec[n].is("extern") || spec[n].object_qualifier()))
            ++n;
          if (n < spec.size() && (spec[n].is("class") || spec[n].is("struct") ||
                                  spec[n].is("union"))) {
            ++n;
            tag = true;
          }
          if (n == spec.size() || !spec[n].id() || keyword(spec[n].text))
            return;
          auto &id = spec[n++];
          if (std::ranges::find(def.params, id.text, &TemplateParam::name) !=
              def.params.end())
            return;
          while (n < spec.size() && spec[n].object_qualifier())
            ++n;
          if (parameter && n < spec.size() && spec[n].id() &&
              !keyword(spec[n].text))
            ++n;
          if (n != spec.size() && !(parameter && spec[n].is("=")))
            return;
          auto type =
              lookup_type(id.text, false, &id.loc,
                          tag ? LookupKind::TypeOnly : LookupKind::Ordinary);
          if (type && type->object() && !type->record->complete &&
              !ctx.pending_classes.contains(type->plain) &&
              !ctx.pending_member_classes.contains(type->plain))
            diagnostic(id.loc,
                       "incomplete class type '" + id.text +
                           "' in function definition",
                       "E.type.incomplete");
        };
        require_complete(std::span(tokens).first(i), false);
        for (auto &form : forms)
          require_complete(form, true);
      }
      vector<std::pair<size_t, bool>> placeholders;
      size_t first = i + 2;
      for (auto &form : forms) {
        if (auto index = parameter_placeholder(form))
          placeholders.emplace_back(first + *index, expands_parameter(form));
        first += form.size() + 1;
        if (auto attr = strip_parameter_attributes(form))
          since(26, attr, "[[indeterminate]]");
        // A parameter of a nested function type cannot introduce a
        // template parameter of the enclosing function or lambda.
        if (std::ranges::find(form, "auto", &Token::text) != form.end())
          if (auto callback = FunctionPattern::parse(form))
            for (auto &param : callback->parameters)
              if (auto index = parameter_placeholder(param))
                diagnostic(param[*index].loc,
                           "placeholder parameter in a function type",
                           "E.template.placeholder");
        if (auto id = parameter_id(form); id < form.size())
          check_template_binding(def, form[id]);
      }
      check_definition_names(def, forms, body ? body : end,
                             body && body != end);
      if (is_storage_operator(name)) {
        auto dependent = [&](const Token &t) {
          return t.is("auto") ||
                 std::ranges::any_of(def.params, [&](const TemplateParam &p) {
                   return p.name == t.text;
                 });
        };
        if (forms.size() < 2 ||
            (forms.size() == 2 && forms.back().size() == 1 &&
             forms.back()[0].is("...")) ||
            std::any_of(tokens.begin(), tokens.begin() + i, dependent) ||
            std::ranges::any_of(forms.front(), dependent))
          diagnostic(tokens[i].loc,
                     "storage operator templates require a non-dependent "
                     "result and first parameter and at least two parameters",
                     "E.allocation.template");
      }
      for (auto &form : forms) {
        if (form.empty() || !form.front().is("this"))
          continue;
        auto loc = form.front().loc;
        since(23, loc, "explicit object parameter");
        if (&form != &forms.front())
          diagnostic(loc, "explicit object parameter must be first",
                     "E.object.position");
        if (!def.owner || def.constructor)
          diagnostic(loc,
                     "explicit object parameter requires a member function",
                     "E.object.context");
        def.explicit_object = true;
        if (std::any_of(tokens.begin(), tokens.begin() + i,
                        [](const auto &t) {
                          return t.is("static") || t.is("virtual");
                        }) ||
            (end < tokens.size() &&
             (tokens[end].is("&") || tokens[end].is("&&") ||
              tokens[end].is("const") || tokens[end].is("volatile"))))
          diagnostic(loc,
                     "invalid qualifier for explicit object member function",
                     "E.object.qualifier");
        int depth = 0;
        for (const auto &t : form) {
          if (!depth && (t.is("...") || t.is("=")))
            diagnostic(loc,
                       "an explicit object parameter cannot have a default "
                       "argument or be a pack",
                       "E.object.parameter");
          if (t.is("(") || t.is("<") || t.is("["))
            ++depth;
          if (t.is(")") || t.is(">") || t.is("]"))
            --depth;
          if (t.is(">>"))
            depth -= 2;
        }
      }
      size_t removed = 0;
      for (auto [index, pack] : placeholders) {
        i = index - removed;
        auto &t = tokens[i];
        t.text = "__cf_auto_" + to_string(def.params.size());
        t.template_parameter = true;
        def.params.push_back({t.text, true, pack});
        // The type-constraint belongs to the invented parameter,
        // not to the spelling of its instantiated function parameter.
        size_t last = i;
        if (tokens[last - 1].is(">") || tokens[last - 1].is(">>")) {
          int angles = 0;
          do {
            auto &token = tokens[--last];
            if (token.is("<"))
              --angles;
            if (token.is(">") || token.is(">>"))
              angles += token.is(">>") ? 2 : 1;
          } while (last && angles);
        }
        if (last && tokens[last - 1].id()) {
          size_t start = last - 1;
          while (start >= 2 && tokens[start - 1].is("::") &&
                 tokens[start - 2].id())
            start -= 2;
          if (start && tokens[start - 1].is("::"))
            --start;
          string prefix;
          for (size_t j = start; j < last; ++j)
            prefix += tokens[j].text;
          if (concept_parameter(def, prefix) || concept_name(prefix)) {
            add_constraint(def,
                           applied_constraint(Tokens(tokens.begin() + start,
                                                     tokens.begin() + i),
                                              t, pack));
            tokens.erase(tokens.begin() + start, tokens.begin() + i);
            removed += i - start;
          }
        }
      }
      break;
    }
}
namespace {
// Check the syntax before expansion. Even an empty pack needs the
// C++26 grammar. A friend function's parameters and template arguments
// can contain commas and ellipses in all language modes.
const Token *friend_list(const Tokens &ts, size_t start) {
  int depth = 0, angles = 0;
  for (auto i = start + 1; i < ts.size(); ++i) {
    auto &t = ts[i];
    if (t.is("(") || t.is("[") || t.is("[:"))
      ++depth;
    else if (t.is(")") || t.is("]") || t.is(":]"))
      --depth;
    else if (!depth) {
      if (t.is(";") || t.is("{") || t.is("operator") || t.is("requires"))
        break;
      if (t.is("<"))
        ++angles;
      else if (angles && (t.is(">") || t.is(">>")))
        angles -= t.is(">>") && angles > 1 ? 2 : 1;
      else if (!angles &&
               (t.is(",") || (t.is("...") && i + 1 < ts.size() &&
                              (ts[i + 1].is(";") || ts[i + 1].is(",")))))
        return &t;
    }
  }
  return nullptr;
}
} // namespace
void Template::capture_lookup(unsigned epoch) {
  definition_point = epoch;
  // Nested patterns retain the lookup point of their enclosing template.
  std::unordered_set<string_view> parameters;
  for (auto &param : params)
    parameters.insert(param.name);
  auto stamp = [&](Tokens &part) {
    for (auto &token : part) {
      if (!token.lookup_epoch)
        token.lookup_epoch = epoch;
      if (token.id() && parameters.contains(token.text))
        token.template_parameter = true;
    }
  };
  stamp(body);
  stamp(constraint);
  stamp(trailing);
  stamp(conversion_type);
  for (auto &param : params)
    stamp(param.fallback);
}

void Parser::template_decl(bool external, DeclarationAttributes prefix_attrs) {
  auto prefix = pos;
  bool abbreviated = !external && !is("template");
  auto loc = abbreviated ? peek().loc : need("template").loc;
  if (c_link && !owner && (abbreviated || is("<")))
    diagnostic(loc, "a template cannot have C language linkage",
               "E.linkage.template");
  auto action = Instantiation::Implicit;
  if (!abbreviated && !is("<")) {
    if (owner || fn || is("["))
      diagnostic(loc, "invalid explicit instantiation",
                 "E.template.instantiation");
    action = external ? Instantiation::Declaration : Instantiation::Definition;
    if (is("class") || is("struct") || is("union")) {
      instantiate_record(action, loc);
      return;
    }
  } else if (external)
    diagnostic(loc, "extern template requires an explicit instantiation",
               "E.template.instantiation");
  auto &def = ctx.templates.emplace_back();
  def.scope = scope_name();
  def.first_declaration = ++ctx.declarations.epoch;
  def.loc = loc;
  def.owner = owner;
  def.access = member_access;
  if (owner && !owner->complete)
    def.declared_at = ++owner->declaration_count;
  if (owner)
    def.environment = scopes;
  unsigned heads = 0;
  if (!abbreviated && action == Instantiation::Implicit) {
    template_parameters(def);
    if (!owner && def.params.empty()) {
      heads = 1;
      while (is("template") && is("<", 1) && is(">", 2)) {
        pos += 3;
        ++heads;
      }
      if (is("template") && is("<", 1)) {
        auto saved = pos;
        ++pos;
        template_parameters(def);
        if (def.params.empty())
          pos = saved;
      }
    }
  }
  // A requires-clause belongs to the head even when the declaration
  // that follows it grants template friendship.
  if (is("requires"))
    add_constraint(def, requires_clause());
  if (owner && is("friend"))
    if (auto separator = friend_list(tokens, pos))
      diagnostic(separator->loc, "a template can declare only one friend type",
                 "E.friend.type");
  if (owner && is("friend") && friend_type(*owner, &def)) {
    // An introduced primary retains this node. Resolving a qualified
    // name can also have appended other declarations while parsing.
    if (!def.record && &ctx.templates.back() == &def)
      ctx.templates.pop_back();
    return;
  }
  size_t start = pos, omit = 0, omitted = 0;
  size_t body_start = 0;
  size_t qualifier = 0, qualifier_size = 0;
  DeclaratorParens parens;
  bool qualified_member = false;
  // Token removal also folds operator-function-ids such as operator[] into
  // one token. Only a written template argument list (including <>) rules
  // out specializing an ordinary member of a class template.
  bool function_template_id = false;
  std::optional<string> qualified_friend;
  Record *friend_owner = nullptr;
  bool abbreviated_member = false;
  // A namespace-qualified specialization can be written in an enclosing
  // namespace. Resolve the template-id here, then replay the declaration
  // without its qualifier in the scope of the selected primary template.
  auto qualified_specialization = [&](size_t first, size_t last,
                                      const string &name) {
    for (auto &path : paths(name)) {
      auto found = ctx.generic.find(path);
      if (found == ctx.generic.end())
        continue;
      for (auto primary : found->second) {
        if (primary->partial || primary->variable != def.variable ||
            primary->record != def.record)
          continue;
        // A static data member template can be partially or explicitly
        // specialized at namespace scope. Resolve its class just as for
        // a member class template, retaining the original access.
        if (primary->owner && !def.record && !def.variable &&
            !def.params.empty())
          continue;
        if (!encloses_namespace(primary->scope))
          diagnostic(loc, "specialization outside an enclosing namespace",
                     "E.template.scope");
        def.name = path;
        if (primary->owner) {
          if (def.record || def.variable) {
            def.scope = primary->scope;
            def.owner = primary->owner;
            def.access = primary->access;
            qualifier = first - start;
            qualifier_size = last - first;
            return;
          }
          // Replay a member declarator with its class qualifier intact.
          // This also puts the parameter list in the scope of the class.
          qualified_member = true;
          def.partial = function_template_id;
          return;
        }
        def.scope = primary->scope;
        if (!def.variable && !def.record && def.params.empty()) {
          // Keep the written lookup context. An initial path through a
          // using-declaration or an inline namespace cannot select the
          // winning function template before deduction.
          auto written = scope_of(name);
          def.scope =
              written.empty()
                  ? module_prefix()
                  : namespace_target(written, loc).value_or(scope_of(path));
        }
        qualifier = first - start;
        qualifier_size = last - first;
        return;
      }
    }
    diagnostic(loc, "no primary template for '" + name + "'",
               "E.template.specialization");
  };
  // Dependent annotations remain unevaluated. Declaration attributes
  // already constrain the first declaration of an unused template.
  auto skip_attributes = [&](DeclarationAttributes *attributes = nullptr) {
    while (is("[") && is("[", 1)) {
      auto list = group("[", "]");
      if (!attributes || list.size() < 3 || list[1].is("using"))
        continue;
      list.pop_back();
      list.erase(list.begin());
      DeclarationAttributes seen;
      for (auto &entry : split_arguments(list)) {
        if (entry.empty() || (entry.size() > 1 && entry[1].is("::")))
          continue;
        auto &attr = entry.front();
        if (attr.is("indeterminate"))
          since(26, attr.loc, "[[indeterminate]]");
        if (attr.is("noreturn") || attr.is("no_unique_address") ||
            attr.is("indeterminate"))
          seen.add(attr, entry.size() > 1 ? entry[1] : eof,
                   ctx.opt.dialect.year);
      }
      if (seen.no_return)
        attributes->no_return = seen.no_return;
      if (seen.no_unique_address)
        attributes->no_unique_address = seen.no_unique_address;
      if (seen.indeterminate)
        attributes->indeterminate = seen.indeterminate;
    }
  };
  skip_attributes(&prefix_attrs);
  // Retain a second template-head for replay in the enclosing class.
  // Scan the declarator after that head, so a parenthesized constraint
  // cannot be mistaken for a parameter list.
  const auto inner = pos;
  if (!owner && !def.params.empty() && is("template") && is("<", 1)) {
    ++pos;
    template_args();
    if (is("requires"))
      requires_clause();
    skip_attributes();
  }
  def.record = !abbreviated && (is("struct") || is("class") || is("union"));
  // An elaborated type can also begin the result type of a function
  // template or the declared type of a variable template.
  size_t dependent_member = 0;
  if (def.record && !is("alignas", 1) && !is("[", 1) &&
      !is("__attribute__", 1) && !is("__attribute", 1) &&
      !(ctx.opt.target.windows_x64() && is("__declspec", 1))) {
    auto saved = pos++;
    take("::");
    while (peek().id()) {
      auto component = pos++;
      if (is("<"))
        template_args();
      if (!take("::")) {
        // X<T>::Nested names a member of a pattern. Resolving the
        // qualifier now would try to instantiate X with unbound T.
        if (!owner && !def.params.empty() && component + 1 == pos &&
            component > saved + 1 &&
            std::ranges::any_of(
                std::span(tokens).subspan(saved + 1, component - saved - 1),
                [&](const Token &t) {
                  return t.id() && std::ranges::find(def.params, t.text,
                                                     &TemplateParam::name) !=
                                       def.params.end();
                }))
          dependent_member = component;
        break;
      }
      take("template");
    }
    def.record = is("{") || is(":") || is("final") || is(";") || is("[");
    pos = saved;
  }
  if (pos != inner && !dependent_member)
    def.record = false;
  def.alias = pos == inner && is("using");
  string raw_name;
  size_t member_qual = 0, member_qual_size = 0;
  if (def.record || def.alias) {
    pop();
    // Check nondependent declaration attributes even if the class
    // is never instantiated. Leave alignments and annotations in the
    // captured class-head until the specialization has bindings.
    Spec head;
    skip_attributes(def.record ? &head.attrs : nullptr);
    while (def.record &&
           (is("alignas") || is("__attribute__") || is("__attribute") ||
            (ctx.opt.target.windows_x64() && is("__declspec")))) {
      if (auto count = gnu_packed(std::span(tokens).subspan(pos)))
        pos += count;
      else if (take("alignas"))
        group("(", ")");
      else if (is("__declspec"))
        windows_declspec(head, true, true);
      else
        diagnostic(peek().loc, "unsupported class attribute", "E.attribute");
      skip_attributes(&head.attrs);
    }
    if (def.record)
      head.attrs.check(DeclTarget::Record);
    auto first = pos;
    string name;
    if (def.record && dependent_member) {
      pos = dependent_member;
      name = identifier().text;
      if (is(";"))
        diagnostic(
            loc,
            "out-of-class declaration of a member class must be a definition",
            "E.member.definition");
      qualified_member = true;
    } else {
      bool prev_decl = specialization_declarator;
      if (!owner && def.record && heads > 0)
        specialization_declarator = true;
      struct RestoreDecl {
        bool &slot;
        bool prev;
        ~RestoreDecl() { slot = prev; }
      } restore_decl{specialization_declarator, prev_decl};
      Qualifier target;
      name = qualified_id(false, nullptr, nullptr, &target);
      // [temp.mem] A qualified member class template definition still
      // belongs to the class that declared it. Replay in its scope just
      // like a member function template, even for a non-dependent owner.
      if (!owner && def.record && !heads && !def.params.empty() && !is("<") &&
          target.type && target.type->object()) {
        if (is(";"))
          diagnostic(
              loc,
              "out-of-class declaration of a member class must be a definition",
              "E.member.definition");
        qualified_member = true;
      }
    }
    raw_name = name;
    if (pos > first + 1) {
      member_qual = first - start;
      member_qual_size = (pos - 1) - first;
    }
    check_template_binding(def, tokens[pos - 1]);
    def.name = qualify(name);
    if (def.record && is("<")) {
      def.partial = true;
      if (!owner && pos > first + 1)
        qualified_specialization(first, pos - 1, name);
      omit = pos - start;
      def.pattern = template_args();
      omitted = pos - start - omit;
    }
    def.forward = def.record && is(";");
    if (def.alias) {
      // [dcl.typedef] Reject a defining tag on the right of an alias
      // template before delaying its dependent operands. Only inspect
      // the leading specifiers: braces in template arguments, decltype
      // and lambda bodies do not define the aliased type.
      auto saved = pos;
      skip_attributes();
      if (take("=")) {
        skip_attributes();
        while (take("const") || take("volatile"))
          skip_attributes();
        if (is("class") || is("struct") || is("union") || is("enum")) {
          auto key = pop();
          if (key.is("enum") && (is("class") || is("struct")))
            pop();
          skip_attributes();
          while (take("alignas") ||
                 (ctx.opt.target.windows_x64() && take("__declspec"))) {
            group("(", ")");
            skip_attributes();
          }
          if (peek().id())
            pop();
          if (is("{") || is(":") || is("final"))
            diagnostic(key.loc, "an alias template cannot define a type",
                       "E.alias.definition");
        }
      }
      pos = saved;
    }
    while (!is(";")) {
      if (is("{")) {
        body_start = pos - start - omitted - qualifier_size;
        group("{", "}");
      } else
        pop();
    }
    need(";");
  } else {
    size_t match = pos;
    size_t before_attributes = 0, after_attributes = 0;
    size_t last_open = 0, last_end = 0;
    vector<Tokens> last_args;
    auto variable_name = [&](size_t end) {
      def.variable = true;
      match = end - 1;
      if (last_end == end && last_open > start) {
        match = last_open - 1;
        def.partial = true;
        omit = last_open - start;
        def.pattern = std::move(last_args);
        omitted = last_end - last_open;
      }
    };
    vector<std::pair<size_t, size_t>> qualifier_ids;
    while (!is(";") && !is("{") && !is("=")) {
      if (parens.depth && pos == parens.close) {
        pos += parens.depth;
        continue;
      }
      if (owner && is("virtual"))
        diagnostic(peek().loc, "a member function template cannot be virtual",
                   "E.template.virtual");
      if (ctx.opt.target.windows_x64() && is("__declspec")) {
        Spec spec;
        windows_declspec(spec, false, true);
        continue;
      }
      if (take("alignas")) {
        group("(", ")");
        continue;
      }
      if (is("[") && is("[", 1)) {
        before_attributes = pos;
        skip_attributes();
        after_attributes = pos;
        continue;
      }
      if ((owner || (pos > start && tokens[pos - 1].is("::"))) &&
          is("operator") && (peek(1).id() || is("::", 1) || is("[:", 1)) &&
          !is("new", 1) && !is("delete", 1) && !is("co_await", 1)) {
        match = pos++;
        auto first = pos;
        while (!done() && !is("(") && !is(";") && !is("{")) {
          if (is("decltype") && is("(", 1)) {
            pop();
            group("(", ")");
          } else if (is("[:"))
            group("[:", ":]");
          else if (is("<"))
            template_args();
          else
            pop();
        }
        if (!is("(") || first == pos)
          error("expected conversion-type-id and parameter list");
        def.conversion_type.assign(tokens.begin() + first,
                                   tokens.begin() + pos);
        break;
      }
      if (is("operator") &&
          (peek(1).kind == Kind::Punct || peek(1).kind == Kind::String ||
           is("new", 1) || is("delete", 1) || is("co_await", 1))) {
        // Store the full operator-function-id as one name, just as
        // for the synthesized call operator of a generic lambda.
        match = pos;
        auto id = operator_id();
        tokens[match].text = std::move(id);
        // Drop the rest of the spelling only in the saved template
        // body. Erasing here would shift every following declaration
        // in the translation unit for each operator template.
        omit = match + 1 - start;
        if (is("<")) {
          if (!def.params.empty())
            diagnostic(tokens[match].loc,
                       "function templates cannot be partially specialized",
                       "E.template.specialization");
          def.pattern = template_args();
          def.partial = true;
        }
        omitted = pos - match - 1;
        if (parens.depth && pos == parens.close)
          pos += parens.depth;
        if (!is("("))
          error("expected parameter list after operator-function-id");
        break;
      }
      // Parentheses in a template-id belong to its arguments, not
      // the declarator. In particular, a partial variable template
      // specialization may have a function type as its pattern.
      if (is("<") && pos > start && tokens[pos - 1].id()) {
        last_open = pos;
        last_args = template_args();
        last_end = pos;
        // A grouped pointer or reference declarator, e.g. (*p<int>)(T)
        // or (&a<int>)[N], ends its template-id inside the parentheses.
        if (match > start && match + 1 == last_open && is(")")) {
          variable_name(pos);
          break;
        }
        if (is("::"))
          qualifier_ids.emplace_back(last_open - 1, last_end);
        continue;
      }
      if (is("[") && pos > start && !is("[", 1) &&
          (tokens[parens.before(pos) - 1].id() ||
           (last_end == parens.before(pos) && last_open > start))) {
        // The template-id precedes the array bounds in both a
        // specialization and an explicit instantiation.
        variable_name(parens.before(pos));
        while (is("["))
          group("[", "]");
        break;
      }
      if (is("(")) {
        if (!parens.depth && pos > start && !tokens[pos - 1].is("decltype") &&
            !tokens[pos - 1].is("explicit")) {
          auto wrapped = declarator_parens(tokens, pos);
          if (wrapped.depth) {
            size_t suffix = wrapped.close + wrapped.depth;
            const auto &prev = tokens[pos - 1];
            // In T f(U), f is the name. A variable such as T (v) = 1
            // requires a type before the opening parenthesis.
            bool variable = tokens[suffix].is("=") || tokens[suffix].is("{") ||
                            tokens[suffix].is(";") || tokens[suffix].is("[");
            if (tokens[suffix].is("(") ||
                (variable &&
                 (prev.is("*") || prev.is("&") || prev.is("&&") ||
                  prev.is(")") || keyword(prev.text) ||
                  std::ranges::any_of(def.params, [&](const auto &p) {
                    return p.type && prev.is(p.name);
                  })))) {
              if (tokens[suffix].is("[") && suffix + 1 < tokens.size() &&
                  tokens[suffix + 1].is("["))
                diagnostic(tokens[suffix].loc,
                           "attribute cannot follow a parenthesized declarator",
                           "E.decl.attribute");
              parens = wrapped;
              pos += parens.depth;
              continue;
            }
          }
        }
        // A parenthesized ptr-declarator can contain the function name
        // and its parameters. In T (&f(U))[N] the first '(' belongs to
        // the return type. Keep both suffixes for the declarator parser.
        if (pos > start && !tokens[pos - 1].is("decltype") &&
            !tokens[pos - 1].is("explicit") &&
            (is("&", 1) || is("&&", 1) || is("*", 1))) {
          size_t next = 2;
          while (is("const", next) || is("volatile", next) || is("*", next) ||
                 is("&", next) || is("&&", next))
            ++next;
          if (is("(", next) && declarator_parens(tokens, pos + next).depth) {
            pos += next;
            continue;
          }
          if (peek(next).id() &&
              (is("(", next + 1) || is(")", next + 1) || is("<", next + 1))) {
            pos += next;
            match = pos++;
            if (is(")")) {
              def.variable = true;
              break;
            }
            if (is("("))
              break;
            continue;
          }
        }
        auto end =
            parens.before(pos == after_attributes ? before_attributes : pos);
        auto direct_initializer = [&] {
          if (abbreviated || (owner && !external_member) || is(")", 1) ||
              is("...", 1))
            return false;
          ++pos;
          bool init = !parameter_clause(&def);
          --pos;
          return init;
        };
        // An explicit specialization can spell its function template-id
        // immediately before the parameter list. Keep those arguments for
        // deduction instead of consuming the parameter list as a group.
        if (last_end == end && last_open > start + 1) {
          def.variable = direct_initializer();
          if (!def.variable && !def.params.empty())
            diagnostic(tokens[last_open - 1].loc,
                       "function templates cannot be partially specialized",
                       "E.template.specialization");
          match = last_open - 1;
          def.pattern = std::move(last_args);
          def.partial = true;
          omit = last_open - start;
          omitted = last_end - last_open;
          if (pos == after_attributes) {
            pos = before_attributes;
            skip_attributes(&prefix_attrs);
          }
          break;
        }
        if (end > start && tokens[end - 1].id() &&
            tokens[end - 1].text != "decltype" &&
            !tokens[end - 1].is("explicit")) {
          if (pos == after_attributes) {
            pos = before_attributes;
            skip_attributes(&prefix_attrs);
          }
          match = end - 1;
          def.variable = direct_initializer();
          break;
        }
        group("(", ")");
        continue;
      }
      pop();
    }
    if (!is("(") && !def.variable) {
      if (pos == start)
        error("expected template name");
      auto end =
          parens.before(pos == after_attributes ? before_attributes : pos);
      variable_name(end);
    }
    if (!tokens.at(match).id())
      error("expected template name");
    function_template_id = def.partial;
    auto first = match;
    if (first > start && tokens[first - 1].is("~"))
      --first;
    if (!owner && !abbreviated && def.params.empty() && !def.variable &&
        match >= start + 2 && tokens[match - 1].is("::") &&
        tokens[match - 2].id() && !keyword(tokens[match - 2].text))
      def.partial = true;
    // In A<T>::B::f<U> the template-id to the left of :: belongs to
    // the class. Keep the whole nested-name-specifier for the declarator.
    auto qualifier_start = first;
    if (!owner && def.partial)
      while (qualifier_start > start && tokens[qualifier_start - 1].is("::")) {
        --qualifier_start;
        if (def.variable && !qualifier_ids.empty() &&
            qualifier_ids.back().second == qualifier_start) {
          qualifier_start = qualifier_ids.back().first;
          qualifier_ids.pop_back();
          continue;
        }
        if (qualifier_start == start || !tokens[qualifier_start - 1].id() ||
            keyword(tokens[qualifier_start - 1].text))
          break;
        --qualifier_start;
      }
    bool class_id = qualifier_start > start && qualifier_start < first &&
                    (tokens[qualifier_start - 1].is(">") ||
                     tokens[qualifier_start - 1].is(">>"));
    // With two template-heads the final argument list belongs to a
    // member specialization of a dependent class. Replay it with the
    // inner head when the class arguments have been bound.
    bool dependent_variable = def.variable && def.partial &&
                              tokens[inner].is("template") &&
                              !def.params.empty();
    qualified_member =
        !owner && first > start && tokens[first - 1].is("::") &&
        (!def.partial || (!def.variable && class_id) || dependent_variable);
    if (qualified_member && dependent_variable)
      omitted = 0;
    if (qualified_member && def.params.empty() && !def.variable)
      def.partial = function_template_id;
    if (!owner && !qualified_member) {
      def.unit_local =
          ns.contains("__anonymous") ||
          std::any_of(tokens.begin() + start, tokens.begin() + match,
                      [](const Token &t) { return t.is("static"); });
      if (def.unit_local && exporting)
        diagnostic(loc, "cannot export a template with internal linkage",
                   "E.module.linkage");
    }
    if (owner && std::any_of(tokens.begin() + start, tokens.begin() + match,
                             [](const Token &t) { return t.is("friend"); })) {
      def.friend_class = owner;
      def.owner = nullptr;
      def.scope = ns;
      if (!def.variable && first > start && tokens[first - 1].is("::")) {
        // A qualified friend refers to an existing primary. Keep its
        // nested-name-specifier out of the dependent return type, including
        // when the owner is a specialization with nested template arguments.
        auto begin = first;
        while (begin > start && tokens[begin - 1].is("::")) {
          --begin;
          if (!qualifier_ids.empty() && qualifier_ids.back().second == begin) {
            begin = qualifier_ids.back().first;
            qualifier_ids.pop_back();
            if (begin > start && tokens[begin - 1].is("template"))
              --begin;
          } else if (begin > start && tokens[begin - 1].id() &&
                     !keyword(tokens[begin - 1].text))
            --begin;
          else
            break;
        }
        Qualifier target;
        auto saved = pos;
        pos = begin;
        auto prior = std::exchange(friend_class, owner);
        auto name = qualified_id(false, nullptr, nullptr, &target);
        friend_class = prior;
        pos = saved;
        auto scope = scope_of(name);
        if (target.type) {
          if (!target.type->object())
            diagnostic(loc, "invalid class in friend declaration",
                       "E.friend.function");
          friend_owner = target.type->record;
          scope = friend_owner->name;
        } else if (!scope.empty()) {
          auto space = namespace_target(scope, loc);
          if (!space)
            diagnostic(
                loc, "unknown namespace '" + scope + "' in friend declaration",
                "E.friend.function");
          scope = *space;
        }
        qualified_friend =
            (scope.empty() ? "" : scope + "::") + tokens[match].text;
        qualifier = begin - start;
        qualifier_size = first - begin;
      }
    }
    if (def.owner && !def.variable) {
      auto class_name = unqualified(owner->name);
      if (tokens[match].is(class_name.substr(0, class_name.find('<')))) {
        def.constructor = true;
        owner->has_constructor_template = true;
        owner->has_constexpr_constructor_template |= std::any_of(
            tokens.begin() + start, tokens.begin() + match, [](const Token &t) {
              return t.is("constexpr") || t.is("consteval");
            });
        tokens[match].text = class_name;
      }
    }
    if (!def.friend_class && !def.constructor)
      check_template_binding(def, tokens[match]);
    def.name = def.friend_class
                   ? (ns.empty() ? "" : ns + "::") + tokens[match].text
                   : qualify(tokens[match].text);
    if (def.variable)
      def.variable_id = match - start;
    if (!owner && !qualified_member && def.partial && match > start &&
        tokens[match - 1].is("::")) {
      auto saved = pos;
      pos = qualifier_start;
      Qualifier target;
      auto name = qualified_id(false, nullptr, nullptr, &target);
      pos = saved;
      // A typedef-name may denote a class specialization or one of its
      // ordinary nested classes. Retain the full declarator just as for
      // a written template-id. Signature matching also checks the number
      // of template heads and the enclosing namespace.
      if (!def.variable && def.params.empty() && target.type &&
          target.type->object()) {
        qualified_member = true;
        def.partial = function_template_id;
      } else
        qualified_specialization(qualifier_start, match, name);
    }
    bool deleted_constructor = false;
    if (qualified_member && !def.variable && is("(")) {
      auto params = group("(", ")");
      check_parameters(def, params);
      for (auto form : split_argument_views(params))
        if (parameter_placeholder(form)) {
          abbreviated_member = true;
          break;
        }
    }
    while (!is(";") && (def.variable || (!is("{") && !is("try")))) {
      if (def.constructor && is("=") && peek(1).is("delete"))
        deleted_constructor = true;
      if ((def.constructor || qualified_member) && is(":")) {
        skip_ctor_initializers();
        break;
      }
      if (is("requires") && !def.variable) {
        // Keep trailing constraints in the declaration. Their scope
        // includes the function parameters and the implicit object.
        def.trailing = requires_clause();
      } else if (is("("))
        group("(", ")");
      else if (is("{"))
        group("{", "}");
      else
        pop();
    }
    if (def.constructor && !deleted_constructor)
      def.owner->has_provided_constructor_template = true;
    if (is("{"))
      body_start = pos - start - omitted - qualifier_size;
    if (is("{") || is("try"))
      skip_statement();
    else
      need(";");
  }
  prefix_attrs.check(def.kind() == TemplateKind::Function ? DeclTarget::Function
                                                          : DeclTarget::Other);
  def.no_return = prefix_attrs.no_return;
  def.body = Tokens(tokens.begin() + start, tokens.begin() + pos);
  bool full_class = def.record && def.partial && !owner && def.params.empty();
  if (def.record && ctx.opt.dialect.year < 26)
    for (size_t i = 0; i < def.body.size(); ++i)
      if (def.body[i].is("friend"))
        if (auto separator = friend_list(def.body, i))
          since(26, separator->loc, "friend type list");
  if (omitted)
    def.body.erase(def.body.begin() + omit, def.body.begin() + omit + omitted);
  if (qualifier_size)
    def.body.erase(def.body.begin() + qualifier,
                   def.body.begin() + qualifier + qualifier_size);
  if (parens.depth) {
    // Keep the source range used for ODR checks. The replayed declaration
    // and all signature consumers expect name, then parameter list.
    auto right = parens.close - start - omitted - qualifier_size;
    auto left = parens.open - start;
    def.body.erase(def.body.begin() + right,
                   def.body.begin() + right + parens.depth);
    def.body.erase(def.body.begin() + left,
                   def.body.begin() + left + parens.depth);
    if (body_start)
      body_start -= 2 * parens.depth;
  }
  if (def.variable && def.variable_id >= qualifier_size + parens.depth)
    def.variable_id -= qualifier_size + parens.depth;
  if (!full_class) {
    introduce_template_tags(def, body_start);
    def.capture_lookup(ctx.declarations.epoch);
  }
  bool static_specialization = qualified_member && def.variable &&
                               !def.partial && def.params.empty() && heads;
  // An enclosing class specialization may contribute empty heads
  // before the non-empty head of a member partial specialization.
  bool member_partial = !owner && (def.record || def.variable) && def.partial &&
                        !def.params.empty();
  if (heads && !def.params.empty() && !def.record && !member_partial)
    diagnostic(loc, "unexpected template<> head before a non-class template",
               "E.template.specialization");
  if (heads > 1 &&
      (def.alias || (def.variable && !def.partial && !static_specialization)))
    diagnostic(loc, "unexpected extra template<> head",
               "E.template.specialization");
  if (member_partial && heads != enclosing_template_heads(def.owner))
    diagnostic(loc,
               "wrong number of template<> heads for '" + def.name + "'",
               "E.template.specialization");
  if (!owner && def.record && !def.partial && def.params.empty() && heads > 0) {
    register_explicit_member_class(def, raw_name, heads, member_qual,
                                   member_qual_size);
    return;
  }
  if (action != Instantiation::Implicit && def.variable) {
    instantiate_variable(def, action);
    return;
  }
  if (action != Instantiation::Implicit && def.alias)
    diagnostic(loc, "unsupported explicit instantiation",
               "E.template.instantiation");
  // A concrete class specialization supplies the declaration of an
  // ordinary member. Bind it now, before the generic out-of-class
  // definition path tries to match an enclosing template-head.
  if (!owner && !abbreviated && def.params.empty() && !def.record &&
      !def.alias && (!def.variable || static_specialization)) {
    if (exporting && action == Instantiation::Implicit)
      diagnostic(loc, "an explicit specialization cannot be exported",
                 "E.module.export");
    Parser declaration(ctx, def.body);
    declaration.ns = def.scope;
    declaration.scopes = scopes;
    declaration.external_member = qualified_member && !def.variable;
    declaration.written_specialization = &def;
    declaration.specialization_heads = heads;
    declaration.specialization_declarator = true;
    declaration.written_instantiation = action;
    declaration.written_qualified = qualified_member || qualifier_size != 0;
    declaration.translation_unit();
    if (declaration.written_specialization)
      diagnostic(loc,
                 def.variable ? "expected a static data member specialization"
                              : "expected a function specialization",
                 "E.template.specialization");
    return;
  }
  // [temp.spec.partial] A partial specialization does not introduce
  // a new name. An unqualified template-id can find a primary through
  // an inline namespace, a using-declaration or a using-directive.
  // Publish the specialization under that primary's canonical name.
  if (!owner && !def.owner && !qualified_member && !qualifier_size &&
      def.partial && !def.params.empty() && (def.record || def.variable)) {
    auto id = unqualified(def.name);
    auto context = semantic_context();
    auto limit = definition_epoch();
    auto visible = [&](const string &path) {
      if (visible_template(path, limit) ||
          (ctx.names.contains(path) &&
           context.visible(ctx.declarations.types, path)))
        return true;
      return !def.record &&
             ((ctx.globals.contains(path) &&
               context.visible(ctx.declarations.objects, path)) ||
              (ctx.overloads.contains(path) &&
               !visible_functions(path, limit).empty()));
    };
    const Template *primary = nullptr;
    for (auto &path : namespace_paths(ns, id, false, visible, limit)) {
      auto group = ctx.generic.find(path);
      if (group == ctx.generic.end())
        continue;
      for (auto candidate : group->second) {
        if (candidate->partial || candidate->owner ||
            candidate->hidden_friend() || candidate->kind() != def.kind() ||
            context.hidden_header_name(path, candidate->first_declaration))
          continue;
        if (primary && primary != candidate)
          diagnostic(loc, "ambiguous primary template for '" + id + "'",
                     "E.lookup.ambiguous");
        primary = candidate;
      }
    }
    if (!primary)
      diagnostic(loc, "no primary template for '" + id + "'",
                 "E.template.specialization");
    if (!encloses_namespace(primary->scope))
      diagnostic(loc, "specialization outside an enclosing namespace",
                 "E.template.scope");
    def.name = primary->name;
    def.scope = primary->scope;
  }
  check_requirements(def, def.constraint, ctx.opt.dialect.year);
  check_requirements(def, def.trailing, ctx.opt.dialect.year);
  if ((qualified_member || def.record) && body_start)
    check_definition_names(def, {}, body_start, true);
  if (qualified_member &&
      member_definition(def, prefix, abbreviated_member, body_start))
    return;
  if (def.variable && !def.body.empty() && def.body.front().is("concept")) {
    def.is_concept = true;
    auto equal = std::ranges::find(def.body, "=", &Token::text);
    if (equal == def.body.end() || equal + 1 == def.body.end() - 1)
      diagnostic(loc, "missing concept definition", "E.constraint.definition");
    def.body.erase(def.body.begin(), equal + 1);
    def.body.pop_back();
    check_requirements(def, def.body, ctx.opt.dialect.year);
  }
  if (!def.constructor && !def.variable && !def.record && !def.alias &&
      def.body.size() >= 4) {
    Parser signature(ctx, def.body);
    if (signature.take("explicit") && signature.is("("))
      signature.group("(", ")");
    if (signature.take(unqualified(def.name)) && signature.is("(")) {
      signature.group("(", ")");
      def.guide = signature.is("->");
    }
  }
  invent_parameters(def, body_start);
  if (packed_class)
    expand_member_parameters(def);
  TemplateMatch::normalize_void_parameter(ctx, def);
  if (abbreviated && def.params.empty())
    diagnostic(loc, "invalid placeholder in a function parameter",
               "E.template.placeholder");
  if (qualified_friend) {
    // Preserve the grantor's lexical scope for signature types. Only the
    // declarator-id names the nominated namespace or class.
    def.name = *qualified_friend;
    def.owner = friend_owner;
    auto candidates = nominable_templates(def.name);
    auto context = semantic_context();
    auto epoch = definition_epoch();
    std::erase_if(candidates, [&](Template *t) {
      return t->hidden_friend() || t->partial || later_member(t) ||
             context.excluded(t->name, t, epoch);
    });
    Parser reference(ctx, {});
    reference.written_qualified = true;
    reference.owner = owner;
    reference.template_depth = template_depth;
    if (!reference.merge_redeclaration(def, candidates))
      diagnostic(loc, "no matching friend template '" + def.name + "'",
                 "E.friend.function");
    if (&ctx.templates.back() == &def)
      ctx.templates.pop_back();
    return;
  }
  if (def.record && !def.partial && !def.owner &&
      !ctx.unbound_class_templates.empty()) {
    if (auto hidden = ctx.unbound_class_templates.extract(def.name)) {
      // [class.friend] Keep the address granted friendship, but use
      // the namespace declaration's lookup epoch. Do this before any
      // type pattern can retain the address of this primary.
      auto &primary = *hidden.mapped();
      if ((class_template_key(primary) == "union") !=
              (class_template_key(def) == "union") ||
          !equivalent_heads(primary, def, this))
        diagnostic(def.loc,
                   "conflicting declaration of class template '" + def.name +
                       "'",
                   "E.template.redecl");
      primary = std::move(def);
      if (&ctx.templates.back() == &def)
        ctx.templates.pop_back();
      finish_template_declaration(primary, prefix, heads);
      return;
    }
  }
  finish_template_declaration(def, prefix, heads);
}

void Parser::finish_template_declaration(Template &def, size_t prefix,
                                         unsigned heads) {
  auto loc = def.loc;
  if (!def.owner && !def.partial && !def.friend_class) {
    resolve_parameter_defaults(ctx, def);
  }
  auto parse_partial_pattern = [&] {
    if (!def.partial || def.owner || def.params.empty() || def.pattern.empty())
      return;
    auto it = ctx.generic.find(def.name);
    const Template *primary = nullptr;
    if (it != ctx.generic.end()) {
      for (auto *cand : it->second) {
        if (cand->record == def.record && cand->variable == def.variable &&
            !cand->is_concept && !cand->partial && !cand->owner &&
            !cand->params.empty()) {
          primary = primary ? nullptr : cand;
          if (!primary)
            break;
        }
      }
    }
    // A partial specialization participates in the primary's candidate
    // set even when an importer bound the primary under a shorter path.
    if (primary && ctx.global_attachment(*primary) &&
        ModuleVisibility::relative(def.name) ==
            ModuleVisibility::relative(primary->name))
      def.name = primary->name;
    if (!primary || def.pattern.size() > primary->params.size())
      return;
    for (size_t i = def.pattern.size(); i < primary->params.size(); ++i)
      if (!primary->params[i].has_default())
        return;
    auto pp = std::make_shared<DependentPartial>();
    for (size_t i = 0; i < def.pattern.size(); ++i) {
      if (primary->params[i].pack || primary->params[i].template_params)
        return;
      if (primary->params[i].type) {
        auto dt = DependentType::parse(ctx, def, def.pattern[i]);
        if (!dt)
          return;
        pp->arguments.emplace_back(std::move(*dt));
      } else {
        auto dv = DependentValue::parse(ctx, def, def.pattern[i]);
        if (!dv)
          return;
        pp->arguments.emplace_back(std::move(dv));
      }
    }
    def.partial_pattern = std::move(pp);
  };
  if (def.record) {
    def.class_pattern = DependentClass::parse(ctx, def);
    if (def.class_pattern)
      parse_partial_pattern();
  }
  if (def.variable && !def.is_concept) {
    def.var_pattern = DependentVariable::parse(ctx, def);
    if (def.var_pattern)
      parse_partial_pattern();
  }
  if (!def.record && !def.alias && !def.variable && !def.guide &&
      !def.constructor)
    def.func_pattern = DependentFunction::parse(ctx, def);
  if (def.is_concept && !def.owner && !def.partial && !def.params.empty() &&
      def.constraint.empty() && def.trailing.empty())
    def.constraint_expr = DependentValue::parse(ctx, def, def.body);
  // Keep the written body for deduction and unsupported type-id forms.
  // Attributes and more complex heads still use declaration replay.
  if (def.alias && !def.owner && def.body.size() >= 5 &&
      def.body[0].is("using") && def.body[2].is("=") &&
      supported_template_parameters(def.params)) {
    auto rhs = std::span(def.body).subspan(3, def.body.size() - 4);
    if (auto type = DependentType::parse(ctx, def, rhs)) {
      def.alias_location = def.body.front().loc;
      def.alias_type = std::make_shared<DependentType>(std::move(*type));
    }
  }
  if ((def.class_pattern || def.alias_type || def.var_pattern ||
       def.func_pattern) &&
      !def.owner && (!def.partial || def.partial_pattern) &&
      !def.constraint.empty() &&
      (def.trailing.empty() ||
       (def.func_pattern && def.func_pattern->trailing_constraint)))
    def.constraint_expr = DependentValue::parse(ctx, def, def.constraint);
  if (def.partial && def.name == "std::type_order" &&
      ctx.opt.dialect.year >= 26)
    diagnostic(loc, "specialization of std::type_order is not allowed",
               "E.template.specialization");
  if (!def.partial &&
      (def.record || def.alias || (def.variable && !def.is_concept)))
    for (size_t i = 1; i < def.params.size(); ++i)
      if (def.params[i - 1].pack)
        diagnostic(loc,
                   "template parameter pack must be last in a primary class, "
                   "variable or alias template",
                   "E.template.pack");
  if (exporting && !owner && def.partial)
    diagnostic(loc, "a partial specialization cannot be exported",
               "E.module.export");
  if (module_scope)
    check_template_exposure(def);
  if (definitions && !owner && !fn)
    definitions->add(ctx, def, std::span(tokens).subspan(prefix, pos - prefix),
                     !module_prefix().empty());
  if ((def.record && def.partial && !owner && def.params.empty()) ||
      (def.variable && def.partial && !owner && def.params.empty())) {
    register_explicit_specialization(def, heads);
    return;
  }
  auto &declarations = ctx.generic[def.name];
  if (merge_redeclaration(def, declarations))
    return;
  if (def.friend_class)
    def.friend_class->friend_templates.insert(&def);
  declarations.push_back(&def);
  publish(def.name, nullptr, nullptr, nullptr, &def);
}
void Parser::expand_signature(const Template &def) {
  // Form just the function signature for overload resolution. An
  // expansion in a discarded candidate's body or mem-initializer is
  // not instantiated here, even when its packs have different sizes.
  Tokens body;
  if (!def.record && !def.alias && !def.variable && !def.guide &&
      !tokens.empty() && tokens.back().is("}")) {
    size_t start = tokens.size();
    int braces = 0;
    do {
      auto &token = tokens[--start];
      braces += int(token.is("}")) - int(token.is("{"));
    } while (start && braces);
    if (def.constructor) {
      int nesting = 0;
      for (size_t i = 0; i < start; ++i) {
        auto &t = tokens[i];
        if (t.is(":") && !nesting) {
          start = i;
          break;
        }
        nesting += int(t.is("(") || t.is("{") || t.is("["));
        nesting -= int(t.is(")") || t.is("}") || t.is("]"));
      }
    }
    body.assign(tokens.begin() + start, tokens.end());
    tokens.resize(start);
  }
  expand_packs();
  tokens.insert(tokens.end(), body.begin(), body.end());
}

namespace {
// [over.match.viable] A missing required argument excludes a candidate
// before its constraints can depend on the validity of the same call.
// Defer uncertain pack lengths to deduction and the substituted signature.
string_view arity_failure(vector<Tokens> &forms, size_t supplied,
                          bool expanding) {
  if (forms.size() == 1 && forms.front().size() == 1 &&
      forms.front().front().is("void"))
    return supplied ? "too-many-arguments" : "";
  if (!expanding && supplied > forms.size())
    return "too-many-arguments";
  auto fixed = forms.size() - size_t(expanding);
  if (supplied >= fixed)
    return {};
  for (size_t i = 0; i < fixed; ++i)
    if (std::ranges::any_of(forms[i],
                            [](const auto &t) { return t.is("..."); }))
      return {};
  for (size_t i = supplied; i < fixed; ++i) {
    auto &form = forms[i];
    if (parameter_default(form) == form.end())
      return "too-few-arguments";
  }
  return {};
}

// [temp.deduct.type] A non-final function parameter pack is a non-deduced
// context. Skip its explicit prefix and any elements already determined by
// another parameter, without guessing a length from the remaining arguments.
size_t nondeduced_width(const TemplateMatch &match, const Tokens &form,
                        const TemplateParam &first, size_t supplied) {
  size_t width = 0;
  for (size_t i = 0; i < form.size(); ++i) {
    auto p = match.parameter(form[i]);
    if (!p || !p->pack || pack_query(form, i))
      continue;
    if (p == &first)
      width = std::max(width, supplied);
    if (auto it = match.packs.find(p->name); it != match.packs.end())
      width = std::max(width, it->second.elements.size());
  }
  return width;
}
} // namespace

// [temp.arg.nontype] Scalar expressions use the converted constant
// expression rules. A class parameter or a braced argument follows
// the initialization of the invented declaration instead.
Expr Parser::constant_argument(Ty type, Expr value) {
  if (type->scalar() && !(value->kind == N::Init && !value->type))
    return convert(value, type, Conversion::ConvertedConstant);
  return initialize(type, value, true);
}

Ty TemplateMatch::declared_type(Parser &type, const TemplateParam &param,
                                const Scope &binding) const {
  type.ns = def.scope;
  type.owner = def.friend_class ? def.friend_class : def.owner;
  type.scopes = def.environment;
  type.scopes.push_back(binding);
  type.template_depth = parser.template_depth;
  if (param.value_type)
    return param.value_type;
  if (param.value_pattern) {
    auto &head = param.value_context ? *param.value_context : def;
    return require_input(param.value_pattern->substitute(
        parser.ctx, head, binding, nullptr, &type));
  }
  // The declared type may expand a pack from any enclosing header,
  // even if the current member template has no pack of its own.
  if (std::ranges::any_of(type.scopes,
                          [](const Scope &s) { return !s.packs.empty(); }))
    type.expand_packs();
  return type.type_id();
}

// [temp.arg.nontype] Use the same conversion and identity for ordinary
// specializations and non-dependent arguments of a constraint mapping.
bool TemplateMatch::bind_value(const TemplateParam &param, const string &name,
                               Expr expr, const Loc &loc, string &key,
                               Vars *pending) const {
  auto &ctx = parser.ctx;
  auto &ty = parser.ty;
  auto &scopes = parser.scopes;
  bool deduced_type = std::ranges::any_of(
      param.declared, [](const Token &token) { return token.is("auto"); });
  Ty declared = param.value_type;
  if (declared || (!param.declared.empty() &&
                   !(param.declared.size() == 1 && deduced_type))) {
    Parser type(ctx,
                declared || param.value_pattern ? Tokens{} : param.declared);
    declared = declared_type(type, param, scopes.back());
    // [temp.arg.nontype] A placeholder for a deduced class type uses
    // deduction guides before the invented declaration is initialized.
    // The deduced type participates in specialization identity even for
    // values with identical object representations.
    deduced_type |= declared->k == K::Deduced;
    if (deduced_type)
      declared = type.deduce(declared, expr, loc);
    if (declared->k == K::Fn || declared->array())
      declared = ty.decay(declared);
    expr = type.constant_argument(declared, expr);
  } else
    expr = parser.decay(expr);
  bool reference = declared && declared->ref();
  if (reference && !expr->lvalue)
    parser.diagnostic(
        expr->loc, "template reference requires an lvalue with static storage",
        "E.template.address");
  auto argument =
      template_value(ctx, reference ? parser.address(expr, expr->loc) : expr);
  if (reference) {
    argument.expression->type = ty.ptr(declared->elem);
    argument.expression = parser.deref(argument.expression, expr->loc);
  }
  auto v = ctx.variable(name, reference ? declared : argument.expression->type,
                        loc, Storage::Enumerator);
  v->constant = true;
  v->folded = argument.expression;
  // A declared constant parameter of known type is value-dependent
  // without being type-dependent. Placeholder types need substitution.
  v->folded->type_dependence = param.value_type && !deduced_type && !param.pack
                                   ? TypeDependence::Independent
                                   : TypeDependence::Dependent;
  scopes.back().local_arguments |= v->type->unit_local || argument.unit_local;
  if (pending)
    pending->push_back(v);
  else
    scopes.back().vars[name] = v;
  if (deduced_type)
    key += v->type->plain->name + "=";
  key += argument.key;
  return v->type->unit_local || argument.unit_local;
}

string Parser::bind(const Template &def, TemplateArguments args,
                    const Args &arguments, Loc loc, const Parser &use,
                    Ty address_target, FunctionDeduction *state) {
  auto call_args = std::span(arguments);
  // Preserve name lookup and the implicit object of the enclosing
  // function. A constant template argument needs its own evaluation
  // context even inside a requirement, decltype or sizeof ([temp.inst]).
  auto use_context = [&](Parser &input) {
    input.scopes = use.scopes;
    input.ns = use.ns;
    input.owner = use.friend_class ? use.friend_class : use.owner;
    input.self = use.self;
    input.fn = use.fn;
    input.in_contract = use.in_contract;
    input.specifier_access = use.specifier_access;
    input.specialization_declarator = use.specialization_declarator;
  };
  // Semantic member templates number their parameters after those of
  // the enclosing specialization. Defaults need exactly the same bindings
  // as the signature and body, including defaults supplied by reflection.
  const auto *member =
      def.func_pattern ? def.func_pattern->member_context.get() : nullptr;
  if (!def.environment.empty() && (member || def.constraint_context ||
                                   std::ranges::any_of(def.params, [](auto &p) {
                                     return bool(p.default_context) ||
                                            bool(p.value_context);
                                   }))) {
    const auto &outer = def.environment.back();
    auto &scope = scopes.back();
    scope.names.inherit(outer.names);
    scope.vars.inherit(outer.vars);
    scope.packs.inherit(outer.packs);
    scope.template_heads.inherit(outer.template_heads);
  }
  auto pack_begin = std::ranges::find(def.params, true, &TemplateParam::pack);
  size_t pack_index = pack_begin - def.params.begin();
  bool variadic = pack_begin != def.params.end();
  if (!variadic && args.size() > def.params.size())
    return {};
  // Explicit arguments after the fixed prefix extend the first pack.
  // Parameters to its right are deduced or use their defaults.
  size_t explicit_count = std::min(pack_index, args.size());
  TemplateMatch deduction{*this, def, explicit_count};
  auto &deduced = deduction.types;
  if (!def.conversion_type.empty()) {
    // [temp.deduct.conv] The conversion-type-id supplies the pattern.
    // No fictitious parameter is added to the actual member function.
    if (call_args.size() != 1 + size_t(def.explicit_object) ||
        !call_args.back()->type)
      return {};
    auto target = call_args.back()->type;
    call_args = call_args.first(call_args.size() - 1);
    auto actual = target->ref() ? target->elem : target->plain;
    auto use = target->ref() ? TemplateMatch::Use::ReferenceConversion
                             : TemplateMatch::Use::Conversion;
    if (!deduction.argument(def.conversion_type, {actual}, use))
      return {};
    template_order = 2 * deduction.order;
  }
  bool call = state && state->call && def.conversion_type.empty();
  bool deduce = (def.conversion_type.empty() || def.explicit_object) &&
                !def.record && !def.alias && !def.variable &&
                (variadic || args.size() < def.params.size());
  Tokens result;
  bool match_result = address_target && def.conversion_type.empty();
  std::optional<vector<Tokens>> parsed;
  bool expanding = false, nonfinal = false;
  if (deduce || call) {
    parsed = parameter_forms(def, match_result ? &result : nullptr);
    if (parsed) {
      expanding = expands_parameter_list(*parsed);
      nonfinal =
          variadic && parsed->size() > 1 &&
          std::any_of(parsed->begin(), parsed->end() - 1, expands_parameter);
    }
    // Even a fully explicit template-id can have the wrong arity.
    if (call && parsed && !nonfinal) {
      auto reason = arity_failure(*parsed, call_args.size(), expanding);
      if (!reason.empty()) {
        state->rejection = reason;
        return {};
      }
    }
  }
  auto deduce_call = [&] {
    if (!parsed)
      return false;
    auto &forms = *parsed;
    if (match_result) {
      // A placeholder result is determined by instantiating its body.
      auto placeholder = std::ranges::any_of(
          result, [](const Token &t) { return t.is("auto"); });
      if (!placeholder && deduction.any(result) &&
          !deduction.argument(std::move(result), {address_target->elem}))
        return false;
    }
    if (def.explicit_object && !forms.empty() && !forms.front().empty())
      forms.front().erase(forms.front().begin());
    auto match_argument = [&](const Tokens &form, size_t i) {
      if (form.empty())
        return true;
      auto arg = call_args[i];
      if (!arg->type) {
        if (arg->kind == N::Function || arg->kind == N::Address ||
            arg->kind == N::MemberAddress)
          return deduction.overload_argument(use, form, arg);
        // [temp.deduct.call] A non-empty braced list deduces from the
        // individual elements of initializer_list<P> or P[N], including
        // a non-type parameter that denotes the list length.
        if (arg->kind != N::Init || arg->children.empty())
          return true;
        auto contains = [&](string_view token) {
          return std::ranges::any_of(form,
                                     [&](auto &t) { return t.is(token); });
        };
        bool array = contains("[");
        if (!array && !contains("initializer_list"))
          return true;
        for (auto item : arg->children) {
          if (!item->type)
            continue;
          auto type = array ? ty.array(item->type->plain,
                                       int(arg->children.size()), loc)
                            : item->type;
          if (!deduction.argument(form, {type}, TemplateMatch::Use::Call))
            return false;
        }
        return true;
      }
      if (address_target && i < address_target->params.size()) {
        auto actual = address_target->params[i];
        // A forwarding reference is adjusted to its template parameter
        // when matching an lvalue-reference parameter of the target.
        if (actual->k == K::Ref && form.size() >= 2 && form[1].is("&&") &&
            deduction.parameter(form.front()))
          return deduction.argument({form.front()}, {actual});
        return deduction.argument(form, {actual});
      }
      return deduction.argument(form, {arg->type}, TemplateMatch::Use::Call,
                                arg->lvalue);
    };
    auto fixed = forms.size() - size_t(expanding);
    size_t next = 0;
    vector<size_t> positions;
    for (size_t i = 0; i < fixed; ++i) {
      auto &form = forms[i];
      if (nonfinal && expands_parameter(form)) {
        auto width = nondeduced_width(deduction, form, *pack_begin,
                                      args.size() - explicit_count);
        if (width > call_args.size() - next && (call || address_target))
          return false;
        next += std::min(width, call_args.size() - next);
        positions.push_back(call_args.size());
        continue;
      }
      if (next == call_args.size()) {
        if (nonfinal && call && front::parameter_default(form) == form.end()) {
          state->rejection = "too-few-arguments";
          return false;
        }
        break;
      }
      if (nonfinal)
        positions.push_back(next);
      if (!match_argument(form, next++))
        return false;
    }
    if (expanding) {
      if (variadic &&
          !deduction.expansion(forms.back(), call_args.size() - next))
        return false;
      for (size_t i = next; i < call_args.size(); ++i) {
        deduction.pack_position = i - next;
        if (!match_argument(forms.back(), i))
          return false;
      }
    } else if (next < call_args.size()) {
      if (call)
        state->rejection = "too-many-arguments";
      return false;
    }
    // Constructors and deduction guides check conversions after their
    // own substitutions. Projected guides can have newly named class
    // parameters that never occurred in the original token stream.
    if (!address_target && !def.guide && !def.constructor &&
        !std::ranges::any_of(def.params, &TemplateParam::class_parameter)) {
      auto count = nonfinal ? positions.size() : next;
      for (size_t i = 0; i < count; ++i) {
        auto index = nonfinal ? positions[i] : i;
        if (index < call_args.size() &&
            !deduction.convertible(forms[i], call_args[index]))
          return false;
      }
    }
    // For equally specific parameter patterns a fixed argument list
    // wins over a trailing function parameter pack ([temp.deduct.partial]).
    template_order = 2 * deduction.order - int(expanding);
    return true;
  };
  // [temp.arg.explicit] A type-id cannot supply a constant parameter,
  // and a constant expression cannot supply a type. Test each explicit
  // argument, including elements of a pack, before committing to a
  // candidate. A functional cast may start with the name of a type.
  auto matches_kind = [&](Parser &input, const TemplateParam &param) {
    if (def.record || def.variable || def.alias || param.template_params)
      return true;
    if (!input.type_start())
      return !param.type;
    Parser probe(ctx, input.tokens);
    use_context(probe);
    probe.template_depth = template_depth;
    try {
      probe.type_id(true);
      return probe.done() == param.type;
    } catch (const Error &e) {
      if (!e.notes.empty() || e.code == "E.static_assert")
        throw;
      return !param.type;
    }
  };
  string key = def.name + "<";
  for (size_t i = 0; i < def.params.size(); ++i) {
    // [temp.arg.explicit] Bind the explicit prefix before deduction.
    // Trial deduction against an overload set can then check even a
    // fixed result or parameter type supplied by that prefix.
    if (deduce && i == explicit_count && !deduce_call())
      return {};
    auto &param = def.params[i];
    if (param.pack) {
      const auto &elements = deduction.packs[param.name].elements;
      size_t supplied = i == pack_index ? args.size() - explicit_count : 0;
      size_t count = std::max(elements.size(), supplied);
      // A pack is one declaration. Its elements are not in scope when
      // forming its own declared type. Publishing each partial result
      // would copy an ever-growing binding for each constant argument.
      Scope::Pack bound_pack;
      bound_pack.type = param.type;
      bound_pack.names.reserve(count);
      Vars pending;
      if (!param.type)
        pending.reserve(count);
      key += "...";
      for (size_t j = 0; j < count; ++j) {
        string name = "__cf_pack_" + param.name + "_" + to_string(j);
        bound_pack.names.push_back(name);
        if (j)
          key += ",";
        TemplateArgument argument;
        if (j < supplied && !args.resolved.empty())
          argument = args.resolved[i + j];
        else if (j < supplied) {
          Parser input(ctx, args.syntax[i + j]);
          use_context(input);
          input.template_depth = template_depth;
          if (!matches_kind(input, param))
            return {};
          if (param.type)
            argument.type = input.template_argument(param);
          else
            argument.value = input.expression();
          if (!input.done()) {
            if (!def.record && !def.variable && !def.alias)
              return {};
            input.error("unexpected tokens in template pack argument");
          }
        } else
          argument = elements.at(j);
        if (param.type) {
          auto type = argument.type;
          if (argument.value || !deduction.accepts(param, type, scopes.back()))
            return {};
          scopes.back().bind_type(param, name, type);
          key += type->name;
        } else {
          if (!argument.value)
            return {};
          deduction.bind_value(param, name, argument.value, loc, key, &pending);
        }
      }
      for (auto value : pending)
        scopes.back().vars[value->name] = value;
      scopes.back().packs[param.name] = std::move(bound_pack);
      if (state && state->trace)
        state->trace->binding(param, i, "pack", {}, supplied, count);
      continue;
    }

    // Keep evidence of the route to this argument separate from the
    // specialization key. Explicit, deduced and default arguments can
    // all name the same specialization.
    size_t start = key.size() + size_t(i != 0);
    auto bound = [&](Ty type, Expr expr, bool local) {
      if (!state || (!state->trace && !state->defaults))
        return;
      bool supplied = i < explicit_count;
      bool fallback = !supplied && param.has_default() &&
                      !(param.type ? deduced.contains(param.name)
                                   : deduction.values.contains(param.name));
      string_view identity = string_view(key).substr(start);
      if (state->trace)
        state->trace->binding(param, i,
                              supplied   ? "explicit"
                              : fallback ? "default"
                                         : "deduced",
                              identity);
      if (fallback && state->defaults)
        state->defaults->push_back({i, {type, expr}, string(identity), local});
    };
    bool typed_default = i >= explicit_count && param.default_type &&
                         !deduced.contains(param.name);
    bool value_default = i >= explicit_count && param.default_value &&
                         !deduction.values.contains(param.name);
    if (typed_default || value_default ||
        (i < explicit_count && !args.resolved.empty())) {
      TemplateArgument argument;
      const auto &context = param.default_context ? *param.default_context
                            : member              ? *member
                                                  : def;
      if (typed_default) {
        Parser lexical(ctx, {});
        lexical.owner = def.friend_class ? def.friend_class : def.owner;
        lexical.unrelated_access = unrelated_access;
        argument.type = require_input(param.default_type->substitute(
            ctx, context, scopes.back(), def.owner ? def.owner->type : nullptr,
            &lexical));
      } else if (value_default)
        argument.value =
            require_input(param.default_value->substitute(ValueSubstitution{
                ctx, context, scopes.back(), nullptr, def.owner}));
      else
        argument = args.resolved[i];
      if (i)
        key += ",";
      if (param.type) {
        auto type = argument.type;
        if (argument.value || !deduction.accepts(param, type, scopes.back()))
          return {};
        scopes.back().bind_type(param, param.name, type);
        key += type->name;
        bound(type, nullptr, type->unit_local);
      } else {
        if (!argument.value)
          return {};
        auto local =
            deduction.bind_value(param, param.name, argument.value, loc, key);
        bound(nullptr, argument.value, local);
      }
      continue;
    }
    auto input = i < explicit_count ? args.syntax[i] : param.fallback;
    if (i)
      key += ",";
    Parser value(ctx, std::move(input));
    if (i < explicit_count) {
      use_context(value);
    } else {
      // Defaults are written in the template's lexical context and
      // may refer to parameters already bound on the left.
      value.ns = def.scope;
      value.owner = def.friend_class ? def.friend_class : def.owner;
      value.scopes = def.environment;
      value.scopes.push_back(scopes.back());
      if (!value.done() &&
          std::ranges::any_of(
              value.scopes, [](const Scope &s) { return !s.packs.empty(); }) &&
          !deduced.contains(param.name) &&
          !deduction.values.contains(param.name))
        value.expand_packs();
    }
    value.template_depth = template_depth;
    if (i < explicit_count && !matches_kind(value, param))
      return {};
    if (param.type) {
      Ty type = i >= explicit_count && deduced.contains(param.name)
                    ? deduced.at(param.name)
                : !value.done()
                    ? value.template_argument(param, i >= explicit_count)
                    : nullptr;
      if (!deduction.accepts(param, type, scopes.back()) ||
          ((i < explicit_count || param.template_params) && !value.done()))
        return {};
      scopes.back().bind_type(param, param.name, type);
      key += type->name;
      bound(type, nullptr, type->unit_local);
    } else {
      Expr expression = nullptr;
      if (i >= explicit_count && deduction.values.contains(param.name))
        expression = deduction.values.at(param.name);
      else if (!value.done())
        expression = value.expression();
      if (!expression)
        return {};
      auto local =
          deduction.bind_value(param, param.name, expression, loc, key);
      bound(nullptr, expression, local);
    }
  }
  if (!deduction.check_arguments(scopes.back()))
    return {};
  // Complete a class only after selecting its specialization. For a
  // member alias, variable or function, expansion also needs the class
  // packs from its declaration, independent of the caller's scope.
  if (!def.record && !def.is_concept) {
    bool enclosing = std::ranges::any_of(
        def.environment, [](const Scope &s) { return !s.packs.empty(); });
    if (enclosing) {
      auto bindings = std::move(scopes.back());
      scopes = def.environment;
      scopes.push_back(std::move(bindings));
    }
    if (variadic || enclosing)
      expand_signature(def);
  }
  key += ">";
  if (!def.is_concept && (!def.constraint.empty() || def.constraint_expr)) {
    if (!satisfies(def, key)) {
      if (state)
        state->rejection = "constraints";
      return {};
    }
    constrained = true;
  }
  return key;
}
Expr Parser::template_variable(Template &def, Loc loc, const string &bound) {
  auto site = peek().template_site;
  auto args = template_args();
  auto use = bound.empty() ? nullptr : parameter_arguments(bound, args, loc);
  return apply_variable(def, loc, args, use ? *use : *this, site);
}

Expr Parser::apply_variable(const Template &def, Loc loc,
                            TemplateArguments args, const Parser &use,
                            unsigned site, TemplateInstance *instance,
                            bool completing, Instantiation kind) {
  if (template_depth > 96)
    diagnostic(loc, "template instantiation depth exceeded");
  SemanticEvent query(
      ctx, def.is_concept ? "constraint.concept" : "template.variable",
      def.is_concept ? "temp.constr.atomic" : "temp.inst", loc, &def);
  Parser p(ctx, def.body);
  p.scopes = scopes;
  p.ns = scope_name();
  p.template_depth = template_depth + 1;
  p.push();
  vector<TemplateDefault> defaults;
  FunctionDeduction state{false};
  if (site)
    state.defaults = &defaults;
  auto key = p.bind(def, args, {}, loc, use, nullptr, &state);
  auto remember = [&] {
    if (!defaults.empty())
      DefinitionIndex::remember_template_id(ctx, site, loc, def,
                                            std::move(defaults));
  };
  if (key.empty()) {
    query.finish("deduction-failed");
    diagnostic(loc, "no matching variable template '" + def.name + "'",
               "E.template");
  }
  if (def.is_concept) {
    query.application(key);
    if (auto existing = ctx.concept_values.find(key);
        existing != ctx.concept_values.end()) {
      if (query)
        query.row()["cached"] = true;
      remember();
      return literal(loc, query.satisfied(existing->second), K::Bool);
    }
    auto binding = std::move(p.scopes.back());
    p.scopes = def.environment;
    p.scopes.push_back(std::move(binding));
    p.ns = def.scope;
    p.owner = def.owner;
    bool value = false;
    if (def.body.empty() && def.constraint_expr) {
      value = p.satisfies(def, key);
    } else {
      try {
        if (std::ranges::any_of(def.params, &TemplateParam::pack))
          p.expand_signature(def);
        value = p.check_constraint(&def, key);
      } catch (const Error &e) {
        if (!invalid_signature(e))
          throw;
        value = false;
      }
    }
    ctx.concept_values.emplace(key, value);
    remember();
    return literal(loc, query.satisfied(value), K::Bool);
  }
  auto existing = ctx.globals.find(key);
  auto &binding_info = ctx.variable_instances[key];
  auto &actual = binding_info.instance;
  if (!binding_info.primary) {
    binding_info.primary = &def;
    actual = template_instance(def, p.scopes.back());
  }
  if (kind != Instantiation::Implicit && !actual.explicit_specialization) {
    check_instantiation(actual.instantiation, kind, loc);
    actual.instantiation = kind;
  }
  // A prior extern template suppresses implicit emission even when a
  // definition subsequently completes the primary in this translation unit.
  bool complete =
      kind == Instantiation::Definition ||
      (completing && actual.instantiation != Instantiation::Declaration);
  bool cached = existing != ctx.globals.end() &&
                !(complete && existing->second->external);
  if (instance)
    *instance = actual;
  if (query)
    query.row()["instance"] = key;
  if (!cached) {
    p.local_specialization = p.scopes.back().local_arguments;
    auto choice = p.select_specialization(def, actual, key, loc);
    auto &selected = choice ? *choice->first : def;
    actual.from_primary = !choice;
    actual.explicit_specialization = selected.explicit_specialization;
    if (actual.explicit_specialization)
      actual.instantiation = Instantiation::Implicit;
    p.local_specialization |= def.unit_local || selected.unit_local;
    if (query) {
      query.row()["selected"] = selected.loc.json();
      query.row()["selection"] = !choice                   ? "primary"
                                 : selected.params.empty() ? "explicit"
                                                           : "partial";
    }
    auto binding =
        choice ? std::move(choice->second) : std::move(p.scopes.back());
    p.scopes = selected.environment;
    p.scopes.push_back(std::move(binding));
    p.ns = selected.scope;
    p.owner = selected.owner;
    p.member_access = selected.access;
    p.specialization = key;
    if (selected.var_pattern) {
      try {
        auto &vp = *selected.var_pattern;
        ValueSubstitution subst{ctx, selected, p.scopes.back()};
        subst.specialization = key;
        Ty replacement = nullptr;
        auto init = vp.type.deduced() ? subst.initializer(*vp.value) : nullptr;
        auto type = p.constant_type(selected, vp.type, init,
                                    vp.value->direct_init, replacement, vp.loc);
        if (!init)
          init = subst.initializer(*vp.value);
        auto v = ctx.variable(key, type, vp.loc, Storage::Global);
        bool unit_local =
            selected.scope.contains("__anonymous") || p.local_specialization;
        v->constant = true;
        v->inline_storage =
            !unit_local && (!actual.explicit_specialization || vp.is_inline);
        v->is_static = unit_local;
        v->symbol = v->object_symbol(ctx);
        p.initialize_constant(*v, init,
                              vp.value->direct_init && !vp.type.deduced());
        p.declare(v);
      } catch (Error &error) {
        query.reject(error);
        note_instantiation(error, ctx.opt, loc, key);
        throw;
      }
    } else {
      if (choice) {
        p.tokens = selected.body;
        p.expand_packs();
      }
      p.name_instance(def, key);
      try {
        p.translation_unit();
      } catch (Error &error) {
        query.reject(error);
        note_instantiation(error, ctx.opt, loc, key);
        throw;
      }
    }
    if (selected.forward &&
        actual.instantiation != Instantiation::Declaration &&
        ctx.globals.contains(key) && ctx.globals.at(key)->external)
      ctx.waiting.variables[&selected].push_back({&def, actual, loc});
  }
  if (!ctx.globals.contains(key))
    diagnostic(loc, "failed to instantiate '" + key + "'", "E.template");
  auto v = ctx.globals.at(key);
  remember();
  query.entity(v);
  query.finish(cached ? "cached" : "instantiated");
  return ctx.use(v, loc);
}
// Expansion can move the declarator. A name in an attribute or an
// alignment operand can have exactly the same spelling as the template.
void Parser::name_instance(const Template &def, const string &key) {
  auto name = unqualified(def.name);
  auto saved = pos;
  pos = 0;
  while (!done()) {
    if (take("alignas") || take("__attribute__") || take("__attribute") ||
        (ctx.opt.target.windows_x64() && take("__declspec")))
      group("(", ")");
    else if (is("[") && is("[", 1))
      group("[", "]");
    else if (is(name)) {
      tokens[pos].text += key.substr(def.name.size());
      break;
    } else
      ++pos;
  }
  pos = saved;
}

// [temp.names] The identifier in M<T>:: is followed by '<', not
// '::'. Ordinary lookup may find a non-type before an outer template.
// Keep the same search for a template-id and a deduction placeholder.
vector<Template *> Parser::type_templates(const string &name, const Loc &loc,
                                          LookupKind kind) const {
  if (kind == LookupKind::Ordinary && !name.contains("::"))
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
      if (it->names.contains(name))
        break;
      if (it->vars.contains(name) || it->block_functions.contains(name) ||
          it->using_functions.contains(name))
        return {};
    }
  auto context = semantic_context();
  bool fixed = context.definition && !name.contains("::");
  for (auto &path : ordinary_paths(name, &loc, true, kind, fixed)) {
    if (kind == LookupKind::Ordinary && hides_type(path, context))
      return {};
    if (auto it = ctx.generic.find(path); it != ctx.generic.end()) {
      vector<Template *> candidates;
      for (auto def : it->second)
        if (((def->record && !def->partial) || def->alias) &&
            !later_member(def))
          candidates.push_back(def);
      if (!candidates.empty())
        return candidates;
    }
  }
  return {};
}

namespace {
// These builtins take template arguments, including dependent template
// template and constant arguments. Bind a regular parameter list so that
// substitution, access, converted constant expressions and pack binding
// are the same as for a user-defined alias.
Template builtin_head(string_view name, TypeSystem &types, const Loc &loc) {
  Template head;
  head.name = name;
  head.loc = loc;
  head.record = true;
  if (name == "__type_pack_element") {
    TemplateParam index, elements;
    index.name = "__index";
    index.type = false;
    index.value_type = types.size_type();
    elements.name = "__elements";
    elements.pack = true;
    head.params = {index, elements};
  } else {
    // template<template<class U, U...> class S, class T, T N>
    TemplateParam sequence, element, length, inner, values;
    sequence.name = "__sequence";
    element.name = "__element";
    inner.name = "__value_type";
    values.name = "__values";
    values.type = false;
    values.pack = true;
    values.declared = {Token{Kind::Id, inner.name, loc}};
    sequence.template_params = vector<TemplateParam>{inner, values};
    length.name = "__length";
    length.type = false;
    length.declared = {Token{Kind::Id, element.name, loc}};
    head.params = {sequence, element, length};
  }
  return head;
}
} // namespace

Ty Parser::template_type(string name, Loc loc, bool name_only,
                         LookupKind kind) {
  if (template_depth > 96)
    diagnostic(loc, "template instantiation depth exceeded");
  auto site = peek().template_site;
  auto args = template_args();
  std::unique_ptr<Parser> use;
  vector<TemplateArgument> resolved;
  Template *selected = nullptr;
  bool builtin = builtin_type_template(name);
  if (builtin) {
    string_view id(name);
    if (id.starts_with("::"))
      id.remove_prefix(2);
    auto head = builtin_head(id, ty, loc);
    Parser binding(ctx, {});
    binding.template_depth = template_depth + 1;
    binding.push();
    if (binding.bind(head, args, {}, loc, *this).empty())
      diagnostic(loc, "invalid template arguments for '" + name + "'",
                 "E.template");
    auto &scope = binding.scopes.back();
    if (id == "__type_pack_element") {
      auto index = constant(ctx, scope.vars.at(head.params[0].name)->folded);
      auto &pack = scope.packs.at(head.params[1].name).names;
      if (index >= pack.size())
        diagnostic(loc, "type pack index out of range",
                   "E.template.pack.index");
      return scope.names.at(pack[index]);
    }
    selected = scope.names.at(head.params[0].name)->deduction;
    Ty element = scope.names.at(head.params[1].name);
    if (!selected || !element->integral())
      diagnostic(loc, "integer sequence requires an integral element type",
                 "E.template.pack");
    auto count = constant(ctx, scope.vars.at(head.params[2].name)->folded);
    if (DependentValue::signed_kind(element->k) && int64_t(count) < 0)
      diagnostic(loc, "integer sequence length must be non-negative",
                 "E.template.pack");
    if (count > 65536)
      diagnostic(loc, "integer sequence exceeds 65536 elements",
                 "E.template.limit");
    // Apply the selected template directly. No generated source or
    // recursive sequence-building specializations are needed.
    resolved.reserve(count + 1);
    resolved.push_back({element});
    for (uint64_t i = 0; i < count; ++i)
      resolved.push_back({nullptr, ctx.literal(loc, element, i)});
  } else if (auto type = lookup_type(name, true, nullptr, kind);
             type && type->k == K::Deduced) {
    // [temp.arg.template] A template template argument has already been
    // looked up and access-checked at its point of use. Its declaration
    // need not be visible from the definition (e.g. in another module).
    selected = type->deduction;
    if (!selected || (!selected->record && !selected->alias))
      diagnostic(loc, "expected a type template", "E.template");
    use = parameter_arguments(name, args, loc);
  }
  auto candidates =
      selected ? vector<Template *>{selected} : type_templates(name, loc, kind);
  auto supplied =
      builtin ? TemplateArguments(resolved) : TemplateArguments(args);
  for (auto def : candidates) {
    if (!selected || builtin)
      require_access(def->owner, def->access, def->name, loc);
    Parser p(ctx, def->record ? Tokens{} : def->body);
    p.template_depth = template_depth + 1;
    p.scopes = scopes;
    p.ns = scope_name();
    p.push();
    vector<TemplateDefault> defaults;
    FunctionDeduction state{false};
    if (site)
      state.defaults = &defaults;
    auto key =
        p.bind(*def, supplied, {}, loc, use ? *use : *this, nullptr, &state);
    if (key.empty())
      continue;
    auto type = def->record ? p.name_class(*def, key, loc)
                            : p.instantiate_class(*def, key, loc);
    if (!name_only || is("::"))
      complete_class(type, loc);
    if (!defaults.empty())
      DefinitionIndex::remember_template_id(ctx, site, loc, *def,
                                            std::move(defaults));
    return type;
  }
  diagnostic(loc, "no matching class template '" + name + "'", "E.template");
}
// [over.match.funcs] An unconditionally explicit constructor or conversion
// template is absent from an implicit conversion's candidate set. Even
// checking its constraints here can make satisfaction depend on itself.
// Keep a condition mentioning a template parameter for substitution.
bool Parser::fixed_explicit(const Template &def) const {
  if (!def.constructor && def.conversion_type.empty())
    return false;
  auto &body = def.body;
  size_t i = 0;
  while (i < body.size()) {
    auto &t = body[i];
    if (!t.is("inline") && !t.is("constexpr") && !t.is("consteval") &&
        !t.is("virtual") && !t.is("["))
      break;
    i = specifier_end(body, i);
  }
  if (i == body.size() || !body[i].is("explicit"))
    return false;
  auto end = specifier_end(body, i);
  if (end == i + 1)
    return true;
  Tokens condition(body.begin() + i + 2, body.begin() + end - 1);
  for (auto &token : condition)
    if (token.id() &&
        std::ranges::find(def.params, token.text, &TemplateParam::name) !=
            def.params.end())
      return false;
  Parser p(ctx, std::move(condition));
  p.ns = def.scope;
  p.owner = def.owner;
  p.scopes = def.environment;
  p.template_depth = template_depth + 1;
  if (std::ranges::any_of(p.scopes,
                          [](const Scope &s) { return !s.packs.empty(); }))
    p.expand_packs();
  return p.constant_condition(p.expression());
}

// An out-of-class definition supplied after first use must follow the
// same declaration path as a specialization formed from the definition.
void Parser::instantiate_function(const Template &def) {
  instantiating_function = &def;
  if (!def.conversion_type.empty() || def.constructor) {
    DeclarationAttributes prefix;
    attributes(&prefix);
    auto start = pos;
    auto spec = member_specifiers();
    spec.attrs = std::move(prefix);
    if (!def.conversion_type.empty())
      return conversion_declaration(spec, start);
    auto id = identifier();
    need("(");
    Declarator ctor{ty[K::Void], id.text, id.loc};
    ctor.params = parameters(ctor.variadic);
    function(ctor, spec, true);
  } else
    translation_unit();
}

bool Parser::parse_template_head(Context &ctx, const Template &def,
                                 std::span<const Token> tokens,
                                 Template &inner_def, size_t &consumed) {
  Parser tp_parser(ctx, Tokens(tokens.begin(), tokens.end()));
  tp_parser.ns = def.scope;
  if (!def.environment.empty())
    tp_parser.scopes = def.environment;
  tp_parser.scopes.emplace_back().parameter_head = &def;
  inner_def.scope = def.scope;
  inner_def.loc = tokens.front().loc;
  try {
    // A generic lambda starts directly with the template-parameter-list.
    tp_parser.take("template");
    tp_parser.template_parameters(inner_def);
    if (tp_parser.is("requires"))
      tp_parser.add_constraint(inner_def, tp_parser.requires_clause());
    consumed = tp_parser.pos;
    return !inner_def.params.empty();
  } catch (const Error &error) {
    if (error.code == "E.template.shadow")
      throw;
    return false;
  }
}

void Parser::instantiate_semantic_function(const Template &def) {
  auto &fp = *def.func_pattern;
  const Template &sdef = fp.member_context ? *fp.member_context : def;
  const Scope &sscope = scopes.back();
  Ty self_ty = def.owner ? def.owner->type : nullptr;
  Ty res = nullptr;
  if (fp.deduced_result != DeducedType::None) {
    res = fp.deduced_result == DeducedType::DecltypeAuto ? ty.decltype_auto
                                                         : ty[K::Auto];
  } else {
    res = require_input(fp.result.substitute(ctx, sdef, sscope, self_ty, this));
    if (!res || res->is_volatile || res->array() || res->k == K::Fn)
      diagnostic(fp.loc, "invalid return type in semantic function template");
  }
  Function f;
  f.name = def.name;
  f.loc = fp.loc;
  f.result = res;
  if (fp.deduced_result != DeducedType::None)
    f.return_pattern = res;
  if (def.owner) {
    f.owner = def.owner;
    f.access = def.access;
    f.declared_at = def.declared_at;
    f.is_static = fp.is_static;
    f.is_const = fp.is_const;
    f.ref_qualifier = fp.ref_qualifier;
  }
  f.constant = fp.is_constexpr || fp.is_consteval;
  f.immediate = fp.is_consteval;
  f.is_deleted = fp.is_deleted;
  f.deletion_message = fp.deletion_message;
  f.inline_decl = !fp.is_deleted && (fp.is_inline || f.constant || def.owner);
  f.defined = !def.forward;
  f.instantiated = true;
  f.function_template = true;
  f.constrained = constrained || bool(fp.trailing_constraint);
  f.template_order = template_order;
  f.no_throw = fp.is_noexcept;
  f.explicit_noexcept = fp.is_noexcept || bool(fp.noexcept_expr);
  f.pattern = &def;
  instantiate_parameters(f, sdef, fp.params);
  ValueSubstitution signature{ctx, sdef, sscope, nullptr, f.owner};
  if (fp.trailing_constraint) {
    FunctionBindings args(ctx, f, sdef, sscope);
    auto condition = signature;
    condition.self = f.self;
    condition.parameters = &args.parameters;
    condition.arguments = &args;
    auto cond = fp.trailing_constraint->substitute(condition);
    if (!cond)
      return;
    auto val = try_constant(ctx, boolean(*cond));
    if (!val || !val->bits)
      return;
  }
  if (fp.is_deleted && f.return_pattern && f.result->placeholder())
    f.result = ty[K::Void];
  check_immediate_signature(ctx, f);
  f.set_linkage(local_specialization || ns.contains("__anonymous"));
  f.weak = !f.local;
  f.symbol = ctx.mangle(f, specialization, &def, &sscope);
  auto *entry = ctx.introduce_function(std::move(f));
  ctx.instantiated[specialization] = entry;
  // [temp.inst] A body is outside the immediate substitution context.
  // Publish the declaration before a recursive call can request it.
  if (fp.noexcept_expr)
    ctx.exception_conditions.emplace(
        entry,
        ExceptionCondition{signature.defer(fp.noexcept_expr, template_depth),
                           entry->self, nullptr});
  if (!fp.is_deleted && !def.forward)
    ctx.delayed.emplace(entry, signature.defer(fp.return_expr, template_depth));
}

Overloads Parser::specialize(const string &name,
                             TemplateArguments explicit_args, const Args &args,
                             Loc loc, const AssociatedClasses *associated,
                             Expr object, Ty address_target, bool implicit,
                             unsigned limit, OverloadProbe *probe,
                             TemplateLookup lookup, CandidateDefaults *defaults,
                             ReflectedFunctions *reflected) {
  if (template_depth > 96)
    diagnostic(loc, "template instantiation depth exceeded");
  Overloads result;
  auto context = semantic_context();
  context.dependent_adl = associated && !limit;
  bool foreign = associated && (context.foreign_module(name) ||
                                context.hidden_header_name(name));
  auto patterns = lookup == TemplateLookup::Declarator
                      ? declarator_templates(name, loc)
                      : ctx.generic.at(name);
  LookupBuffer excluded{probe && associated && limit ? probe->log.remaining()
                                                     : 0};
  for (size_t i = 0; i < patterns.size(); ++i) {
    auto def = patterns[i];
    if (reflected && reflected->target && def != reflected->target)
      continue;
    if (later_member(def) ||
        context.excluded(name, def, limit,
                         excluded.limit ? &excluded : nullptr)) {
      if (probe && !excluded.excluded.empty()) {
        probe->exclude(excluded.excluded, true);
        excluded.excluded.clear();
      }
      continue;
    }
    if (foreign && !def->exported && !def->friend_class)
      continue;
    if (def->hidden_friend() &&
        (!associated || std::ranges::none_of(*associated, [&](Record *r) {
          return r->friend_templates.contains(def);
        })))
      continue;
    if (!def->record && !def->alias && !def->variable && !def->guide) {
      if (implicit && fixed_explicit(*def))
        continue;
      Parser p(ctx, def->body);
      p.template_depth = template_depth + 1;
      p.scopes = scopes;
      p.ns = scope_name();
      p.push();
      SemanticEvent deduction(ctx, "template.function",
                              address_target ? "temp.deduct.funcaddr"
                                             : "temp.deduct",
                              loc, def, true);
      if (deduction) {
        deduction.row()["explicit_arguments"] = unsigned(explicit_args.size());
        if (address_target)
          deduction.row()["target"] = address_target->name;
      }
      // Only the immediate substitution context participates here.
      // Bodies are instantiated by require_body after overload selection.
      try {
        Args augmented;
        if (object && def->explicit_object) {
          augmented.reserve(1 + args.size());
          augmented.push_back(object);
          augmented.insert(augmented.end(), args.begin(), args.end());
        }
        vector<TemplateDefault> used;
        FunctionDeduction state{lookup == TemplateLookup::Ordinary &&
                                !address_target};
        if (deduction)
          state.trace = &deduction;
        if (defaults)
          state.defaults = &used;
        auto key =
            p.bind(*def, explicit_args, augmented.empty() ? args : augmented,
                   loc, *this, address_target, &state);
        if (key.empty()) {
          if (deduction)
            deduction.row()["rejection"] = string(state.rejection);
          deduction.finish(state.rejection == "constraints"
                               ? "unsatisfied"
                               : "deduction-failed");
          if (probe)
            probe->reject(*def, state.rejection);
          continue;
        }
        if (deduction)
          deduction.row()["instance"] = key;
        // Distinguish overloads even if substitution gives them the same
        // function type. A source coordinate is not stable across units.
        if (!def->linkage_pattern)
          def->linkage_pattern = template_identity(*def);
        if (def->linkage_pattern)
          key += "@" + *def->linkage_pattern;
        else
          key += "@" + to_string(def->first_declaration) + "." + to_string(i);
        bool cached = ctx.instantiated.contains(key);
        // An ordinary inline body may call this specialization. Keep its
        // deduced arguments before consuming the scope for instantiation.
        bool capture = ctx.modules && !cached && !def->owner &&
                       !def->friend_class &&
                       def->name.starts_with("__cf_module_");
        std::optional<TemplateInstance> instance;
        if (reflected || capture)
          instance = template_instance(*def, p.scopes.back());
        if (!cached) {
          p.ns = def->scope;
          p.owner = def->owner;
          p.friend_class = def->friend_class;
          p.member_access = def->access;
          auto bindings = std::move(p.scopes.back());
          p.scopes = def->environment;
          p.scopes.push_back(std::move(bindings));
          p.specialization = key;
          p.local_specialization = p.scopes.back().local_arguments;
          if (def->func_pattern)
            p.instantiate_semantic_function(*def);
          else
            p.instantiate_function(*def);
        }
        if (ctx.instantiated.contains(key)) {
          auto f = ctx.instantiated.at(key);
          f->pattern = def;
          if (def->friend_class && !def->hidden_friend())
            f->hidden_in.clear();
          if (capture)
            ctx.modules->function_instances.try_emplace(f, *instance);
          if (!f->explicit_specialization)
            f->no_return |= bool(def->no_return);
          f->first_declaration = def->first_declaration;
          if (!f->explicit_specialization && def->forward && !f->defined &&
              !ctx.delayed.contains(f)) {
            ctx.delayed.emplace(
                f, DelayedBody{
                       {}, p.scopes, def->scope, def->owner, p.template_depth});
            ctx.waiting.functions[def].push_back(key);
          }
          deduction.entity(f);
          if (!implicit || !f->explicit_ctor) {
            result.push_back(f);
            if (reflected)
              reflected->instances.try_emplace(f, std::move(*instance));
            if (defaults && !used.empty() && def->linkage_pattern)
              defaults->try_emplace(f, std::move(used));
            deduction.finish(cached ? "cached" : "declared");
          } else
            deduction.finish("explicit");
        } else {
          // A failed trailing requires-clause skips registration.
          deduction.finish("unsatisfied");
          if (probe)
            probe->reject(*def, "constraints");
        }
      } catch (Error &e) {
        if (invalid_signature(e)) {
          deduction.reject(e, "substitution-failed");
          if (probe)
            probe->reject(*def, "substitution", &e);
          continue;
        }
        deduction.reject(e);
        // A constraint can instantiate a nested body to deduce its
        // return type. Preserve the requesting call for failed mandates.
        if (e.code == "E.static_assert")
          note_instantiation(e, ctx.opt, loc, def->name);
        throw;
      }
    }
  }
  return result;
}
} // namespace cf::front
