#include "base/utf8.hpp"
#include "front/layout.hpp"
#include "front/match.hpp"
#include "front/reflection.hpp"
#include "front/unicode.hpp"
#include "ir/vm.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::front {
namespace {
// [meta.reflection.define.aggregate] A name is already encoded text.
// Applying source translation phases here would interpret escapes and
// turn malformed text into a lexer error outside the reflection query.
bool identifier(Context &ctx, const string &name) {
  if (name.empty() || keyword(name) || name == "contract_assert" ||
      alternative(name) != name)
    return false;
  vector<uint32_t> units;
  for (size_t i = 0; i < name.size();) {
    auto cp = read_utf8(name, i);
    if (!cp || !unicode::identifier(*cp, units.empty(), ctx.opt.dialect.year))
      return false;
    units.push_back(*cp);
  }
  return unicode::normalized(units);
}
} // namespace

uint64_t ReflectionStore::member_spec(ir::VM &vm, Operands args, Loc loc) {
  auto invalid = [&](string why) {
    fail(loc, "data_member_spec: " + why, "E.reflect.exception");
  };
  auto &r = get(args.front(), loc);
  auto t = r.type;
  if (!r.represents_type() || t->k == K::Void || t->k == K::Fn)
    invalid("expected an object or reference type");
  bool named = args[1] != 0;
  string name;
  if (named) {
    if (!args[3] || args[3] > vm.memory_limit)
      invalid("invalid identifier length");
    name = vm.read(args[2], args[3]);
    if (!identifier(ctx, name))
      invalid("invalid member identifier");
  }
  MemberOptions options;
  constexpr auto absent = uint64_t(1) << 40;
  options.no_unique_address = args[6] != 0;
  if (args[4] != absent) {
    Parser p(ctx, {});
    p.complete_class(t, loc);
    if ((t->incomplete() && !t->ref()) || args[4] > 4096 ||
        !std::has_single_bit(args[4]) ||
        int(args[4]) < (t->ref() ? 8 : t->align()))
      invalid("invalid member alignment");
    options.alignment = int(args[4]);
  }
  if (args[5] != absent) {
    if ((!t->integral() && t->k != K::Enum) || options.alignment ||
        options.no_unique_address || args[5] > INT_MAX || (named && !args[5]) ||
        (!named && (t->is_const || t->is_volatile)))
      invalid("invalid bit-field description");
    options.width = int(args[5]);
  }
  if (!named && (options.width < 0 || args.size() > 7))
    invalid("only unannotated bit-fields can be unnamed");
  Reflection spec{Entity::MemberSpec, name, t, loc};
  spec.key = hex_bytes(t->name) + ":" + hex_bytes(name) + ":" +
             to_string(options.alignment) + ":" + to_string(options.width) +
             ":" + to_string(options.no_unique_address);
  // Validate the original reflection before constant_of can erase a
  // reference type. Description identity uses the resulting constants.
  for (auto a : args.subspan(7)) {
    auto &source = get(a, loc);
    auto type = source.type;
    if (!type || source.represents_type() || source.kind == Entity::Binding ||
        type->ref() || type->array() || type->k == K::Fn || type->k == K::Void)
      invalid("invalid annotation value");
    auto constant = operation(vm, "constant_of", {&a, 1}, loc);
    options.values.push_back(constant);
    spec.key += ":" + hex_bytes(get(constant, loc).key);
  }
  auto id = intern(std::move(spec));
  descriptions.try_emplace(id, std::move(options));
  return id;
}

uint64_t ReflectionStore::define(EvaluationContext &evaluation, uint64_t id,
                                 Operands members, Loc loc) {
  if (evaluation.mode != EvaluationContext::Mode::Block)
    fail(loc, "declaration injection requires a consteval block",
         "E.constexpr");
  auto &r = get(id, loc);
  auto t = r.type;
  if (!r.represents_type() || !t->object() || t != t->plain ||
      t->record->complete)
    fail(loc, "define_aggregate requires an incomplete unqualified class",
         "E.constexpr");
  Parser p(ctx, {});
  auto &record = *t->record;
  if (record.enclosing != evaluation.owner ||
      record.enclosing_function != evaluation.function)
    fail(loc,
         "class and consteval block have different enclosing class or "
         "function scopes",
         "E.constexpr");
  if (evaluation.staged(t))
    fail(loc, "duplicate injected definition of '" + t->name + "'",
         "E.constexpr");

  // The declaration's locus follows the entire core constant expression.
  // Keep fields, layout and annotations private even during later queries
  // in this evaluation. Do not consume a pending class specialization yet.
  EvaluationContext::Injection injection{record, loc};
  auto &body = injection.body;
  std::unordered_set<string> names;
  injection.fields.reserve(members.size());
  for (auto member : members) {
    auto &spec = get(member, loc);
    if (spec.kind != Entity::MemberSpec)
      fail(loc, "expected a data member description", "E.constexpr");
    auto u = spec.type;
    auto element = u;
    while (element->array())
      element = element->elem;
    if (element->plain != t)
      p.complete_class(element, loc);
    if (u->incomplete() || (record.is_union && u->ref()) ||
        (element->object() && element->record->abstract))
      fail(loc, "invalid member type in aggregate definition", "E.constexpr");
    if (!spec.name.empty() && spec.name != "_" &&
        !names.insert(spec.name).second)
      fail(loc, "duplicate member '" + spec.name + "' in aggregate definition",
           "E.constexpr");
    const auto &options = descriptions.at(member);
    auto v = &injection.fields
                  .emplace_back(
                      Variable{spec.name, u, spec.loc, Storage::Field}, member)
                  .first;
    v->owner = &record;
    v->declared_at = ++body.declaration_count;
    v->alignment = std::max(options.alignment, u->ref() ? 8 : u->align());
    if (options.alignment)
      v->declared_alignment.requested = options.alignment;
    v->bit_width = options.width;
    v->no_unique_address = options.no_unique_address;
    place_field(body, *v, ctx.opt.target);
    if (v->name.empty())
      body.padding.emplace_back(body.fields.size(), v);
    else
      body.fields.push_back(v);
  }
  body.fields.clear();
  body.padding.clear();
  body.size = int(align_up(std::max(1, body.size), body.align));
  body.complete = true;
  evaluation.pending.push_back(std::move(injection));
  return id;
}

void ReflectionStore::commit(EvaluationContext &evaluation) {
  auto &pending = evaluation.pending;
  // A query may itself have required a pending specialization. Check all
  // destinations again before making any generated definition reachable.
  for (auto &item : pending)
    if (item.body.type->record->complete)
      fail(item.loc, "class completed during declaration injection",
           "E.constexpr");
  Parser p(ctx, {});
  for (auto &item : pending) {
    auto &body = item.body;
    auto t = body.type;
    SemanticEvent event(ctx, "reflection.publish",
                        "meta.reflection.define.aggregate", item.observed_at);
    event.entity(t);
    if (event) {
      event.row()["member_count"] = int(item.fields.size());
      event.row()["size"] = body.size;
      event.row()["alignment"] = body.align;
    }
    for (auto &[field, member] : item.fields) {
      auto v = &ctx.variables.emplace_back(std::move(field));
      if (v->name.empty()) {
        body.padding.emplace_back(body.fields.size(), v);
      } else {
        body.fields.push_back(v);
        for (auto a : descriptions.at(member).values)
          annotate(variable(v), a, v->loc);
      }
    }
    auto &record = *t->record;
    record = std::move(body);
    ctx.pending_classes.erase(t);
    ctx.pending_member_classes.erase(t);
    if (record.primary_template && ctx.instances.contains(t))
      declare_specialization(ctx, t, item.observed_at, false);
    observe_layout(ctx, record, "reflection");
    p.complete_special_members(record);
    if (ctx.opt.track_definitions()) {
      auto &definition = published[&record];
      if (evaluation.track_definition) {
        definition.loc = item.observed_at;
        definition.attached = !evaluation.module.empty();
        for (const auto &field : item.fields)
          definition.members.push_back(field.second);
      }
    }
    event.finish("published");
  }
  pending.clear();
}
} // namespace cf::front
