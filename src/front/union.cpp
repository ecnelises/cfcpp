#include "front/union.hpp"
#include "front/layout.hpp"
#include "front/lower.hpp"
#include <algorithm>

namespace cf::front {
namespace {
ir::UnionLayout layout_of(Record &record, const Dialect &dialect) {
  ir::UnionLayout layout{record.size};
  bool standard = standard_layout(record.type);
  for (auto field : record.fields) {
    auto ctor = default_construction_of(field->type);
    ir::UnionLayout::Field candidate{field->name, field->type->size(),
                                     ctor.trivial && !ctor.deleted};
    if (field->type->array()) {
      Ty item = field->type->elem;
      while (item->array())
        item = item->elem;
      candidate.element_size = item->size();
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
    module.unions.emplace(record.name, layout_of(record, module.dialect));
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
