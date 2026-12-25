#include "front/odr.hpp"
#include "front/match.hpp"

namespace cf::front {
namespace {
// Keep token boundaries, including adjacent punctuation that would form
// another token if we simply concatenated the spellings.
string sequence(std::span<const Token> tokens) {
  string result;
  for (const auto &token : tokens) {
    result += to_string(token.text.size()) + ":";
    result += token.text;
  }
  return result;
}

bool source_definition(std::span<const Token> tokens) {
  return !tokens.empty() && !tokens.front().library_body &&
         !tokens.back().library_body;
}

// These generated names include a translation-unit-specific discriminator.
// Equality of the surrounding tokens still applies.
bool comparable(Ty type) {
  return type && !type->placeholder() && !type->name.contains("__lambda") &&
         !type->name.contains("__anonymous_record_") &&
         !type->name.contains("__anonymous_enum_") &&
         !type->name.contains(".__local.");
}

[[noreturn]] void conflict(const Loc &where, const Loc &previous,
                           const string &name, const string &reason,
                           const string &category) {
  Error error(where, "conflicting definitions of '" + name + "': " + reason,
              "E.odr.ifndr." + category);
  error.notes.emplace_back(
      previous, "corresponding declaration or use in the previous definition");
  throw error;
}
} // namespace

void DefinitionIndex::type_use(Definition &definition, Ty type,
                               const Loc &loc) {
  if (comparable(type))
    definition.uses.push_back(
        {Use::Type, loc, type->name, type->name, type->unit_local});
}

void DefinitionIndex::collect(Expr root, Ty result, Definition &definition) {
  std::unordered_set<Expr> visited;
  auto visit = [&](auto &&self, Expr e, Expr parent) -> void {
    if (!e || !visited.insert(e).second)
      return;
    if ((e->kind == N::Call || e->kind == N::Construct ||
         e->kind == N::Function) &&
        e->fn && !e->fn->instantiated &&
        (!e->fn->owner || comparable(e->fn->owner->type)) &&
        !e->fn->symbol.empty()) {
      auto &f = *e->fn;
      definition.uses.push_back(
          {Use::Function, e->loc, f.name, f.symbol, f.local});
    }
    if (e->kind == N::Name && e->var && e->var->storage == Storage::Global &&
        !e->var->block_static && !e->var->owner &&
        !e->var->symbol.starts_with(".Lcf.") &&
        !e->var->symbol.starts_with("__cf_temporary_") &&
        !e->var->symbol.starts_with("__cf_list_")) {
      auto &v = *e->var;
      auto t = v.type;
      Use use{Use::Object, e->loc, v.name, v.symbol, v.is_static};
      // [basic.def.odr] Equal internal constants may be read by value.
      // Taking their addresses or returning references odr-uses them.
      // Leave less certain uses and internal references unclassified.
      if (v.is_static && t->ref()) {
        use.identity.clear();
      } else if (v.is_static && t->is_const && !t->is_volatile && parent &&
                 parent->kind != N::Address &&
                 !(parent->kind == N::Return && result && result->ref())) {
        use.identity.clear();
        if ((t->integral() || t->k == K::Enum) && v.image &&
            parent->kind == N::Cast && !parent->lvalue && parent->type &&
            parent->type->number() && v.image->fixups.empty()) {
          use.identity =
              "constant:" + t->name + "=" + hex_bytes(v.image->bytes);
          use.local = t->unit_local;
        }
      }
      definition.uses.push_back(std::move(use));
    }
    for (auto child : e->children)
      self(self, child, e);
  };
  visit(visit, root, nullptr);
}

void DefinitionIndex::compare(const string &name, string key,
                              Definition current) {
  auto [it, inserted] =
      definitions.try_emplace(std::move(key), std::move(current));
  if (inserted)
    return;
  const auto &prior = it->second;
  if (prior.attached || current.attached)
    conflict(current.loc, prior.loc, name,
             "multiple definitions attached to a named module", "module");
  if (prior.tokens != current.tokens)
    conflict(current.loc, prior.loc, name, "different token sequences",
             "tokens");
  if (!prior.type.empty() && !current.type.empty() &&
      prior.type != current.type)
    conflict(current.loc, prior.loc, name, "different declared types", "type");

  // A different set of analyzed expressions can result from delayed
  // instantiation. Only compare corresponding observations.
  if (prior.uses.size() != current.uses.size())
    return;
  for (size_t i = 0; i < current.uses.size(); ++i) {
    auto &a = prior.uses[i];
    auto &b = current.uses[i];
    if (a.kind != b.kind || a.identity.empty() || b.identity.empty())
      continue;
    if (a.kind == Use::Enumerator && a.identity != b.identity)
      conflict(b.loc, a.loc, name,
               "different values for enumerator '" + b.name + "'", "value");
    if (a.local || b.local || a.identity != b.identity) {
      auto detail = a.name == b.name
                        ? "distinct entities named '" + a.name + "'"
                        : "'" + a.name + "' and '" + b.name + "'";
      conflict(b.loc, a.loc, name, "corresponding names refer to " + detail,
               "lookup");
    }
  }
}

void DefinitionIndex::add(const Function &f, const Loc &loc,
                          std::span<const Token> tokens, bool attached) {
  if (f.local || !f.body || f.instantiated || !f.inline_decl ||
      f.symbol.empty() || !source_definition(tokens) || !tokens.back().is("}"))
    return;
  Definition definition{loc, sequence(tokens)};
  definition.attached = attached;
  if (comparable(f.result))
    definition.type = f.result->name;
  collect(f.body, f.result, definition);
  compare(f.name, "function:" + f.symbol, std::move(definition));
}

void DefinitionIndex::add(const Variable &v, std::span<const Token> specifiers,
                          std::span<const Token> declarator, bool attached) {
  if (!v.inline_storage || v.external || v.is_static || v.block_static ||
      v.owner || v.symbol.empty() || !source_definition(specifiers) ||
      !source_definition(declarator))
    return;
  // A declaration can define several unrelated objects. Only the common
  // specifiers and this init-declarator are part of the definition.
  Definition definition{v.loc, sequence(specifiers) + sequence(declarator)};
  definition.attached = attached;
  if (comparable(v.type))
    definition.type = v.type->name;
  collect(v.init, v.type, definition);
  compare(v.name, "object:" + v.symbol, std::move(definition));
}

void DefinitionIndex::add(const Template &pattern,
                          std::span<const Token> tokens, bool attached) {
  if (pattern.owner || pattern.friend_class || pattern.alias ||
      pattern.forward || pattern.guide ||
      pattern.scope.contains("__anonymous") || !source_definition(tokens))
    return;
  if (pattern.kind() == TemplateKind::Function && !tokens.back().is("}"))
    return;
  if (!pattern.record && !pattern.is_concept) {
    auto name = unqualified(pattern.name);
    for (const auto &token : pattern.body) {
      if (token.is(name) || token.is("{") || token.is("="))
        break;
      if (token.is("static") || (pattern.variable && token.is("extern")))
        return;
    }
  }
  auto id = template_identity(pattern);
  if (!id)
    return;
  Definition definition{pattern.loc, sequence(tokens)};
  definition.attached = attached;
  compare(pattern.name, "template:" + pattern.name + ":" + *id,
          std::move(definition));
}

void DefinitionIndex::specializations(const Context &ctx) {
  // A definition can be identical while a dependent call selects a
  // different entity at a point of instantiation. Compare only bodies
  // actually required in both units. Do not instantiate extra templates.
  std::unordered_set<const Function *> live;
  for (const auto &[key, f] : ctx.instantiated)
    live.insert(f);
  for (const auto &f : ctx.functions) {
    if (!live.contains(&f) || f.local || f.owner || !f.body || !f.pattern ||
        f.explicit_specialization || f.symbol.empty() ||
        !source_definition(f.pattern->body))
      continue;
    Definition definition{f.loc, {}};
    if (comparable(f.result))
      definition.type = f.result->name;
    collect(f.body, f.result, definition);
    compare(f.name, "specialization:" + f.symbol, std::move(definition));
  }
}

void DefinitionIndex::add_enum(Ty type, const Vars &members, const Loc &loc,
                               std::span<const Token> tokens, bool attached) {
  if (type->unit_local || !source_definition(tokens))
    return;
  Definition definition{loc, sequence(tokens), type->elem->name};
  definition.attached = attached;
  for (auto item : members)
    definition.uses.push_back({Use::Enumerator, item->loc, item->name,
                               to_string(item->folded->bits)});
  compare(type->name, "type:" + type->name, std::move(definition));
}

void DefinitionIndex::add(const Record &r, const Loc &loc,
                          std::span<const Token> tokens, bool attached) {
  if (r.type->unit_local || r.enclosing || r.enclosing_function ||
      r.primary_template || !source_definition(tokens) ||
      !tokens.back().is("}"))
    return;
  Definition definition{loc, sequence(tokens)};
  definition.attached = attached;
  for (auto field : r.fields) {
    type_use(definition, field->type, field->loc);
    collect(field->init, field->type, definition);
  }
  for (auto method : r.methods) {
    if (!method->declared_at || method->instantiated)
      continue;
    type_use(definition, method->result, method->loc);
    for (auto param : method->non_object_parameters())
      type_use(definition, param->type, param->loc);
    collect(method->body, method->result, definition);
  }
  compare(r.name, "type:" + r.name, std::move(definition));
}
} // namespace cf::front
