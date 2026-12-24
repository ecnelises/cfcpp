#include "front/layout.hpp"
#include "front/parser.hpp"
#include "front/reflection.hpp"
#include "ir/vm.hpp"
#include <algorithm>
#include <bit>
#include <climits>

namespace cf::front {
namespace {
bool identifier(Context &ctx, const string &name, Loc loc) {
  if (name.empty() || name.contains('\\') || name.contains('\0') ||
      keyword(name) || name == "contract_assert")
    return false;
  auto tokens = lex(name, loc.file, ctx.opt.dialect);
  return !tokens.empty() && tokens.front().id() && tokens.front().text == name;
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
    if (!identifier(ctx, name, loc))
      invalid("invalid member identifier");
  }
  MemberOptions options;
  constexpr auto absent = uint64_t(1) << 40;
  options.no_unique_address = args[6] != 0;
  if (args[4] != absent) {
    Parser p(ctx, {});
    p.complete_class(t, loc);
    if (args[4] > 16 || !std::has_single_bit(args[4]) ||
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
  for (auto a : args.subspan(7)) {
    auto &value = get(a, loc);
    if ((value.kind != Entity::Value && value.kind != Entity::Object) ||
        value.type->array())
      invalid("invalid annotation value");
    options.values.push_back(a);
    spec.key += ":" + hex_bytes(value.key);
  }
  auto id = intern(std::move(spec));
  descriptions.try_emplace(id, std::move(options));
  return id;
}

uint64_t ReflectionStore::define(uint64_t id, Operands members, Loc loc) {
  auto &r = get(id, loc);
  auto t = r.type;
  if (!r.represents_type() || !t->object() || t != t->plain ||
      t->record->complete)
    fail(loc, "define_aggregate requires an incomplete unqualified class",
         "E.constexpr");
  Parser p(ctx, {});
  auto &record = *t->record;
  // Validate the whole sequence and compute layout before publishing any
  // members. An invalid description cannot leave a half-defined class.
  Record body = record;
  std::unordered_set<string> names;
  vector<std::pair<Variable *, uint64_t>> fields;
  for (auto member : members) {
    auto &spec = get(member, loc);
    if (spec.kind != Entity::MemberSpec)
      fail(loc, "expected a data member description", "E.constexpr");
    auto u = spec.type;
    if (u->plain != t)
      p.complete_class(u, loc);
    if (u->incomplete() || (record.is_union && u->ref()) ||
        (u->object() && u->record->abstract))
      fail(loc, "invalid member type in aggregate definition", "E.constexpr");
    if (!spec.name.empty() && spec.name != "_" &&
        !names.insert(spec.name).second)
      fail(loc, "duplicate member '" + spec.name + "' in aggregate definition",
           "E.constexpr");
    const auto &options = descriptions.at(member);
    auto v = ctx.variable(spec.name, u, spec.loc, Storage::Field);
    v->owner = &record;
    v->declared_at = ++body.declaration_count;
    v->alignment = std::max(options.alignment, u->ref() ? 8 : u->align());
    v->bit_width = options.width;
    place_field(body, *v);
    if (v->name.empty())
      body.padding.emplace_back(body.fields.size(), v);
    else {
      body.fields.push_back(v);
      fields.emplace_back(v, member);
    }
  }
  body.size = int(align_up(std::max(1, body.size), body.align));
  body.complete = true;
  record = std::move(body);
  ctx.pending_classes.erase(t);
  if (auto it = ctx.instances.find(t); it != ctx.instances.end())
    it->second.from_primary = false;
  p.complete_special_members(record);
  for (auto [field, member] : fields)
    for (auto a : descriptions.at(member).values)
      annotate(variable(field), a, field->loc);
  return id;
}
} // namespace cf::front
