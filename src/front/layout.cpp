#include "front/layout.hpp"
#include "front/reference.hpp"
#include <algorithm>
#include <climits>
#include <map>
#include <numeric>

namespace cf::front {
bool empty_class(Ty type) {
  if (!type->object() || type->record->is_union ||
      !type->record->virtual_bases.empty() || type->record->polymorphic())
    return false;
  for (auto [at, pad] : type->record->padding)
    if (pad->bit_width)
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
  if (r->fields.size() != r->bases.size() || !r->padding.empty()) {
    if (data_owner)
      return false;
    data_owner = r;
  }
  return true;
}

Vars declarations(Record *r) {
  Vars result;
  auto pad = r->padding.begin();
  // Virtual bases occur once each at the start of fields, including
  // inherited ones with no corresponding direct edge.
  size_t first = 0;
  while (first < r->fields.size() && r->fields[first]->is_base)
    ++first;
  for (size_t i = first; i <= r->fields.size(); ++i) {
    while (pad != r->padding.end() && pad->first == i) {
      result.push_back(pad->second);
      ++pad;
    }
    if (i < r->fields.size())
      result.push_back(r->fields[i]);
  }
  return result;
}

Vars data_members(Record *r) {
  Records bases;
  Record *owner = nullptr;
  if (!hierarchy(r, bases, owner) || !owner)
    return {};
  return declarations(owner);
}

// Cache within a single query. Template instantiation may complete other
// records between queries, and repeated member types form a DAG.
class Layout {
  bool exclude_overlapping;
  std::unordered_map<Record *, bool> standard_records;
  std::map<std::pair<Ty, Ty>, bool> pairs;

  bool check(Record *r) {
    if (!r->virtual_bases.empty() || r->polymorphic())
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
    // Only non-static data members participate in union compatibility.
    auto x = a->is_union ? a->fields : data_members(a),
         y = b->is_union ? b->fields : data_members(b);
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
  explicit Layout(bool exclude_overlapping = false)
      : exclude_overlapping(exclude_overlapping) {}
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
      // [class.mem.general] With a nonzero __has_cpp_attribute result,
      // N5050 stops even at two matching no_unique_address members.
      if (x->no_unique_address != y->no_unique_address ||
          (exclude_overlapping && x->no_unique_address) ||
          x->alignment != y->alignment || x->bit_width != y->bit_width ||
          !compatible(x->type, y->type))
        break;
    }
    return i;
  }
};
} // namespace
bool standard_layout(Ty type) { return Layout{}.standard(type); }
bool layout_compatible(Ty a, Ty b, const Dialect &dialect) {
  return Layout{dialect.year >= 26}.compatible(a, b);
}
int64_t common_bits(Ty a, Ty b, const Dialect &dialect) {
  Layout layout{dialect.year >= 26};
  if (!a->object() || !b->object() || a->record->is_union ||
      b->record->is_union || !layout.standard(a) || !layout.standard(b))
    return 0;
  auto x = data_members(a->record), y = data_members(b->record);
  auto count = layout.prefix(x, y);
  int64_t end = 0;
  for (size_t i = 0; i < count; ++i) {
    if (x[i]->offset != y[i]->offset || x[i]->bit_shift != y[i]->bit_shift)
      break;
    if (x[i]->bit_width != 0) {
      end = int64_t(x[i]->offset) * 8;
      end += x[i]->is_bit_field() ? x[i]->bit_shift + x[i]->value_bits()
                                  : int64_t(x[i]->type->size()) * 8;
    }
  }
  return end;
}

// [meta.member] A byte in the common initial sequence can also be the
// address of an unrelated potentially-overlapping member. Determine the
// admissible member offsets from the declarations, independently of the
// byte extent used by union lifetime checks.
vector<int> member_relation_offsets(Ty first, Ty second,
                                    const Dialect &dialect) {
  Layout layout{dialect.year >= 26};
  auto a = first->record;
  if (first->member_function() || !layout.standard(a->type))
    return {};
  if (a->is_union)
    return {};
  auto member_type = [](auto &&self, Variable *field, Ty element) -> Ty {
    if (field->is_bit_field())
      return nullptr;
    if (similar_types(field->type, element))
      return field->type;
    // The enclosing anonymous union can be layout-compatible even if
    // the two selected alternatives are not. Use their declared types,
    // before qualification conversions on the member pointers.
    if (field->injects_members())
      for (auto nested : field->type->record->fields)
        if (!nested->offset)
          if (auto type = self(self, nested, element))
            return type;
    return nullptr;
  };
  auto x = data_members(a);
  if (!second) {
    for (auto field : x) {
      if (field->is_bit_field() && field->name.empty())
        continue;
      if (!field->offset && member_type(member_type, field, first->elem))
        return {0};
      break;
    }
    return {};
  }

  auto b = second->record;
  if (second->member_function() || b->is_union || !layout.standard(b->type))
    return {};
  auto y = data_members(b);
  auto count = layout.prefix(x, y);
  vector<int> result;
  for (size_t i = 0; i < count; ++i) {
    if (x[i]->offset != y[i]->offset || x[i]->bit_shift != y[i]->bit_shift)
      break;
    Ty lhs = member_type(member_type, x[i], first->elem);
    Ty rhs = member_type(member_type, y[i], second->elem);
    if (lhs && rhs && layout.compatible(lhs, rhs))
      result.push_back(x[i]->offset);
  }
  return result;
}

BitGroup bit_group(Variable *field) {
  if (field->bit_width <= 0 || !field->owner || field->owner->is_union)
    return {field, field};
  // Include unnamed fields in declaration order. A zero-width field
  // separates memory locations even if it adds no storage.
  auto members = declarations(field->owner);
  auto first = std::ranges::find(members, field);
  if (first == members.end())
    return {field, field};
  auto last = first;
  while (first != members.begin() && first[-1]->bit_width > 0)
    --first;
  while (last + 1 != members.end() && last[1]->bit_width > 0)
    ++last;
  return {*first, *last};
}

namespace {
bool has_type_at(Ty container, int container_offset, Ty target_plain,
                 int target_offset, bool as_base = false) {
  if (!container || target_offset < container_offset)
    return false;
  if (container->array()) {
    if (container->count <= 0 || container->elem->size() <= 0)
      return false;
    int stride = container->elem->size();
    int idx = (target_offset - container_offset) / stride;
    if (idx >= container->count)
      return false;
    return has_type_at(container->elem, container_offset + idx * stride,
                       target_plain, target_offset);
  }
  if (!container->object() ||
      target_offset >= container_offset + std::max(1, container->size()))
    return false;
  if (container->plain == target_plain && container_offset == target_offset)
    return true;
  for (auto f : container->record->fields)
    if (!(as_base && f->is_virtual_base) &&
        has_type_at(f->type, container_offset + f->offset, target_plain,
                    target_offset, f->is_base))
      return true;
  return false;
}

bool existing_has_type_at(const Record &record, const Variable *stop,
                          Ty target_plain, int target_offset) {
  for (auto existing : record.fields) {
    if (existing == stop)
      break;
    if (has_type_at(existing->type, existing->offset, target_plain,
                    target_offset, existing->is_base))
      return true;
  }
  return false;
}

bool incoming_conflicts(const Record &record, const Variable *stop, Ty incoming,
                        int incoming_offset, bool as_base = false) {
  if (!incoming)
    return false;
  if (incoming->array()) {
    if (incoming->count <= 0 || incoming->elem->size() <= 0)
      return false;
    int limit = record.size + 1;
    int stride = incoming->elem->size();
    for (int i = 0; i < incoming->count && incoming_offset + i * stride < limit;
         ++i)
      if (incoming_conflicts(record, stop, incoming->elem,
                             incoming_offset + i * stride))
        return true;
    return false;
  }
  if (!incoming->object())
    return false;
  if (existing_has_type_at(record, stop, incoming->plain, incoming_offset))
    return true;
  for (auto f : incoming->record->fields)
    if (!(as_base && f->is_virtual_base) &&
        incoming_conflicts(record, stop, f->type, incoming_offset + f->offset,
                           f->is_base))
      return true;
  return false;
}
} // namespace

static int required_alignment(Ty type) {
  while (type->array())
    type = type->elem;
  if (!type->object())
    return 1;
  auto r = type->record;
  return std::max(r->declared_alignment.requested, r->required_alignment);
}

int field_alignment(Ty type, int packing) {
  int natural = type->ref() ? 8 : type->align();
  if (!packing || natural <= packing)
    return natural;
  return std::max(packing, required_alignment(type));
}

int access_packing(const Variable &field) {
  auto r = field.owner;
  if (!r || (!field.packing && !r->end_packing && !field.is_bit_field()))
    return 0;
  // A bit-field can share an earlier allocation unit. If packing
  // changed at the closing brace, account for the array stride too.
  int natural = field.type->ref() ? 8 : field.type->align();
  int alignment = std::gcd(std::gcd(r->align, r->size), field.offset);
  return alignment < std::min(natural, 8) ? alignment : 0;
}

void align_base(Record &record, Variable &base) {
  base.packing = record.packing;
  base.alignment = field_alignment(base.type, base.packing);
  record.align = std::max(record.align, base.alignment);
  record.required_alignment =
      std::max(record.required_alignment, required_alignment(base.type));
}

void place_field(Record &record, Variable &field, const Target &target) {
  auto type = field.type;
  record.required_alignment =
      std::max({record.required_alignment, required_alignment(type),
                field.declared_alignment.requested});
  int bytes = type->ref() ? 8 : type->size();
  int width = field.bit_width;
  int align = field.alignment;
  bool windows = target.windows_x64();
  bool union_bits = target.abi == Target::MSVC && record.is_union && width >= 0;
  // On Windows a zero-width field affects layout only immediately
  // after a nonzero bit-field. It ends the preceding allocation unit
  // and can raise both the next offset and the structure's alignment.
  if (windows && width == 0 && !record.unit_bytes) {
    field.offset = record.is_union ? 0 : record.size;
    return;
  }
  // MSVC reserves a unit for a union bit-field but does not use it
  // to raise the alignment of the union.
  bool share = width > 0 && !record.is_union && record.unit_bytes == bytes &&
               width <= bytes * 8 - record.used_bits;
  if (!union_bits && (windows ? !share : width != 0))
    record.align = std::max(record.align, align);
  // Allocation units are aligned to the declared type. Adjacent fields
  // share one unit when their storage sizes agree and the new value fits.
  if (share) {
    field.offset = record.size - bytes;
    field.bit_shift = record.used_bits;
    record.used_bits += width;
    return;
  }
  record.used_bits = record.unit_bytes = 0;
  field.bit_shift = 0;
  if (!record.is_union && !field.is_base && field.no_unique_address &&
      width < 0 && empty_class(type)) {
    if (!incoming_conflicts(record, &field, type, 0)) {
      field.offset = 0;
      return;
    }
    int cand = int(align_up(std::max(1, record.size), align));
    while (incoming_conflicts(record, &field, type, cand))
      cand = int(align_up(cand + 1, align));
    if (int64_t(cand) + bytes > INT_MAX / 2)
      fail(field.loc, "class size exceeds implementation limit");
    field.offset = cand;
    record.size = std::max(record.size, cand + bytes);
    return;
  }
  field.offset = record.is_union ? 0 : int(align_up(record.size, align));
  if (!record.is_union && width < 0 && (type->object() || type->array())) {
    while (incoming_conflicts(record, &field, type, field.offset))
      field.offset = int(align_up(field.offset + 1, align));
  }
  if (width == 0 && !union_bits)
    bytes = 0;
  else if (width > 0) {
    if (width > bytes * 8)
      bytes = int((int64_t(width) + 7) / 8);
    else {
      record.used_bits = width;
      record.unit_bytes = bytes;
    }
  }
  if (int64_t(field.offset) + bytes > INT_MAX / 2)
    fail(field.loc, "class size exceeds implementation limit");
  record.size = std::max(record.size, field.offset + bytes);
}

// Report final positions, including changes made by virtual dispatch
// layout and empty base placement. An observer must never complete a
// class, evaluate a member initializer or perform another lookup.
void observe_layout(Context &ctx, const Record &r, string_view origin) {
  SemanticEvent event(ctx, "layout.class", "class.mem.general", r.loc);
  if (!event)
    return;
  event.entity(r.type);
  auto &row = event.row();
  row["target_type"] = r.name;
  row["layout_origin"] = origin;
  row["class_key"] = r.is_union ? "union" : r.is_class ? "class" : "struct";
  row["size"] = r.size;
  row["alignment"] = r.align;
  if (r.packing)
    row["packing"] = int(r.packing);
  if (r.end_packing)
    row["end_packing"] = int(r.end_packing);
  row["base_size"] = r.base_size();
  row["table_count"] = unsigned(r.tables.size());
  if (r.declared_alignment.requested >= 0)
    row["requested_alignment"] = r.declared_alignment.requested;

  // Include unnamed bit-fields in declaration order. A run of adjacent
  // non-zero-width bit-fields shares a memory location even across
  // allocation units. A union has separate alternative members.
  Json::Array slots;
  row["slot_count"] = unsigned(r.fields.size() + r.padding.size());
  unsigned group = 0;
  auto describe = [&](const Variable &v) {
    auto t = v.type;
    auto bytes = t->ref() ? 8 : t->size();
    if (v.is_base)
      bytes = base_extent(t, ctx.opt.target);
    auto align = v.alignment ? v.alignment : t->ref() ? 8 : t->align();
    auto role = v.is_virtual_base                    ? "virtual-base"
                : v.is_base                          ? "base"
                : r.lambda                           ? "capture"
                : v.anonymous_union                  ? "anonymous-union"
                : v.anonymous_struct                 ? "anonymous-struct"
                : v.is_bit_field() && v.name.empty() ? "unnamed-bit-field"
                                                     : "member";
    Json slot{{"name", v.name},           {"type", t->name},
              {"location", v.loc.json()}, {"role", role},
              {"offset", v.offset},       {"alignment", align}};
    if (v.is_virtual_base)
      slot["link_offset"] = v.link_offset;
    if (v.vtordisp)
      slot["vtordisp"] = v.offset - 4;
    if (v.vbtable_index)
      slot["vbtable_index"] = v.vbtable_index;
    if (v.no_unique_address)
      slot["no_unique_address"] = true;
    if (v.mutable_field)
      slot["mutable"] = true;
    if (v.packing)
      slot["packing"] = int(v.packing);
    if (v.declared_alignment.requested >= 0)
      slot["requested_alignment"] = v.declared_alignment.requested;
    if (v.is_bit_field()) {
      slot["bit_shift"] = v.bit_shift;
      slot["bit_width"] = v.bit_width;
      slot["value_bits"] = v.value_bits();
      bytes = v.bit_width ? std::max(bytes, int((int64_t(v.bit_width) + 7) / 8))
                          : 0;
    }
    if (v.bit_width > 0) {
      if (!group || r.is_union)
        group = unsigned(slots.size() + 1);
      slot["bit_group"] = group;
    } else
      group = 0;
    slot["bytes"] = bytes;
    slots.push_back(std::move(slot));
  };
  auto pad = r.padding.begin();
  for (size_t i = 0; i <= r.fields.size() && slots.size() < 32; ++i) {
    while (pad != r.padding.end() && pad->first == i && slots.size() < 32) {
      describe(*pad->second);
      ++pad;
    }
    if (i < r.fields.size() && slots.size() < 32)
      describe(*r.fields[i]);
  }
  row["slots"] = std::move(slots);
  event.finish("complete");
}

static void reflow_members(Record &record, const Target &target) {
  record.used_bits = record.unit_bytes = 0;
  for (auto field : declarations(&record))
    place_field(record, *field, target);
}

// A chain of single empty bases contributes no bytes when embedded.
// Consecutive empty bases, however, already occupy distinct positions.
static bool zero_size_base(Ty type) {
  if (!empty_class(type))
    return false;
  while (!type->record->bases.empty()) {
    if (type->record->bases.size() != 1)
      return false;
    type = type->record->bases.front()->type;
  }
  return true;
}

int base_extent(Ty type, const Target &target) {
  if (target.windows_x64() && target.abi == Target::MSVC &&
      zero_size_base(type))
    return 0;
  return type->record->base_size();
}

static bool leading_empty_base(Ty type) {
  while (!type->record->bases.empty() && !type->record->polymorphic() &&
         !type->record->has_vbptr())
    type = type->record->bases.front()->type;
  return empty_class(type);
}

// In Microsoft's default layout an empty base can share the next member's
// storage. Keep a gap when the previous base itself ends in an empty
// subobject and the next one starts with an empty base.
static bool trailing_empty_object(Ty type) {
  for (;;) {
    Ty last = nullptr;
    int offset = -1;
    for (auto field : type->record->fields) {
      auto t = field->type;
      while (t->array())
        t = t->elem;
      if (t->object() && field->offset >= offset) {
        offset = field->offset;
        last = t;
      }
    }
    if (!last)
      return empty_class(type);
    type = last;
  }
}

// [class.mi] Microsoft x64 shares the first available non-virtual
// base's vbptr. Its inherited slots keep their indices even when a
// newly named virtual base occurs earlier in construction order.
static void place_vbptr(Record &r, int end) {
  Variable *sharing = nullptr;
  for (auto base : r.bases) {
    if (!base->is_virtual_base && base->type->record->has_vbptr()) {
      sharing = base;
      break;
    }
  }
  int at;
  int next = 1;
  if (sharing) {
    auto parent = sharing->type->record;
    at = sharing->offset + parent->virtual_bases.front()->link_offset;
    next += int(parent->virtual_bases.size());
  } else {
    int align = r.packing ? std::min(8, int(r.packing)) : 8;
    at = int(align_up(end, align));
    // Insert after the ordinary bases. Preserve alignment and the gaps
    // between fields, including bit-fields sharing an allocation unit.
    int shift = int(align_up(at + 8 - end, r.align));
    if (int64_t(r.size) + shift > INT_MAX / 2)
      fail(r.loc, "class size exceeds implementation limit", "E.class.size");
    for (auto field : r.fields)
      if (!field->is_virtual_base && field->offset >= end)
        field->offset += shift;
    for (auto &entry : r.padding)
      entry.second->offset += shift;
    r.size += shift;
    r.align = std::max(r.align, align);
  }
  for (auto field : r.virtual_bases) {
    field->link_offset = at;
    if (sharing)
      if (auto inherited =
              sharing->type->record->virtual_base(field->type->record)) {
        field->vbtable_index = inherited->vbtable_index;
        continue;
      }
    field->vbtable_index = next++;
  }
}

bool place_microsoft_bases(Record &record, const Target &target) {
  // Only change physical offsets. Construction and destruction still
  // traverse the declared base list in [class.base.init] order.
  bool primary = false;
  Ty previous = nullptr;
  record.size = 0;
  if (!record.virtual_bases.empty())
    record.align = 1;
  for (bool dynamic : {true, false}) {
    for (auto base : record.bases) {
      if (base->is_virtual_base)
        continue;
      auto t = base->type;
      if (t->record->primary_vfptr() != dynamic)
        continue;
      primary |= dynamic;
      record.align = std::max(record.align, base->alignment);
      bool trailing = !dynamic && previous && trailing_empty_object(previous);
      int gap = trailing && leading_empty_base(t);
      base->offset = int(align_up(record.size + gap, base->alignment));
      if (trailing)
        while (incoming_conflicts(record, base, t, base->offset))
          base->offset = int(align_up(base->offset + 1, base->alignment));
      int bytes = base_extent(t, target);
      if (int64_t(base->offset) + bytes > INT_MAX / 2)
        fail(base->loc, "class size exceeds implementation limit",
             "E.class.size");
      record.size = base->offset + bytes;
      previous = t;
    }
  }
  int end = record.size;
  reflow_members(record, target);
  if (!record.virtual_bases.empty())
    place_vbptr(record, end);
  return primary;
}

// The address of a trailing ordinary empty base is adjusted to the
// last byte of the non-virtual part, before final class alignment.
// Do this before placing any shared bases that follow it.
static int ordinary_base_end(Record &r, int end) {
  int extent = end;
  for (auto base : r.bases) {
    if (base->is_virtual_base || base->offset != end ||
        !zero_size_base(base->type))
      continue;
    if (incoming_conflicts(r, nullptr, base->type, end - 1)) {
      extent = end + 1;
      continue;
    }
    base->offset = end - 1;
    base->alignment = 1;
  }
  return extent;
}

// Microsoft x64 puts the non-virtual part first. A zero-size virtual
// base can designate its end or coincide with the following base.
// Consecutive empty bases get a four-byte displacement gap, as do
// adjacent subobjects that end and start with empty bases.
void place_virtual_bases(Record &r, const Target &target) {
  const bool microsoft = r.has_vbptr();
  r.embedded_size = int(align_up(r.size, r.align));
  if (microsoft)
    r.embedded_size =
        int(align_up(ordinary_base_end(r, r.embedded_size), r.align));
  r.size = r.embedded_size;
  Ty previous = nullptr;
  for (auto field : r.virtual_bases) {
    auto t = field->type;
    r.align = std::max(r.align, field->alignment);
    int a = field_alignment(t, r.packing);
    bool trailing = microsoft && previous && trailing_empty_object(previous);
    if (field->vtordisp || (trailing && leading_empty_base(t))) {
      int gap_align = r.packing ? std::min(4, int(r.packing)) : 4;
      r.size = int(align_up(r.size, gap_align)) + 4;
    }
    field->offset = int(align_up(r.size, a));
    // Preserve distinct addresses for a base and a nested subobject
    // of the same type even if one consumes no storage.
    if (trailing)
      while (incoming_conflicts(r, field, t, field->offset, true))
        field->offset = int(align_up(field->offset + 1, a));
    int bytes = microsoft ? base_extent(t, target) : t->record->base_size();
    if (int64_t(field->offset) + bytes > INT_MAX / 2)
      fail(field->loc, "class size exceeds implementation limit",
           "E.class.size");
    r.size = field->offset + bytes;
    previous = t;
  }
}

static void place_empty_bases(Record &record, const Target &target) {
  if (record.bases.empty() || !standard_layout(record.type))
    return;
  // [class.mem.general] Every base subobject and the first member
  // of a standard-layout class have the address of the class object.
  int size = 0;
  for (auto base : record.bases) {
    base->offset = 0;
    if (!empty_class(base->type))
      size = base->type->record->base_size();
  }
  record.size = size;
  reflow_members(record, target);
}

void finish_layout(Record &record, const Target &target) {
  place_empty_bases(record, target);
  // Microsoft lays out the non-virtual part of a base before rounding
  // for an alignment on the class itself. A derived member can use
  // that final padding, but not padding required by an aligned field.
  int natural = record.align;
  auto requested = record.declared_alignment.requested;
  if (target.abi == Target::MSVC && requested > record.align) {
    if (!record.embedded_size)
      record.embedded_size =
          int(align_up(std::max(1, record.size), record.align));
    record.align = requested;
  }
  // MSVC rounds the size at the closing brace. A change inside the
  // body can leave alignof(T) larger than the alignment of the stride.
  int stride = record.align;
  if (target.abi == Target::MSVC && record.end_packing)
    stride = std::max({std::min(stride, int(record.end_packing)), requested,
                       record.required_alignment});
  record.size = int(align_up(std::max(1, record.size), stride));
  if (target.windows_x64() && target.abi == Target::MSVC &&
      record.virtual_bases.empty()) {
    int end = ordinary_base_end(record, record.base_size());
    if (record.embedded_size)
      record.embedded_size = int(align_up(end, natural));
    record.size = std::max(record.size, int(align_up(end, stride)));
  }
  record.complete = true;
}
} // namespace cf::front
