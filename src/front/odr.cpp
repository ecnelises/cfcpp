#include "front/odr.hpp"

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

void DefinitionIndex::collect(const Function &function,
                              Definition &definition) {
  std::unordered_set<Expr> visited;
  auto visit = [&](auto &&self, Expr e, Expr parent) -> void {
    if (!e || !visited.insert(e).second)
      return;
    if (e->kind == N::Call && e->fn && !e->fn->owner && !e->fn->instantiated &&
        !e->fn->symbol.empty()) {
      auto &f = *e->fn;
      definition.uses.push_back(
          {Use::Function, e->loc, f.name, f.symbol, f.local});
    }
    if (e->kind == N::Name && e->var && e->var->storage == Storage::Global &&
        !e->var->block_static && !e->var->owner) {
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
                 !(parent->kind == N::Return && function.result->ref())) {
        use.identity.clear();
        if ((t->integral() || t->k == K::Enum) && v.image &&
            parent->kind == N::Cast && !parent->lvalue &&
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
  visit(visit, function.body, nullptr);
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
  if (prior.type != current.type)
    conflict(current.loc, prior.loc, name, "different result types", "type");

  // A different set of analyzed expressions can result from delayed
  // instantiation. Only compare corresponding observations.
  if (prior.uses.size() != current.uses.size())
    return;
  for (size_t i = 0; i < current.uses.size(); ++i) {
    auto &a = prior.uses[i];
    auto &b = current.uses[i];
    if (a.kind != b.kind || a.identity.empty() || b.identity.empty())
      continue;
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
  if (f.local || f.owner || !f.body || f.instantiated || !f.inline_decl ||
      f.symbol.empty() || tokens.empty() || tokens.front().library_body ||
      tokens.back().library_body || !tokens.back().is("}"))
    return;
  Definition definition{loc, sequence(tokens)};
  definition.attached = attached;
  if (!f.result->name.contains("__lambda"))
    definition.type = f.result->name;
  collect(f, definition);
  compare(f.name, "function:" + f.symbol, std::move(definition));
}

void DefinitionIndex::add(const Record &r, const Loc &loc,
                          std::span<const Token> tokens, bool attached) {
  if (r.type->unit_local || r.enclosing || r.enclosing_function ||
      r.primary_template || tokens.empty() || tokens.front().library_body ||
      tokens.back().library_body || !tokens.back().is("}"))
    return;
  Definition definition{loc, sequence(tokens)};
  definition.attached = attached;
  for (auto field : r.fields) {
    auto type = field->type;
    if (!type->name.contains("__anonymous_record_") &&
        !type->name.contains("__lambda"))
      definition.uses.push_back(
          {Use::Field, field->loc, type->name, type->name, type->unit_local});
  }
  compare(r.name, "type:" + r.name, std::move(definition));
}
} // namespace cf::front
