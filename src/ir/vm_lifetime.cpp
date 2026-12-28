#include "ir/vm.hpp"
#include <algorithm>
#include <bit>

namespace cf::ir {
VM::Region::Complete *VM::Region::complete_at(size_t offset, uint32_t parent) {
  if (!parent && complete.incarnation)
    return &complete;
  if (!intervals)
    return nullptr;
  auto next = intervals->upper_bound({parent, offset});
  if (next == intervals->begin())
    return nullptr;
  auto &entry = *std::prev(next);
  if (entry.first.first != parent || offset >= entry.second.end)
    return nullptr;
  return &entry.second;
}

VM::PlacementKind VM::classify_placement(const Region::Complete &object,
                                         size_t start, size_t n,
                                         string_view type) const {
  if (!object.live || start + n > object.end ||
      (object.start == start && object.end == start + n && object.type == type))
    return PlacementKind::Complete;
  // [intro.object] Establish the relationship from the actual byte
  // range. Placement through the original buffer need not carry a
  // syntactic member projection. Bound the walk for old or mixed images.
  auto current = object.type;
  size_t relative = start - object.start;
  size_t extent = object.end - object.start;
  for (size_t depth = 0; depth < mod.members.size(); ++depth) {
    auto layout = mod.members.find(current);
    if (layout == mod.members.end() || size_t(layout->second.size) != extent)
      break;
    auto &fields = layout->second.fields;
    auto next = std::ranges::upper_bound(fields, int(relative), {},
                                         &MemberLayout::Field::offset);
    if (next == fields.begin())
      break;
    auto &field = *std::prev(next);
    relative -= field.offset;
    if (relative + n > size_t(field.size))
      break;
    extent = field.stride;
    relative %= extent;
    if (!relative && n == extent && field.type == type)
      return PlacementKind::Member;
    if (field.storage)
      return PlacementKind::Storage;
    if (relative + n > extent)
      break;
    current = field.type;
  }
  return PlacementKind::Complete;
}

void VM::begin_complete(Region &r, Value &p, size_t n, string_view type,
                        bool immutable, LifetimeTrace::Action action) {
  if (!n || p.origin.path || p.origin.allocation ||
      !r.allocator_blocks.empty() || (r.stride == n && r.array_element == type))
    return;
  // [intro.object] A storage buffer can provide space for a number of
  // independent complete objects. Ending a partly overlapped lifetime
  // invalidates pointers even to the untouched part of the old object.
  auto start = p.bits - p.origin.owner, end = start + n;
  uint32_t parent = 0;
  while (auto enclosing = r.complete_at(start, parent)) {
    auto kind = classify_placement(*enclosing, start, n, type);
    if (kind == PlacementKind::Member) {
      p.origin.incarnation = enclosing->incarnation;
      p.origin.subobject = true;
      return;
    }
    if (kind != PlacementKind::Storage)
      break;
    parent = enclosing->incarnation;
  }
  if (p.origin.subobject && !parent)
    return;
  Region::Complete previous;
  auto displaced = [&](const Region::Complete &object) {
    if (object.live && lifetime)
      lifetime->observe(observation_location(), steps, p.origin.owner,
                        object.type,
                        {LifetimeTrace::Action::Reuse, 0, object.incarnation,
                         object.start, object.end - object.start});
  };
  auto retire = [&](const Region::Complete &object) {
    if (object.start == start && object.end == end)
      previous = object;
    else
      displaced(object);
    if (object.live)
      r.end_object(object.start, object.end - object.start, object.type);
    if (!r.intervals)
      return;
    // A replacement of the storage provider invalidates every binding
    // made in it, even if the provider itself is transparently replaced.
    auto &index = *r.intervals;
    vector<uint32_t> pending;
    auto generation = object.incarnation;
    while (true) {
      auto it = index.lower_bound({generation, 0});
      while (it != index.end() && it->first.first == generation) {
        displaced(it->second);
        pending.push_back(it->second.incarnation);
        it = index.erase(it);
      }
      if (pending.empty())
        break;
      generation = pending.back();
      pending.pop_back();
    }
  };
  if (!parent && r.complete.incarnation) {
    retire(r.complete);
    r.complete = {};
  } else if (r.intervals) {
    // Intervals are disjoint. At most the immediate predecessor can
    // straddle the left boundary. Adjacent endpoints do not overlap.
    auto &index = *r.intervals;
    auto first = index.lower_bound({parent, start});
    if (first != index.begin() && std::prev(first)->first.first == parent &&
        std::prev(first)->second.end > start)
      --first;
    while (first != index.end() && first->first.first == parent &&
           first->first.second < end) {
      retire(first->second);
      first = index.erase(first);
    }
  }

  // [basic.life] An old pointer follows an exact, same-type replacement
  // of a non-const complete object, including after an explicit destructor.
  // A pointer to the raw storage does not acquire this identity.
  auto incarnation = previous.incarnation;
  if (!incarnation || previous.immutable || previous.type != type) {
    incarnation = ++r.last_incarnation;
    if (!incarnation)
      error("object incarnation limit exceeded", "E.vm.limit");
  }
  Region::Complete object{type, incarnation, immutable, true, start, end};
  if (!parent && n == r.bytes.size()) {
    r.complete = object;
    r.intervals.reset();
  } else {
    if (!r.intervals)
      r.intervals = std::make_unique<Region::Intervals>();
    r.intervals->emplace(std::pair{parent, start}, object);
  }
  p.origin.incarnation = incarnation;
  p.origin.subobject = false;
  if (lifetime)
    lifetime->observe(observation_location(), steps, p.origin.owner, type,
                      {action, previous.incarnation, incarnation, start, n},
                      previous.type);
}

void VM::check_incarnation(Region &r, Value p, size_t n) const {
  if (!p.origin.incarnation)
    return;
  auto off = p.bits - p.origin.owner;
  auto object = r.complete_at(off);
  while (object && object->incarnation != p.origin.incarnation) {
    auto child = r.complete_at(off, object->incarnation);
    if (!child)
      break;
    object = child;
  }
  if (!object || p.origin.incarnation != object->incarnation) {
    if (lifetime)
      lifetime->observe(observation_location(), steps, p.origin.owner,
                        object ? object->type : string_view{},
                        {LifetimeTrace::Action::Stale, p.origin.incarnation,
                         object ? object->incarnation : 0, off, n});
    ub("lifetime", "pointer designates an object replaced in the same storage");
  }
}

namespace {
// [conv.qual] Compare the qualification decompositions encoded by
// similar_type_id. A missing array bound can match a known bound at that
// level. Two different known bounds can never match each other.
bool similar_designations(string_view a, string_view b) {
  while (a != b) {
    if (a.empty() || b.empty() || a.front() != b.front())
      return false;
    if (a.front() == 'p') {
      a.remove_prefix(1);
      b.remove_prefix(1);
      continue;
    }
    if (a.front() != 'a' && a.front() != 'm')
      return false;
    auto i = a.find('.'), j = b.find('.');
    if (i == string_view::npos || j == string_view::npos)
      return false;
    auto x = a.substr(0, i), y = b.substr(0, j);
    if (x != y && x != "a0" && y != "a0")
      return false;
    a.remove_prefix(i + 1);
    b.remove_prefix(j + 1);
  }
  return true;
}
} // namespace

// [expr.const] The type belongs to the object designated before conversion
// to void*. An equal address or a matching representation is insufficient.
bool VM::matches_erased_type(Value p, string_view type) const {
  return p.bits && p.origin.owner && p.bits >= p.origin.lo &&
         p.bits < p.origin.hi && memory.contains(p.origin.owner) &&
         p.origin.erased_type &&
         similar_designations(*p.origin.erased_type, type);
}

// [expr.static.cast] The source is bounded by the base subobject. Only
// re-expand its bounds after identifying the derived object in the active
// region. A base does not inherit the surrounding array's arithmetic.
std::optional<VM::Value> VM::downcast(Value p, string_view type, uint64_t delta,
                                      bool allow_end) {
  auto it = memory.find(p.origin.owner);
  allow_end |= p.origin.empty_base();
  if (it == memory.end() || p.bits < p.origin.lo || p.bits > p.origin.hi ||
      (p.bits == p.origin.hi && !allow_end) ||
      p.bits < p.origin.owner || p.bits - p.origin.owner < delta)
    return {};
  auto &r = it->second;
  size_t start = p.bits - p.origin.owner - delta;
  using Range = std::optional<ObjectRange>;
  auto match = [&](string_view actual, size_t at, size_t size,
                   size_t stride) -> Range {
    if (start < at || start - at > size || !stride)
      return {};
    auto offset = (start - at) % stride;
    // A virtual adjustment may designate a zero-byte base at the
    // very end of the preceding element. Require a matching subobject
    // in the class layout, never infer one just from the address.
    if (allow_end && !offset && start > at && constant_subobject) {
      auto tail = constant_subobject({}, actual, stride, type);
      if (tail && !tail->size && tail->first == stride) {
        tail->first = start;
        return tail;
      }
    }
    if (start - at == size)
      return {};
    if (!offset && actual == type)
      return ObjectRange{at, size};
    if (!constant_subobject)
      return {};
    auto part = constant_subobject({}, actual, offset, type);
    if (part)
      part->first += start - offset;
    return part;
  };
  auto enclosing = [&]() -> Range {
    if (p.origin.path) {
      auto &path = paths[p.origin.path];
      auto &field = mod.unions.at(string(path.type)).fields.at(path.index);
      // The innermost stride used by lifetime tracking would flatten
      // the rows of a multidimensional array. Use its full declared type.
      return match(field.type, path.at, field.size, field.size);
    }
    if (r.stride)
      if (auto part = match(r.array_element, 0, r.bytes.size(), r.stride))
        return part;
    auto objects = [&](size_t probe) -> Range {
      auto object = r.complete_at(probe);
      while (object) {
        auto size = object->end - object->start;
        if (object->live)
          if (auto part = match(object->type, object->start, size, size))
            return part;
        object = r.complete_at(probe, object->incarnation);
      }
      return {};
    };
    if (auto part = objects(start))
      return part;
    if (allow_end && start)
      if (auto part = objects(start - 1); part && !part->size)
        return part;
    if (r.storage == Static && constant_subobject)
      return constant_subobject(symbol_at(p.bits, p.origin.owner).first, {},
                                start, type);
    return {};
  };
  auto bounds = enclosing();
  if (!bounds || bounds->first > start ||
      (bounds->size ? start - bounds->first >= bounds->size
                    : start != bounds->first || !bounds->base_stride) ||
      bounds->size > r.bytes.size() ||
      bounds->first > r.bytes.size() - bounds->size)
    return {};
  p.bits -= delta;
  p.origin.lo = p.origin.owner + bounds->first;
  p.origin.hi = p.origin.lo + bounds->size;
  p.origin.base_stride = bounds->base_stride;
  p.origin.subobject =
      p.origin.path || bounds->size != r.bytes.size() || p.origin.base_stride;
  return p;
}

bool VM::within_lifetime(Value p, uint64_t n) {
  if (!p.bits || !p.origin.owner)
    return false;
  auto it = memory.find(p.origin.owner);
  if (it == memory.end())
    return false;
  auto &r = it->second;
  if (strict && (r.unknown_binding || r.enclosing_local ||
                 (r.storage == Static && r.writable)))
    error("lifetime query depends on an object outside constant evaluation");
  bool empty = p.origin.empty_base() && p.bits == p.origin.lo;
  if (empty && n == uint64_t(p.origin.base_stride))
    n = 0;
  if (p.bits < p.origin.owner || p.bits < p.origin.lo || p.bits > p.origin.hi ||
      (p.bits == p.origin.hi && !empty))
    return false;
  size_t off = p.bits - p.origin.owner;
  if (off > r.bytes.size() || n > r.bytes.size() - off ||
      n > p.origin.hi - p.bits)
    return false;
  for (size_t id = p.origin.path; id; id = paths[id].parent) {
    auto &path = paths[id];
    auto uit = r.unions.find({path.at, path.type});
    if (uit == r.unions.end() || uit->second.index != path.index)
      return false;
  }
  auto object = r.complete_at(off);
  if (p.origin.incarnation) {
    while (object && object->incarnation != p.origin.incarnation)
      object = r.complete_at(off, object->incarnation);
    if (!object && empty && off) {
      object = r.complete_at(off - 1);
      while (object && object->incarnation != p.origin.incarnation)
        object = r.complete_at(off - 1, object->incarnation);
    }
    if (!object)
      return false;
  }
  if (object && !object->live)
    return false;
  // Ending the lifetime of a member does not end its enclosing object.
  if (object && !p.origin.subobject && !p.origin.path && off == object->start &&
      off + n == object->end)
    return true;
  return !n || string_view(r.initialized)
                       .substr(off, n)
                       .find_first_not_of(inactive_bytes) != string_view::npos;
}

bool VM::can_designate(string_view actual, string_view requested) const {
  auto it = mod.occupants.find(actual);
  // Earlier CFIR did not describe the types of subobjects at offset zero.
  return it == mod.occupants.end() ||
         std::ranges::find(it->second, requested) != it->second.end();
}

bool VM::array_element(const Region &r, Value p, size_t n,
                       string_view type) const {
  if (!n)
    return false;
  auto off = p.bits - p.origin.owner;
  auto same = [&](string_view id) {
    auto it = mod.occupants.find(id);
    return id == type ||
           (it != mod.occupants.end() && it->second.front() == type);
  };
  if (r.stride == n && off % n == 0 && same(r.array_element))
    return true;
  if (auto it = r.allocator_blocks.upper_bound(off);
      it != r.allocator_blocks.begin()) {
    auto &[start, block] = *--it;
    auto delta = off - start;
    if (delta % n == 0 && delta / n < block.size && same(block.type))
      return true;
  }
  if (p.origin.path) {
    auto &path = paths[p.origin.path];
    auto &field = mod.unions.at(string(path.type)).fields.at(path.index);
    if (field.element_type == type && size_t(field.element_size) == n &&
        off >= path.at && (off - path.at) % n == 0)
      return true;
  }
  return false;
}

VM::Value VM::launder(Value p, size_t n, size_t alignment, string_view type) {
  if (!std::has_single_bit(alignment) || type.empty())
    error("invalid launder layout");
  if (auto it = mod.occupants.find(type); it != mod.occupants.end())
    type = it->second.front();
  // Obtaining a pointer performs no load. It can designate uninitialized
  // storage and may be the first pointer to a replacement object.
  auto [r, off] = resolve(p, 0, false, alignment, true);
  if (off == r->bytes.size() || p.bits == p.origin.hi)
    ub("bounds", "launder requires the address of an object");
  if (p.origin.path) {
    // [basic.compound] A union and its members are pointer-interconvertible.
    // The old member's path need not identify the currently active member.
    auto path = paths[p.origin.path];
    if (!path.subobject && off == path.at && type == hex_bytes(path.type)) {
      p.origin.path = path.parent;
      p.origin.hi = p.bits + path.extent;
      p.origin.base_stride = 0;
    } else {
      auto it = r->unions.find({path.at, path.type});
      if (it == r->unions.end())
        ub("union", "launder found no active member of the union");
      auto &field =
          mod.unions.at(string(path.type)).fields.at(it->second.index);
      if (off == path.at && n && !can_designate(field.type, type))
        ub("lifetime", "no similarly typed object in the active union member");
      if (it->second.index != path.index && off == path.at && !path.subobject) {
        path.index = it->second.index;
        p.origin.path = intern(path);
        p.origin.hi = p.bits + field.size;
        p.origin.base_stride = 0;
      }
    }
    for (auto id = p.origin.path; id; id = paths[id].parent) {
      auto &part = paths[id];
      auto it = r->unions.find({part.at, part.type});
      if (it == r->unions.end() || it->second.index != part.index)
        ub("union", "launder through an inactive enclosing member");
    }
  }
  if (n > p.origin.hi - p.bits || n > r->bytes.size() - off)
    ub("bounds", "launder would extend the reachable storage");
  // A pointer to a row reaches its enclosing array. An element of
  // the row only reaches the row itself, even at the same address.
  if (n && n == r->stride && type == r->array_element && off % n == 0 &&
      (p.origin.lo > p.origin.owner ||
       p.origin.hi < p.origin.owner + r->bytes.size()))
    ub("bounds", "launder would make an enclosing array reachable");
  auto object = r->complete_at(off);
  bool complete = false;
  while (object) {
    auto it = mod.occupants.find(object->type);
    if (off == object->start && it != mod.occupants.end() &&
        it->second.front() == type) {
      complete = object->live && n == object->end - off;
      break;
    }
    auto child = r->complete_at(off, object->incarnation);
    if (!child || n > child->end - off)
      break;
    object = child;
  }
  if (object) {
    if (n && (n > object->end - off ||
              (off == object->start && !p.origin.path && !p.origin.subobject &&
               !can_designate(object->type, type))))
      ub("lifetime", "no similarly typed object at the replacement address");
    p.origin.incarnation = object->incarnation;
  } else if (p.origin.incarnation)
    ub("lifetime", "launder found no replacement object");

  // All the bytes of a live provider can belong to a destroyed object.
  // Its own identity remains valid even when the nested bytes are inactive.
  if (complete)
    return p;
  // [ptr.launder] C++26 also admits an element of a live array before
  // the element's lifetime starts. Do not activate or initialize it.
  if (mod.dialect.year >= 26 && array_element(*r, p, n, type))
    return p;
  auto states = string_view(r->initialized).substr(off, n ? n : 1);
  if (states.find_first_not_of(inactive_bytes) == string_view::npos) {
    auto it = r->active.find(off);
    bool live = it != r->active.end() &&
                std::ranges::any_of(it->second, [&](const auto &item) {
                  return item.size == n && can_designate(item.type, type);
                });
    if (!live)
      ub("lifetime", "launder requires a live object");
  }
  return p;
}
} // namespace cf::ir
