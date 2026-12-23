#pragma once
#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

// Track storage ownership across every allocator rebind. Count the
// container's value objects separately from implementation-private nodes.
struct NodeLog {
  void *pointers[64]{};
  int owners[64]{};
  int live = 0;
  int made = 0;
  int lost = 0;
  int budget = -1;
  bool error = false;
  void track(void *p, int owner) {
    for (int i = 0; i < 64; ++i)
      if (!pointers[i]) {
        pointers[i] = p;
        owners[i] = owner;
        ++live;
        return;
      }
    error = true;
  }
  void untrack(void *p, int owner) {
    for (int i = 0; i < 64; ++i)
      if (pointers[i] == p) {
        if (owners[i] != owner)
          error = true;
        pointers[i] = nullptr;
        --live;
        return;
      }
    error = true;
  }
  bool ok() const { return !live && !error && made == lost; }
};
template <class T, class Value = T, bool Propagate = false>
struct NodeAllocator {
  template <class U> struct rebind {
    using other = NodeAllocator<U, Value, Propagate>;
  };
  using value_type = T;
  using propagate_on_container_copy_assignment = std::bool_constant<Propagate>;
  using propagate_on_container_move_assignment = std::bool_constant<Propagate>;
  using propagate_on_container_swap = std::bool_constant<Propagate>;
  NodeLog *log;
  int id;
  NodeAllocator(NodeLog &l, int i) noexcept : log(&l), id(i) {}
  template <class U>
  NodeAllocator(const NodeAllocator<U, Value, Propagate> &a) noexcept
      : log(a.log), id(a.id) {}
  NodeAllocator select_on_container_copy_construction() const {
    return NodeAllocator(*log, id + 1);
  }
  template <class U>
  bool operator==(const NodeAllocator<U, Value, Propagate> &a) const noexcept {
    return id == a.id && log == a.log;
  }
  T *allocate(std::size_t n) {
    if (log->budget == 0)
      throw std::bad_alloc();
    if (log->budget > 0)
      --log->budget;
    auto p = std::allocator<T>{}.allocate(n);
    log->track(p, id);
    return p;
  }
  void deallocate(T *p, std::size_t n) noexcept {
    log->untrack(p, id);
    std::allocator<T>{}.deallocate(p, n);
  }
  template <class U, class... Args> void construct(U *p, Args &&...args) {
    std::construct_at(p, std::forward<Args>(args)...);
    if constexpr (std::is_same_v<U, Value>)
      ++log->made;
  }
  template <class U> void destroy(U *p) noexcept {
    if constexpr (std::is_same_v<U, Value>)
      ++log->lost;
    std::destroy_at(p);
  }
};
