#include "ir/vm.hpp"
#include <algorithm>
#include <ranges>

namespace cf::ir {
std::strong_ordering
VM::MemberPath::operator<=>(const MemberPath &) const = default;

size_t VM::intern(MemberPath path) {
  auto [it, fresh] = path_ids.try_emplace(path, paths.size());
  if (fresh) {
    if (paths.size() > 1000000)
      error("union path limit exceeded", "E.vm.limit");
    paths.push_back(path);
  }
  return it->second;
}

VM::Value VM::project(Value p, const Inst &inst, uint64_t index) {
  auto [region, off] = resolve(p, 0);
  auto &layout = mod.unions.at(inst.symbol);
  if (index >= layout.fields.size())
    ub("member", "invalid pointer to a union member");
  if (size_t(layout.size) > p.origin.hi - p.bits ||
      size_t(layout.size) > region->bytes.size() - off)
    ub("bounds", "union extends past its enclosing object");
  p.origin.path =
      intern({p.origin.path, off, inst.symbol, layout.size, int(index), false});
  p.origin.lo = p.bits;
  p.origin.hi = p.bits + layout.fields.at(index).size;
  p.origin.base_stride = 0;
  return p;
}

void VM::check_members(const Region &r, Value p, size_t n, bool writing,
                       int bit_end) const {
  size_t at = p.bits - p.origin.owner;
  for (size_t id = p.origin.path; id; id = paths[id].parent) {
    auto &path = paths[id];
    auto it = r.unions.find({path.at, path.type});
    if (it != r.unions.end() && it->second.index == path.index)
      continue;
    // [class.mem] A read of a member in the common initial sequence
    // can designate the corresponding member of the active struct.
    // [expr.const] forbids this exception during constant evaluation.
    if (!strict && !writing && path.subobject && it != r.unions.end()) {
      auto layout = mod.unions.find(path.type);
      if (layout != mod.unions.end()) {
        auto &field = layout->second.fields.at(path.index);
        auto &common = field.common;
        auto current = size_t(it->second.index);
        if (current < common.size() && at >= path.at) {
          auto limit = size_t(common[current]);
          auto relative = at - path.at;
          if (bit_end && relative <= limit) {
            auto tail =
                field.common_tail.empty() ? 0 : field.common_tail[current];
            if (size_t(bit_end) <= 8 * (limit - relative) + tail)
              continue;
          } else if (relative < limit && n <= limit - relative)
            continue;
        }
      }
    }
    auto message =
        "access to inactive member of union '" + string(path.type) + "'";
    if (auto layout = mod.unions.find(path.type); layout != mod.unions.end())
      message += " (" + layout->second.fields.at(path.index).name + ")";
    ub("union", std::move(message));
  }
}

// A subobject and its containing unions can all start at the same byte.
// Preserve the path to the destination when replacing nested objects.
void VM::forget_members(Region &r, Value p, size_t n) {
  auto base = p.bits - p.origin.owner;
  auto it = r.unions.lower_bound({base, {}});
  while (it != r.unions.end() && it->first.first < base + n) {
    auto &[at, type] = it->first;
    bool keep = size_t(it->second.extent) > base + n - at;
    for (size_t id = p.origin.path; !keep && id; id = paths[id].parent)
      keep = paths[id].type == type && paths[id].at == at;
    if (keep)
      ++it;
    else
      it = r.unions.erase(it);
  }
}

void VM::copy_members(Region &dst, Value a, const Region &src, Value b,
                      size_t n) {
  if (!n || (dst.unions.empty() && src.unions.empty()))
    return;
  auto from = b.bits - b.origin.owner, to = a.bits - a.origin.owner;
  // Snapshot first for overlapping memmove and self-assignment.
  decltype(dst.unions) copied;
  for (auto it = src.unions.lower_bound({from, {}});
       it != src.unions.end() && it->first.first < from + n; ++it) {
    auto &[at, type] = it->first;
    if (size_t(it->second.extent) > from + n - at)
      continue;
    bool enclosing = false;
    for (size_t id = b.origin.path; id; id = paths[id].parent)
      if (paths[id].type == type && paths[id].at == at)
        enclosing = true;
    if (!enclosing)
      copied.emplace(Region::UnionKey{to + (at - from), type}, it->second);
  }
  forget_members(dst, a, n);
  dst.unions.insert(copied.begin(), copied.end());
}

void VM::activate(Value p, size_t count, bool explicit_init) {
  if (!p.origin.path)
    return;
  auto &r = *resolve(p, 0, true).first;
  vector<size_t> order;
  for (auto id = p.origin.path; id && order.size() < count;
       id = paths[id].parent)
    order.push_back(id);
  // There may be several unions at one address, as in u.outer.inner.i.
  // Begin lifetimes from the outside in, after both operands were evaluated.
  for (auto id : std::views::reverse(order)) {
    auto &path = paths[id];
    auto layout = mod.unions.find(path.type);
    if (layout == mod.unions.end() ||
        (!explicit_init && !layout->second.fields.at(path.index).implicit))
      continue;
    Region::UnionKey key{path.at, path.type};
    auto active = r.unions.find(key);
    const auto &field = layout->second.fields.at(path.index);
    bool array_assignment =
        !explicit_init && mod.dialect.year >= 26 && field.element_size;
    if (active == r.unions.end() || active->second.index != path.index) {
      Value base = p;
      base.bits = p.origin.owner + path.at;
      base.origin.path = path.parent;
      forget_members(r, base, path.extent);
      r.unions.emplace(key, Region::ActiveMember{path.extent, path.index});
      // No initialization is performed by lifetime creation. In particular,
      // a partial assignment must not reveal a prior member's equal bytes.
      r.forget(path.at, path.extent);
      r.initialized.replace(path.at, path.extent, path.extent,
                            array_assignment ? Inactive : r.initial);
      if (choices && choices->options.objects() && !explicit_init &&
          field.element_size) {
        // [basic.memobj] These are hypotheses about the lifetimes that
        // start with the array. Only subsequent execution can rule out
        // an interpretation. Starting a lifetime writes no value.
        auto stride = unsigned(field.element_size);
        auto elements = unsigned(field.size) / stride;
        auto offset = p.bits - p.origin.owner;
        if (offset < path.at || offset - path.at >= size_t(field.size))
          ub("bounds", "assignment outside a union array");
        if (field.scalar_element.empty())
          ++choices->creations.unsupported;
        else if (elements > CreationSet::max_elements)
          ++choices->creations.oversize;
        else if (elements > 1) {
          auto assigned = unsigned((offset - path.at) / stride);
          // Visit the ordinary VM policy first in each edition.
          auto initial =
              array_assignment ? 1u << assigned : (1u << elements) - 1;
          auto mask = choices->select_objects(
              string(path.type) + "." + field.name,
              {elements, assigned, initial, field.scalar_element,
               !array_assignment},
              unsigned(current->id), unsigned(steps), observation_location());
          for (unsigned i = 0; i < elements; ++i)
            r.initialized.replace(path.at + i * stride, stride, stride,
                                  mask & (1u << i) ? r.initial : Inactive);
        }
      }
    }
    if (array_assignment) {
      // Only the selected union elemental subobject is needed for this
      // assignment. Leave the other elements and any live fields intact.
      auto offset = p.bits - p.origin.owner;
      if (offset < path.at || offset - path.at >= size_t(field.size))
        ub("bounds", "assignment outside a union array");
      auto start = offset - (offset - path.at) % field.element_size;
      if (string_view(r.initialized)
              .substr(start, field.element_size)
              .find_first_not_of(inactive_elements) == string_view::npos)
        r.initialized.replace(start, field.element_size, field.element_size,
                              r.initial);
    }
  }
}
} // namespace cf::ir
