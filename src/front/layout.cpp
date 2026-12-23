#include "front/layout.hpp"
#include <algorithm>
#include <map>

namespace cf::front {
bool empty_class(Ty type) {
  if (!type->object() || type->record->is_union || type->record->polymorphic())
    return false;
  return std::ranges::all_of(type->record->fields, [](Variable *field) {
    return field->is_base && empty_class(field->type);
  });
}

namespace {
using Records = std::unordered_set<Record *>;

// [class.prop] Traverse the non-base subobjects that can have offset
// zero. An array contributes its element, a union all alternatives.
bool intersects(Ty type, const Records &bases, Records &visited) {
  while (type->array())
    type = type->elem;
  if (!type->object())
    return false;
  auto r = type->record;
  if (bases.contains(r))
    return true;
  if (!visited.insert(r).second)
    return false;
  for (auto field : r->fields) {
    if (field->is_base)
      continue;
    if (intersects(field->type, bases, visited))
      return true;
    if (!r->is_union)
      break;
  }
  return false;
}

// All bases must be distinct. The non-static data members of a
// standard-layout hierarchy must be declared in a single class.
bool hierarchy(Record *r, Records &bases, Record *&data_owner) {
  for (auto base : r->bases) {
    auto parent = base->type->record;
    if (!bases.insert(parent).second || !hierarchy(parent, bases, data_owner))
      return false;
  }
  if (r->fields.size() != r->bases.size()) {
    if (data_owner)
      return false;
    data_owner = r;
  }
  return true;
}

Vars data_members(Record *r) {
  Records bases;
  Record *owner = nullptr;
  if (!hierarchy(r, bases, owner) || !owner)
    return {};
  return Vars(owner->fields.begin() + owner->bases.size(), owner->fields.end());
}

// Cache within a single query. Template instantiation may complete other
// records between queries, and repeated member types form a DAG.
class Layout {
  std::unordered_map<Record *, bool> standard_records;
  std::map<std::pair<Ty, Ty>, bool> pairs;

  bool check(Record *r) {
    if (r->polymorphic())
      return false;
    Records bases;
    Record *owner = nullptr;
    if (!hierarchy(r, bases, owner))
      return false;
    std::optional<Access> access;
    for (auto field : r->fields) {
      if (!standard(field->type))
        return false;
      if (field->is_base)
        continue;
      if (access && *access != field->access)
        return false;
      if (!access && !bases.empty()) {
        Records visited;
        if (intersects(field->type, bases, visited))
          return false;
      }
      access = field->access;
    }
    return true;
  }

  bool classes(Record *a, Record *b) {
    if (a->is_union != b->is_union)
      return false;
    auto x = data_members(a), y = data_members(b);
    if (x.size() != y.size())
      return false;
    if (!a->is_union)
      return prefix(x, y) == x.size();
    // Match union alternatives as a multiset, including duplicates.
    for (auto field : x) {
      auto match = std::ranges::find_if(
          y, [&](Variable *v) { return compatible(field->type, v->type); });
      if (match == y.end())
        return false;
      y.erase(match);
    }
    return true;
  }

public:
  bool standard(Ty type) {
    while (type->array())
      type = type->elem;
    if (!type->object())
      return type->scalar();
    auto r = type->record;
    if (auto it = standard_records.find(r); it != standard_records.end())
      return it->second;
    return standard_records.emplace(r, check(r)).first->second;
  }
  bool compatible(Ty a, Ty b) {
    a = a->plain;
    b = b->plain;
    if (a == b)
      return true;
    if (a->k == K::Enum && b->k == K::Enum)
      return a->elem == b->elem;
    if (!a->object() || !b->object() || !standard(a) || !standard(b))
      return false;
    auto key = std::pair{a, b};
    if (auto it = pairs.find(key); it != pairs.end())
      return it->second;
    return pairs.emplace(key, classes(a->record, b->record)).first->second;
  }
  size_t prefix(const Vars &a, const Vars &b) {
    size_t i = 0;
    for (; i < std::min(a.size(), b.size()); ++i) {
      auto x = a[i], y = b[i];
      if (x->alignment != y->alignment || !compatible(x->type, y->type))
        break;
    }
    return i;
  }
};
} // namespace
bool standard_layout(Ty type) { return Layout{}.standard(type); }
bool layout_compatible(Ty a, Ty b) { return Layout{}.compatible(a, b); }
int common_bytes(Ty a, Ty b) {
  Layout layout;
  if (!a->object() || !b->object() || a->record->is_union ||
      b->record->is_union || !layout.standard(a) || !layout.standard(b))
    return 0;
  auto x = data_members(a->record), y = data_members(b->record);
  auto count = layout.prefix(x, y);
  int end = 0;
  for (size_t i = 0; i < count; ++i) {
    if (x[i]->offset != y[i]->offset)
      break;
    end = x[i]->offset + x[i]->type->size();
  }
  return end;
}

void place_empty_bases(Record &record) {
  if (record.bases.empty() || !standard_layout(record.type))
    return;
  // [class.mem.general] Every base subobject and the first member
  // of a standard-layout class have the address of the class object.
  int size = 0;
  for (auto base : record.bases) {
    base->offset = 0;
    if (!empty_class(base->type))
      size = base->type->size();
  }
  for (auto field : record.fields) {
    if (field->is_base)
      continue;
    field->offset = int(align_up(size, field->alignment));
    size = field->offset + field->type->size();
  }
  record.size = size;
}
} // namespace cf::front
