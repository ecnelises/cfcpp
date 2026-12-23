#include "front/union.hpp"
#include "front/lower.hpp"
#include <algorithm>

namespace cf::front {
namespace {
// Restrict common-sequence inspection to layouts for which the frontend
// can establish the standard-layout requirements from the stored fields.
bool simple_layout(Ty type) {
  while (type->array())
    type = type->elem;
  if (!type->object())
    return !type->ref();
  auto record = type->record;
  if (record->polymorphic() || !record->bases.empty())
    return false;
  for (auto field : record->fields)
    if (field->access != record->fields.front()->access ||
        !simple_layout(field->type))
      return false;
  return true;
}
int common_bytes(Ty a, Ty b) {
  if (!a->object() || !b->object() || a->record->is_union ||
      b->record->is_union)
    return 0;
  auto &first = a->record->fields;
  auto &second = b->record->fields;
  int limit = 0;
  for (size_t i = 0; i < std::min(first.size(), second.size()); ++i) {
    auto x = first[i], y = second[i];
    if (x->type->plain != y->type->plain || x->offset != y->offset ||
        x->type->align() != y->type->align())
      break;
    limit = x->offset + x->type->size();
  }
  return limit;
}
ir::UnionLayout layout_of(Record &record) {
  ir::UnionLayout layout{record.size};
  bool standard = simple_layout(record.type);
  for (auto field : record.fields) {
    auto ctor = default_construction_of(field->type);
    ir::UnionLayout::Field candidate{field->name, field->type->size(),
                                     ctor.trivial && !ctor.deleted};
    if (standard && field->type->object() && !field->type->record->is_union)
      for (auto other : record.fields)
        candidate.common.push_back(common_bytes(field->type, other->type));
    layout.fields.push_back(std::move(candidate));
  }
  return layout;
}
} // namespace

void describe_union(ir::Module &module, Record &record) {
  if (!module.unions.contains(record.name))
    module.unions.emplace(record.name, layout_of(record));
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
