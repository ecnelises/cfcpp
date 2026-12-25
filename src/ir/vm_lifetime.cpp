#include "ir/vm.hpp"
#include <algorithm>
#include <bit>

namespace cf::ir {
void VM::begin_complete(Region &r, Value &p, size_t n, string_view type,
                        bool immutable, LifetimeTrace::Action action) {
  if (!n || p.bits != p.origin.owner || n != r.bytes.size() || p.origin.path ||
      p.origin.subobject || p.origin.allocation ||
      !r.allocator_blocks.empty() || (r.stride == n && r.array_element == type))
    return;
  auto &object = r.complete;
  auto previous = object;
  // [basic.life] An old pointer follows an exact, same-type replacement
  // of a non-const complete object, including after an explicit destructor.
  // A pointer to the raw storage does not acquire this identity.
  if (!object.incarnation || object.immutable || object.type != type) {
    if (++object.incarnation == 0)
      error("object incarnation limit exceeded", "E.vm.limit");
  }
  object.type = type;
  object.immutable = immutable;
  object.live = true;
  p.origin.incarnation = object.incarnation;
  if (lifetime)
    lifetime->observe(observation_location(), steps, p.origin.owner, type,
                      {action, previous.incarnation, object.incarnation, 0, n},
                      previous.type);
}

void VM::check_incarnation(const Region &r, Value p) const {
  if (p.origin.incarnation && p.origin.incarnation != r.complete.incarnation) {
    if (lifetime)
      lifetime->observe(
          observation_location(), steps, p.origin.owner, r.complete.type,
          {LifetimeTrace::Action::Stale, p.origin.incarnation,
           r.complete.incarnation, p.bits - p.origin.owner, r.bytes.size()});
    ub("lifetime", "pointer designates an object replaced in the same storage");
  }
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
  auto &object = r->complete;
  if (object.incarnation) {
    if (!off && n && !p.origin.path && !p.origin.subobject &&
        !can_designate(object.type, type))
      ub("lifetime", "no similarly typed object at the replacement address");
    p.origin.incarnation = object.incarnation;
  }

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
