#include "ir/vm.hpp"
#include <bit>

namespace cf::ir {
void VM::check_allocation(uint64_t allocation) const {
  // A release higher up the resource chain also invalidates all suballocations.
  while (allocation) {
    auto it = resource_allocations.find(allocation);
    if (it == resource_allocations.end())
      ub("lifetime", "access to a released memory resource allocation");
    allocation = it->second.backing.origin.allocation;
  }
}

VM::Value VM::memory_resource(string_view name, const vector<Value> &args) {
  if (name == "__cf_pmr_release" && args.size() == 1) {
    auto resource = args.front().bits;
    std::erase_if(resource_allocations, [&](const auto &item) {
      return item.second.resource.bits == resource;
    });
    return 0;
  }
  if (name == "__cf_pmr_owner" && args.size() == 1) {
    auto it = resource_allocations.find(args.front().origin.allocation);
    if (it == resource_allocations.end())
      ub("deallocation", "no live allocation for this memory resource pointer");
    auto owner = it->second.resource;
    return memory.contains(owner.origin.owner) ? owner : Value{};
  }
  if (args.size() == 4 &&
      (name == "__cf_pmr_allocate" || name == "__cf_pmr_deallocate")) {
    auto p = args[1];
    auto size = args[2].bits, alignment = args[3].bits;
    if (!std::has_single_bit(alignment))
      ub("precondition", "memory resource alignment is not a power of two");
    if (name == "__cf_pmr_deallocate") {
      auto it = resource_allocations.find(p.origin.allocation);
      if (it == resource_allocations.end() ||
          it->second.backing.bits != p.bits || it->second.size != size ||
          it->second.alignment != alignment)
        ub("deallocation", "memory resource pointer, byte count or alignment "
                           "differs from allocation");
      auto backing = it->second.backing;
      resolve(p, size, false, alignment, true);
      resource_allocations.erase(it);
      return backing;
    }
    if (resource_allocations.size() >= 1000000)
      error("memory resource allocation limit exceeded", "E.vm.limit");
    auto [region, off] = resolve(p, size, true, alignment, true);
    auto id = next_allocation++;
    resource_allocations.emplace(
        id, ResourceAllocation{args.front(), p, size, alignment});
    // The storage may have contained a destroyed object in an earlier use.
    for (size_t i = off; i < off + size; ++i)
      if (region->initialized[i] >= Inactive)
        region->initialized[i] = Uninitialized;
    p.origin.lo = p.bits;
    p.origin.hi = p.bits + size;
    p.origin.base_stride = 0;
    p.origin.allocation = id;
    return p;
  }
  error("invalid memory resource intrinsic", "E.vm.unresolved");
}
} // namespace cf::ir
