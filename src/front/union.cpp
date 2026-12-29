#include "front/union.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include <algorithm>

namespace cf::front {
vector<MemberProjection> member_projections(Record &record) {
  vector<MemberProjection> result;
  Vars path;
  unsigned serial = 0;
  auto add = [&](auto &&walk, Record &r, int delta, bool variant) -> void {
    variant = variant || r.is_union;
    for (auto field : r.fields) {
      if (field->is_base || field->is_bit_field() || field->type->ref())
        continue;
      path.push_back(field);
      int at = delta + field->offset;
      if (field->injects_members())
        walk(walk, *field->type->record, at, variant);
      else
        result.push_back({path, at, variant ? ++serial : 0});
      path.pop_back();
    }
  };
  add(add, record, 0, false);
  return result;
}

uint64_t data_member_bits(Ty type, Variable *field) {
  auto parent = type->record;
  if (parent->has_anonymous_struct)
    for (auto &projection : member_projections(*parent))
      if (projection.path.back() == field)
        return type->member_bits(projection.offset) |
               (uint64_t(projection.selector) << anonymous_shift);

  // Ordinary unions have zero displacement. Preserve the ordinal so
  // applying a pointer to member can still check its lifetime.
  auto holder = parent->anonymous_holder(field->name);
  auto direct = holder ? holder : field;
  auto displacement =
      parent->is_union
          ? std::ranges::find(parent->fields, direct) - parent->fields.begin()
          : direct->offset;
  auto bits = type->member_bits(displacement);
  if (holder) {
    auto &fields = holder->type->record->fields;
    auto index = std::ranges::find(fields, field) - fields.begin();
    bits |= uint64_t(index + 1) << anonymous_shift;
  }
  return bits;
}

bool loses_array_bound(Ty source, Ty target) {
  while (source->k == target->k && source->plain != target->plain) {
    if (source->array()) {
      if (source->count && !target->count)
        return true;
    } else if (!source->ptr() && !source->member())
      break;
    source = source->elem;
    target = target->elem;
  }
  return false;
}

string similar_type_id(Ty type) {
  if (type->ptr())
    return "p" + similar_type_id(type->elem);
  if (type->member())
    return "m" + hex_bytes(type->record->name) + "." +
           similar_type_id(type->elem);
  if (type->array())
    return "a" + to_string(type->count) + "." + similar_type_id(type->elem);
  return hex_bytes(type->plain->name);
}

namespace {
void occupants(Ty type, vector<string> &ids) {
  auto id = similar_type_id(type);
  if (std::ranges::find(ids, id) != ids.end())
    return;
  ids.push_back(std::move(id));
  if (type->array())
    occupants(type->elem, ids);
  else if (type->object()) {
    for (auto field : type->record->fields)
      if (!field->offset && !field->is_bit_field() && !field->type->ref())
        occupants(field->type, ids);
    for (auto base : type->record->virtual_bases)
      if (!base->offset)
        occupants(base->type, ids);
  }
}
} // namespace

string describe_type(ir::Module &module, Ty type) {
  auto name = hex_bytes(type->plain->name);
  auto [it, inserted] = module.occupants.try_emplace(name);
  if (!inserted)
    return name;
  occupants(type, it->second);
  if (!type->object() || !type->record->complete || type->record->is_union)
    return name;

  ir::MemberLayout layout{type->size()};
  for (auto field : type->record->fields) {
    // [intro.object] A replacement of the same type can continue a
    // direct member. A potentially-overlapping subobject needs separate
    // treatment, as do active member changes in a union.
    if (field->is_base || field->no_unique_address || field->is_bit_field() ||
        field->type->ref() || !field->type->size())
      continue;
    auto element = field->type;
    bool storage = false;
    if (element->array()) {
      element = element->elem;
      storage = element->k == K::UChar ||
                (element->k == K::Enum && element->plain->name == "std::byte" &&
                 element->ir_type() == ir::U8);
      while (element->array())
        element = element->elem;
    }
    layout.fields.push_back({field->offset, field->type->size(),
                             element->size(), describe_type(module, element),
                             storage});
  }
  if (!layout.fields.empty())
    module.members.emplace(name, std::move(layout));
  return name;
}

namespace {
ir::UnionLayout layout_of(Record &record, ir::Module &module) {
  const auto &dialect = module.dialect;
  ir::UnionLayout layout{record.size};
  bool standard = standard_layout(record.type);
  for (auto field : record.fields) {
    auto ctor = default_construction_of(field->type);
    ir::UnionLayout::Field candidate{field->name, field->type->size(),
                                     ctor.trivial && !ctor.deleted};
    candidate.type = describe_type(module, field->type);
    if (field->type->array()) {
      Ty item = field->type->elem;
      while (item->array())
        item = item->elem;
      candidate.element_size = item->size();
      candidate.element_type = similar_type_id(item);
      if (candidate.implicit && field->type->elem->scalar())
        candidate.scalar_element = item->name;
    }
    if (standard && field->type->object() && !field->type->record->is_union)
      for (auto other : record.fields) {
        auto end = common_bits(field->type, other->type, dialect);
        candidate.common.push_back(int(end / 8));
        candidate.common_tail.push_back(int(end % 8));
      }
    if (std::ranges::all_of(candidate.common_tail,
                            [](int bits) { return !bits; }))
      candidate.common_tail.clear();
    layout.fields.push_back(std::move(candidate));
  }
  return layout;
}
} // namespace

void describe_union(ir::Module &module, Record &record) {
  if (!module.unions.contains(record.name))
    module.unions.emplace(record.name, layout_of(record, module));
}

int Lower::union_field(int p, Variable *field, bool initialize) {
  auto parent = field->owner;
  if (!checked || !parent || !parent->is_union)
    return p;
  describe_union(module, *parent);
  auto found = std::ranges::find(parent->fields, field);
  auto index = found - parent->fields.begin();
  int address = b.emit(ir::UnionField, ir::Ptr, {p}, index, 0, parent->name);
  if (initialize)
    b.emit(ir::UnionActivate, ir::Void, {address});
  return address;
}

void Lower::activate_assignment(int dest, Expr lhs) {
  if (!checked)
    return;
  // [class.union] Only the syntactic member chain in the left operand
  // can create objects. Stop at a pointer dereference, even if its value
  // was obtained by taking the address of the inactive member.
  int depth = 0;
  while (lhs) {
    if (lhs->kind == N::Field) {
      if (lhs->var->owner && lhs->var->owner->is_union)
        ++depth;
      lhs = lhs->arg();
    } else if (lhs->kind == N::Deref && lhs->text == "[]") {
      auto sum = lhs->arg();
      if (sum->kind != N::Binary || sum->text != "+")
        break;
      auto p = sum->arg();
      if (p->kind != N::Address || p->text != "decay" ||
          !p->arg()->type->array())
        break;
      lhs = p->arg();
    } else
      break;
  }
  if (depth)
    b.emit(ir::UnionActivate, ir::Void, {dest}, depth);
}
} // namespace cf::front
