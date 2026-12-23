#pragma once
#include <string>
#include <memory>
struct AllocationLog {
  int live = 0, allocated = 0, frees = 0, hooks = 0;
  bool fail = false;
  AllocationLog *copy = nullptr;
};
template <class C, bool Copy = false, bool Move = false, bool Swap = false>
struct TrackingAllocator {
  using value_type = C;
  using propagate_on_container_copy_assignment = std::bool_constant<Copy>;
  using propagate_on_container_move_assignment = std::bool_constant<Move>;
  using propagate_on_container_swap = std::bool_constant<Swap>;
  using is_always_equal = std::false_type;
  template <class U> struct rebind {
    using other = TrackingAllocator<U, Copy, Move, Swap>;
  };
  AllocationLog *state;
  TrackingAllocator() = delete;
  explicit TrackingAllocator(AllocationLog *s) : state(s) {}
  template <class U>
  TrackingAllocator(const TrackingAllocator<U, Copy, Move, Swap> &a)
      : state(a.state) {}
  TrackingAllocator select_on_container_copy_construction() const {
    return TrackingAllocator(state->copy ? state->copy : state);
  }
  C *allocate(std::size_t n) {
    if (state->fail)
      throw std::bad_alloc();
    state->live += n;
    ++state->allocated;
    return std::allocator<C>{}.allocate(n);
  }
  void deallocate(C *p, std::size_t n) {
    state->live -= n;
    ++state->frees;
    std::allocator<C>{}.deallocate(p, n);
  }
  template <class U, class... Args> void construct(U *p, Args &&...args) {
    ++state->hooks;
    std::construct_at(p, static_cast<Args &&>(args)...);
  }
  template <class U> void destroy(U *p) {
    ++state->hooks;
    std::destroy_at(p);
  }
  bool operator==(const TrackingAllocator &x) const { return state == x.state; }
};
template <bool Copy = false, bool Move = false, bool Swap = false>
using Text = std::basic_string<char, std::char_traits<char>,
                               TrackingAllocator<char, Copy, Move, Swap>>;
