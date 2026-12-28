#include "front/odr.hpp"
#include "front/match.hpp"
#include "front/reflection.hpp"
#include <algorithm>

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

void occurrences(DefaultSyntax::Sites &out, std::span<const Token> tokens,
                 size_t offset = 0) {
  for (size_t i = 0; i < tokens.size(); ++i)
    if (tokens[i].template_site)
      out.emplace_back(offset + i, tokens[i].template_site);
}

DefaultSyntax spelling(std::span<const Token> tokens) {
  DefaultSyntax result{tokens.front().loc, sequence(tokens)};
  occurrences(result.sites, tokens);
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
                           const string &category, const Loc &origin = {},
                           const Loc &earlier = {}) {
  Error error(where, "conflicting definitions of '" + name + "': " + reason,
              "E.odr.ifndr." + category);
  error.notes.emplace_back(
      previous, "corresponding declaration or use in the previous definition");
  if (origin && earlier) {
    auto label = category == "constructor"  ? "selected constructor"
                 : category == "assignment" ? "selected assignment operator"
                                            : "default argument";
    error.notes.emplace_back(origin,
                             string(label) + " in this translation unit");
    error.notes.emplace_back(earlier, string(label) +
                                          " in the previous translation unit");
  }
  throw error;
}
} // namespace

// A pragma can change the ABI without changing any token in the class
// definition. Compare the actual layout, not the active packing limit.
void DefinitionIndex::Layout::observe(const Record &r) {
  size = r.size;
  alignment = r.align;
  base_size = r.base_size();
  fields.reserve(r.fields.size());
  for (auto field : r.fields)
    fields.push_back({field->offset, field->bit_shift,
                      std::max(0, field->bit_width), field->link_offset,
                      field->vbtable_index});
}

void DefinitionIndex::type_use(Definition &definition, Ty type,
                               const Loc &loc) {
  if (comparable(type))
    definition.uses.push_back(
        {Use::Type, loc, type->name, type->name, type->unit_local});
}

void DefinitionIndex::remember_default(Context &ctx, Expr root,
                                       std::span<const Token> tokens) {
  if (root && source_definition(tokens))
    ctx.default_syntax.try_emplace(root, spelling(tokens));
}

// The key is a source occurrence, not a type or a specialization.
// Alias substitution can erase every argument, and a cache hit can use
// a different set of defaults than the original application.
void DefinitionIndex::remember_template_id(Context &ctx, unsigned site,
                                           const Loc &loc,
                                           const Template &pattern,
                                           vector<TemplateDefault> arguments) {
  auto &uses = ctx.template_id_defaults;
  auto it = uses.find(site);
  if (it == uses.end()) {
    uses.emplace(site, TemplateIdDefaults{loc, &pattern, std::move(arguments)});
    return;
  }
  // A type-id may be parsed more than once. Omit evidence when a pack
  // or several instantiations give a single occurrence multiple bindings.
  auto &prior = it->second;
  if (!prior.pattern)
    return;
  bool same = prior.pattern->name == pattern.name &&
              prior.arguments.size() == arguments.size();
  for (size_t i = 0; same && i < arguments.size(); ++i) {
    auto &a = prior.arguments[i];
    auto &b = arguments[i];
    same = a.position == b.position && a.identity == b.identity &&
           a.local == b.local;
  }
  if (!same)
    prior.pattern = nullptr;
}

bool DefinitionIndex::template_default(vector<DefaultUse> &out,
                                       const Template &pattern,
                                       const TemplateDefault &used,
                                       const Loc &loc, const string &key) {
  const auto &param = pattern.params.at(used.position);
  const auto &tokens =
      param.written_fallback ? *param.written_fallback : param.fallback;
  if (!source_definition(tokens))
    return false;
  auto type = used.argument.type;
  auto identity = type && !comparable(type) ? string{} : used.identity;
  out.push_back({loc, key, used.position, spelling(tokens), true,
                 std::move(identity), used.local});
  return true;
}

void DefinitionIndex::collect_ids(const Context &ctx, Definition &definition) {
  if (ctx.template_id_defaults.empty())
    return;
  // [basic.def.odr] Follow default arguments as if written at the use.
  // Retain a graph: several parents may refer to the same spelling.
  vector<unsigned> pending;
  auto enqueue = [&](const DefaultSyntax::Sites &sites) {
    for (auto &item : sites)
      pending.push_back(item.second);
  };
  enqueue(definition.sites);
  size_t next = 0;
  while (next < definition.defaults.size() || !pending.empty()) {
    // A non-type argument may itself call a function with defaults.
    while (next < definition.defaults.size())
      enqueue(definition.defaults[next++].syntax.sites);
    if (pending.empty())
      break;
    auto site = pending.back();
    pending.pop_back();
    auto it = ctx.template_id_defaults.find(site);
    if (it == ctx.template_id_defaults.end() || !it->second.pattern)
      continue;
    auto [at, inserted] = definition.arguments.try_emplace(site);
    if (!inserted)
      continue;
    const auto &use = it->second;
    for (const auto &arg : use.arguments) {
      if (!template_default(at->second, *use.pattern, arg, use.loc,
                            use.pattern->name))
        continue;
      enqueue(at->second.back().syntax.sites);
      if (arg.argument.value)
        collect(ctx, arg.argument.value, nullptr, definition, true);
    }
  }
}

void DefinitionIndex::collect(const Context &ctx, Expr root, Ty result,
                              Definition &definition, bool argument) {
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
    // Only used defaults participate. The syntax can be absent for a
    // library declaration or a compiler-generated default argument.
    if (e->fn && e->fn->pattern && !ctx.used_template_defaults.empty()) {
      auto it = ctx.used_template_defaults.find(e);
      auto &def = *e->fn->pattern;
      if (it != ctx.used_template_defaults.end() && def.linkage_pattern) {
        // Match the declaration pattern, not the specialization symbol.
        // An otherwise identical default can resolve to a different type
        // or value, changing the specialization itself.
        auto key = def.name + "@" + *def.linkage_pattern;
        for (const auto &used : it->second)
          if (template_default(definition.defaults, def, used, e->loc, key))
            self(self, used.argument.value, e);
      }
    }
    if (e->fn && !ctx.used_defaults.empty()) {
      if (auto it = ctx.used_defaults.find(e); it != ctx.used_defaults.end()) {
        auto index = e->fn->params.size() - it->second.size();
        for (auto arg : it->second) {
          auto stored = ctx.default_syntax.find(arg);
          if (stored != ctx.default_syntax.end())
            definition.defaults.push_back(
                {e->loc, e->fn->symbol, index, stored->second});
          ++index;
        }
      }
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
      } else if (v.is_static && t->is_const && !t->is_volatile &&
                 (parent ? parent->kind != N::Address &&
                               !(parent->kind == N::Return && result &&
                                 result->ref())
                         : argument)) {
        use.identity.clear();
        if ((t->integral() || t->k == K::Enum) && v.image && parent &&
            parent->kind == N::Cast && !parent->lvalue && parent->type &&
            parent->type->number() && v.image->fixups.empty()) {
          use.identity =
              "constant:" + t->name + "=" + hex_bytes(v.image->bytes);
          use.local = t->unit_local;
        }
      }
      definition.uses.push_back(std::move(use));
    }
    if (auto it = ctx.transfer_calls.find(e); it != ctx.transfer_calls.end())
      for (auto &call : it->second)
        self(self, call.expression, e);
    for (auto child : e->children)
      self(self, child, e);
  };
  visit(visit, root, nullptr);
}

void DefinitionIndex::compare(const Context &ctx, const string &name,
                              string key, Definition current) {
  collect_ids(ctx, current);
  current.name = name;
  merge(std::move(key), std::move(current));
}

void DefinitionIndex::merge(string key, Definition current) {
  auto [it, inserted] =
      definitions.try_emplace(std::move(key), std::move(current));
  if (inserted)
    return;
  auto &prior = it->second;
  const auto &name = current.name;
  if (prior.attached || current.attached)
    conflict(current.loc, prior.loc, name,
             "multiple definitions attached to a named module", "module");
  // [basic.def.odr] Injected definitions compare their characteristic
  // sequences, independently of the expressions that produced them.
  if (bool(prior.characteristic) != bool(current.characteristic))
    conflict(current.loc, prior.loc, name, "only one definition was injected",
             "injection");
  if (prior.characteristic && *prior.characteristic != *current.characteristic)
    conflict(current.loc, prior.loc, name,
             "different injected member descriptions", "injection");
  if (prior.tokens != current.tokens)
    conflict(current.loc, prior.loc, name, "different token sequences",
             "tokens");
  // Compare positions inside each shared spelling. Site numbers and
  // locations themselves can differ between translation units.
  vector<std::pair<unsigned, unsigned>> pending;
  auto match = [&](const DefaultSyntax::Sites &a,
                   const DefaultSyntax::Sites &b) {
    size_t i = 0;
    for (auto [token, site] : b) {
      while (i < a.size() && a[i].first < token)
        ++i;
      if (i == a.size())
        break;
      if (a[i].first == token)
        pending.emplace_back(a[i++].second, site);
    }
  };
  auto check = [&](const DefaultUse &a, const DefaultUse &b) {
    if (a.syntax.tokens != b.syntax.tokens) {
      string kind = b.template_default ? "default template arguments"
                                       : "default arguments";
      conflict(b.use, a.use, name,
               "different " + kind + " for parameter " +
                   to_string(b.parameter + 1),
               "default", b.syntax.loc, a.syntax.loc);
    }
    if (!a.binding.empty() && !b.binding.empty() &&
        (a.binding != b.binding || a.local || b.local))
      conflict(b.use, a.use, name,
               "different bindings for default template argument " +
                   to_string(b.parameter + 1),
               "lookup", b.syntax.loc, a.syntax.loc);
    match(a.syntax.sites, b.syntax.sites);
  };
  match(prior.sites, current.sites);
  // A used default argument is treated as part of the definition,
  // including its token sequence. Compare matching callees before
  // checking expression counts, which the default itself can change.
  auto count = std::min(prior.defaults.size(), current.defaults.size());
  for (size_t i = 0; i < count; ++i) {
    auto &a = prior.defaults[i];
    auto &b = current.defaults[i];
    if (a.callee != b.callee || a.parameter != b.parameter ||
        a.template_default != b.template_default)
      break;
    check(a, b);
  }

  std::unordered_set<uint64_t> checked;
  for (size_t i = 0; i < pending.size(); ++i) {
    auto [left, right] = pending[i];
    if (!checked.insert((uint64_t(left) << 32) | right).second)
      continue;
    auto a = prior.arguments.find(left);
    auto b = current.arguments.find(right);
    if (a == prior.arguments.end() || b == current.arguments.end())
      continue;
    size_t j = 0;
    for (auto &arg : b->second) {
      while (j < a->second.size() && a->second[j].parameter < arg.parameter)
        ++j;
      if (j == a->second.size())
        break;
      auto &previous = a->second[j];
      if (previous.parameter != arg.parameter)
        continue;
      if (previous.callee != arg.callee)
        conflict(arg.use, previous.use, name,
                 "different templates at corresponding template-ids", "lookup",
                 arg.syntax.loc, previous.syntax.loc);
      check(previous, arg);
      ++j;
    }
  }
  if (!prior.type.empty() && !current.type.empty() &&
      prior.type != current.type)
    conflict(current.loc, prior.loc, name, "different declared types", "type");

  // A different set of analyzed expressions can result from delayed
  // instantiation. Only compare corresponding observations.
  size_t uses =
      prior.uses.size() == current.uses.size() ? current.uses.size() : 0;
  for (size_t i = 0; i < uses; ++i) {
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

  // Older indexes have no layout evidence. Retain the first available
  // layout so an older file cannot hide a later conflict.
  auto &a = prior.layout;
  auto &b = current.layout;
  if (!a.size) {
    a = std::move(b);
    return;
  }
  if (!b.size || a == b)
    return;
  auto describe = [](const Layout &value) {
    return "size " + to_string(value.size) + ", alignment " +
           to_string(value.alignment) + ", base size " +
           to_string(value.base_size);
  };
  string detail = describe(b), previous = describe(a);
  auto [i, j] = std::ranges::mismatch(a.fields, b.fields);
  if (i != a.fields.end() && j != b.fields.end()) {
    auto position = ", subobject " + to_string(i - a.fields.begin() + 1);
    auto field = [&](const Layout::Field &f) {
      auto at = position + " at byte " + to_string(f.offset);
      if (f.width)
        at += " bit " + to_string(f.shift) + " width " + to_string(f.width);
      if (f.vbtable_index)
        at += " with vbptr at byte " + to_string(f.link) +
              " and vbtable slot " + to_string(f.vbtable_index);
      else if (f.link)
        at += " with virtual base link at byte " + to_string(f.link);
      return at;
    };
    detail += field(*j);
    previous += field(*i);
  } else if (a.fields.size() != b.fields.size()) {
    detail += ", " + to_string(b.fields.size()) + " subobjects";
    previous += ", " + to_string(a.fields.size()) + " subobjects";
  }
  Error error(current.loc, "conflicting layouts of '" + name + "': " + detail,
              "E.odr.layout");
  error.notes.emplace_back(prior.loc, "previous layout has " + previous);
  throw error;
}

void DefinitionIndex::collect_function(const Context &ctx, const Function &f,
                                       Definition &definition) {
  // A definition may inherit its contract from a prior declaration.
  // Include its normalized predicate and resolved references even when
  // the assertion is ignored at run time.
  if (f.contracts)
    for (const auto &c : f.contracts->list) {
      definition.tokens += "#" + to_string(c.assertion->bits) +
                           (c.result.id() ? "r" : "p") +
                           to_string(c.identity.size()) + ":" + c.identity;
      collect(ctx, c.assertion, nullptr, definition);
    }
  collect(ctx, f.body, f.result, definition);
}

void DefinitionIndex::add(const Context &ctx, const Function &f, const Loc &loc,
                          std::span<const Token> tokens, bool attached) {
  if (f.local || !f.body || f.instantiated || !f.inline_decl ||
      f.symbol.empty() || !source_definition(tokens) || !tokens.back().is("}"))
    return;
  Definition definition{loc, sequence(tokens)};
  definition.attached = attached;
  if (comparable(f.result))
    definition.type = f.result->name;
  occurrences(definition.sites, tokens);
  collect_function(ctx, f, definition);
  // [basic.scope.scope] A non-template function's return type does not
  // distinguish overloads. Some ABIs include it in the linker symbol.
  auto key = f.constrained || f.explicit_specialization ? f.symbol
                                                       : f.overload_name();
  compare(ctx, f.name, "function:" + key, std::move(definition));
}

void DefinitionIndex::add(const Context &ctx, const Variable &v,
                          std::span<const Token> specifiers,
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
  occurrences(definition.sites, specifiers);
  occurrences(definition.sites, declarator, specifiers.size());
  collect(ctx, v.init, v.type, definition);
  // Similarly, check the declared type after matching the object. C
  // linkage can give a namespace member an unqualified external name.
  auto &key = v.symbol == unqualified(v.name) ? v.symbol : v.name;
  compare(ctx, v.name, "object:" + key, std::move(definition));
}

void DefinitionIndex::add(const Context &ctx, const Template &pattern,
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
  compare(ctx, pattern.name, "template:" + pattern.name + ":" + *id,
          std::move(definition));
}

void DefinitionIndex::select_subobject(const Record &record,
                                       Operation operation,
                                       const Variable &field, size_t index,
                                       Selection next,
                                       const Function *declaration) {
  // A class can have more than one explicitly defaulted overload. Match
  // corresponding definitions, not all uses of the class in the program.
  next.owner = record.name;
  next.operation = operation;
  next.declared = declaration != nullptr;
  next.subobject = field.is_base ? "base '" + field.type->name + "'"
                                 : "member '" + field.name + "'";
  auto key = record.name + ":" + to_string(int(operation)) + ":" +
             (declaration ? declaration->symbol : string{}) + ":" +
             (record.is_union ? field.name : to_string(index));
  merge(std::move(key), std::move(next));
}

void DefinitionIndex::merge(string key, Selection next) {
  auto [it, inserted] = selections.try_emplace(std::move(key), std::move(next));
  if (inserted)
    return;
  auto &previous = it->second;
  if (!next.local && !previous.local && previous.symbol == next.symbol)
    return;
  auto operation = next.operation;
  bool assign =
      operation == Operation::CopyAssign || operation == Operation::MoveAssign;
  bool move =
      operation == Operation::Move || operation == Operation::MoveAssign;
  string kind = operation == Operation::Default ? "default"
                : move                          ? "move"
                                                : "copy";
  string member = assign ? "assignment operator" : "constructor";
  string origin = next.declared ? "defaulted " : "implicit ";
  conflict(next.use, previous.use, next.owner,
           origin + kind + " " + member + " selects different " + member +
               "s for " + next.subobject,
           assign ? "assignment" : "constructor", next.declaration,
           previous.declaration);
}

namespace {
bool compare_subobjects(const Record &record) {
  return !record.enclosing_function && !record.type->unit_local &&
         comparable(record.type) &&
         (!record.primary_template ||
          source_definition(record.primary_template->body));
}
} // namespace

// [basic.def.odr] An implicitly defined default constructor must select
// the same constructor for each corresponding subobject. Match by
// construction slot even when default arguments add different numbers
// of expressions to the two calls.
void DefinitionIndex::implicit_default(Expr init) {
  const auto &record = *init->type->record;
  if (record.default_ctor.method || !compare_subobjects(record))
    return;
  for (size_t i = 0; i < init->children.size(); ++i) {
    auto part = init->children[i];
    while (part && part->kind == N::Init && part->type && part->type->array() &&
           part->text == "default" && part->children.size() == 1)
      part = part->arg();
    if (!part || part->kind != N::Construct || !part->fn || !part->fn->ctor ||
        part->fn->symbol.empty())
      continue;
    auto field = record.is_union ? init->var : record.fields.at(i);
    if (!field)
      continue;
    auto &fn = *part->fn;
    select_subobject(record, Operation::Default, *field, i,
                     {init->loc, fn.loc, fn.symbol, fn.local});
  }
}

void DefinitionIndex::finish_unit(const Context &ctx) {
  // Only compare actual definitions. Merely naming a specialization
  // must not instantiate it. A replayed import is not a second definition.
  for (const auto &r : ctx.records) {
    if (!r.complete || (!r.primary_template && !ctx.reflections) ||
        !compare_subobjects(r))
      continue;
    const ReflectionStore::Published *injection = nullptr;
    if (ctx.reflections) {
      auto &published = ctx.reflections->published;
      if (auto it = published.find(&r); it != published.end()) {
        if (!it->second.loc)
          continue;
        injection = &it->second;
      }
    }
    if (!injection && (!r.primary_template || !ctx.instances.contains(r.type)))
      continue;
    Definition d{r.loc, {}};
    d.name = r.name;
    d.layout.observe(r);
    if (injection) {
      d.loc = injection->loc;
      d.attached = injection->attached;
      d.type = r.is_union ? "union" : "class";
      auto &sequence = d.characteristic.emplace();
      for (auto id : injection->members) {
        const auto &description = ctx.reflections->get(id, d.loc);
        sequence.push_back(description.key);
        type_use(d, description.type, description.loc);
      }
    }
    merge((r.primary_template ? "layout:" : "type:") + r.name, std::move(d));
  }
  // A definition can be identical while a dependent call selects a
  // different entity at a point of instantiation. Compare only bodies
  // actually required in both units. Do not instantiate extra templates.
  std::unordered_set<const Function *> live;
  for (const auto &[key, f] : ctx.instantiated)
    live.insert(f);
  // Walk retained definitions rather than the node arena. An abandoned
  // substitution, an unevaluated operand or a discarded statement can
  // also build a complete initialization tree.
  std::unordered_set<Expr> visited;
  std::unordered_set<const Record *> defaults, copies, moves, copy_assignments,
      move_assignments;
  std::unordered_set<const Function *> explicit_operations;
  // Only a memberwise transfer reaches the subobjects. A user-provided
  // call has its own body, and a union copies its object representation.
  auto transfer = [&](auto &&self, const Record &record, const Transfer &plan,
                      bool assignment, const Loc &use) -> void {
    if (plan.method || plan.deleted || record.is_union ||
        !compare_subobjects(record))
      return;
    if (plan.selected) {
      if (!plan.selected->defaulted_first() ||
          !explicit_operations.insert(plan.selected).second)
        return;
    } else {
      auto &seen = assignment
                       ? (plan.move ? move_assignments : copy_assignments)
                       : (plan.move ? moves : copies);
      if (!seen.insert(&record).second)
        return;
    }
    auto operation =
        assignment ? (plan.move ? Operation::MoveAssign : Operation::CopyAssign)
                   : (plan.move ? Operation::Move : Operation::Copy);
    for (size_t i = 0; i < record.fields.size(); ++i) {
      auto field = record.fields[i];
      if (!assignment && record.abstract && field->is_virtual_base)
        continue;
      auto part = field->type;
      while (part->array())
        part = part->elem;
      if (!part->object())
        continue;
      auto sub = transfer_for(part, assignment, plan.move,
                              plan.const_subobject(field, part));
      auto fn = sub.selected;
      auto symbol = fn ? fn->symbol
                       : part->plain->name + (sub.move           ? ":move"
                                              : sub.const_source ? ":const-copy"
                                                                 : ":copy");
      if (!symbol.empty())
        select_subobject(record, operation, *field, i,
                         {use, fn ? fn->loc : part->record->loc,
                          std::move(symbol), fn && fn->local},
                         plan.selected);
      self(self, *part->record, sub, assignment, use);
    }
  };
  auto visit = [&](auto &&self, Expr e) -> void {
    if (!e || !visited.insert(e).second)
      return;
    // Copy-initialization can retain just a name expression. The use
    // carries the selected parameter even when no call node is emitted.
    if (auto it = ctx.used_transfers.find(e); it != ctx.used_transfers.end()) {
      auto &item = it->second;
      auto step = transfer_for(item.type, false, item.move, item.const_source);
      transfer(transfer, *item.type->record, step, false, item.loc);
    }
    // [basic.def.odr] A generated assignment odr-uses the member
    // operators. The expression owns the use even when a trivial copy
    // emits no calls. Named calls may instead refer to a defaulted body.
    if (e->kind == N::Assign && e->type && e->type->object()) {
      auto rhs = e->arg(1);
      auto step =
          transfer_for(e->type, true, !rhs->lvalue, rhs->type->is_const);
      transfer(transfer, *e->type->record, step, true, e->loc);
    }
    if ((e->kind == N::Call || e->kind == N::Construct) && e->fn &&
        e->fn->defaulted_first() && transfer_member(*e->fn)) {
      auto step = declared_transfer(*e->fn);
      transfer(transfer, *e->fn->owner, step, !e->fn->ctor, e->loc);
    }
    if (auto it = ctx.transfer_calls.find(e); it != ctx.transfer_calls.end())
      for (auto &call : it->second)
        self(self, call.expression);
    if (e->children.empty())
      return;
    if (e->kind == N::Init && e->type && e->type->object() &&
        (e->text == "default" || e->text == "value") &&
        defaults.insert(e->type->record).second)
      implicit_default(e);
    if (e->kind == N::Construct && e->text == "inherited") {
      // The second child describes the inherited constructor's layout.
      // Its outer object does not invoke the implicit default constructor.
      self(self, e->arg());
      return;
    }
    for (auto child : e->children)
      self(self, child);
  };
  for (const auto &v : ctx.variables)
    if (v.storage == Storage::Global && !v.external)
      visit(visit, v.init);
  for (const auto &f : ctx.functions) {
    if (!f.instantiated || f.owner || live.contains(&f))
      visit(visit, f.body);
    if (!live.contains(&f) || f.local || f.owner || !f.body || !f.pattern ||
        f.explicit_specialization || f.symbol.empty() ||
        !source_definition(f.pattern->body))
      continue;
    Definition definition{f.loc, {}};
    if (comparable(f.result))
      definition.type = f.result->name;
    occurrences(definition.sites, f.pattern->body);
    collect_function(ctx, f, definition);
    compare(ctx, f.name, "specialization:" + f.symbol, std::move(definition));
  }
}

void DefinitionIndex::add_enum(const Context &ctx, Ty type, const Vars &members,
                               const Loc &loc, std::span<const Token> tokens,
                               bool attached) {
  if (type->unit_local || !source_definition(tokens))
    return;
  Definition definition{loc, sequence(tokens), type->elem->name};
  definition.attached = attached;
  occurrences(definition.sites, tokens);
  for (auto item : members)
    definition.uses.push_back({Use::Enumerator, item->loc, item->name,
                               to_string(item->folded->bits)});
  compare(ctx, type->name, "type:" + type->name, std::move(definition));
}

void DefinitionIndex::add(const Context &ctx, const Record &r, const Loc &loc,
                          std::span<const Token> tokens, bool attached) {
  if (r.type->unit_local || r.enclosing || r.enclosing_function ||
      r.primary_template || !source_definition(tokens) ||
      !tokens.back().is("}"))
    return;
  Definition definition{loc, sequence(tokens)};
  definition.attached = attached;
  occurrences(definition.sites, tokens);
  definition.layout.observe(r);
  for (auto field : r.fields) {
    type_use(definition, field->type, field->loc);
    collect(ctx, field->init, field->type, definition);
  }
  for (auto method : r.methods) {
    if (!method->declared_at || method->instantiated)
      continue;
    type_use(definition, method->result, method->loc);
    for (auto param : method->non_object_parameters())
      type_use(definition, param->type, param->loc);
    collect_function(ctx, *method, definition);
  }
  compare(ctx, r.name, "type:" + r.name, std::move(definition));
}
} // namespace cf::front
