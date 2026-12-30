#include "front/lower.hpp"
#include <algorithm>

namespace cf::front {
bool const_object(Ty type) {
  while (type->array())
    type = type->elem;
  return type->is_const;
}
// Skip large arrays with no mutable elements. References are slots in
// the object representation, not subobjects of the referred-to type.
bool has_mutable(Ty t) {
  while (t->array())
    t = t->elem;
  if (!t->object())
    return false;
  for (auto field : t->record->fields)
    if (field->mutable_field || has_mutable(field->type))
      return true;
  return false;
}
namespace {
void mark_bits(string &mask, Ty type, size_t at, const ir::Data *image,
               bool as_base = false) {
  if (type->array()) {
    if (!has_mutable(type->elem))
      return;
    for (int i = 0; i < type->count; ++i)
      mark_bits(mask, type->elem, at + i * type->elem->size(), image);
  } else if (type->object()) {
    // Overlapping union variants can disagree on mutability. Only the
    // active one has a lifetime in a materialized constant image.
    Variable *variant = nullptr;
    if (image && type->record->is_union) {
      auto active = std::ranges::find_if(image->active, [&](const auto &state) {
        return state.offset == int(at) && state.type == type->record->name;
      });
      if (active == image->active.end() || active->index < 0)
        return;
      variant = type->record->fields.at(active->index);
    }
    for (auto f : type->record->fields) {
      if (variant && f != variant)
        continue;
      if (as_base && f->is_virtual_base)
        continue;
      size_t start = at + f->offset;
      if (!f->mutable_field)
        mark_bits(mask, f->type, start, image, f->is_base);
      else if (f->is_bit_field()) {
        for (int bit = f->bit_shift; bit < f->bit_shift + f->value_bits();
             ++bit)
          mask.at(start + bit / 8) |= char(1U << (bit % 8));
      } else
        std::fill_n(mask.begin() + start, f->type->size(), char(0xff));
    }
  }
}
} // namespace
string mutable_mask(Ty type, const ir::Data *image) {
  if (!has_mutable(type))
    return {};
  string mask(type->size(), '\0');
  mark_bits(mask, type, 0, image);
  return mask;
}
void Lower::protect(int p, Ty type) {
  auto mask = mutable_mask(type);
  if (mask.empty()) {
    b.emit(ir::Freeze, ir::Void, {p});
    return;
  }
  string name = ".Lcf.mutable." + to_string(module.data.size());
  module.data.push_back({name, std::move(mask), 1, true, true});
  int bits = b.emit(ir::Addr, ir::Ptr, {}, 0, 0, name);
  b.emit(ir::Freeze, ir::Void, {p, bits});
}
} // namespace cf::front
