/* cf-test
purpose = "Check erroneous block limits and requests exceeding allocator capacity before allocating."
clauses = ["hive.capacity", "hive.overview"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <stdexcept>
using namespace std;
template <class T> struct A {
  using value_type = T;
  constexpr A() = default;
  template <class U> constexpr A(const A<U> &) {}
  constexpr size_t max_size() const noexcept { return 10; }
  T *allocate(size_t n) { return allocator<T>().allocate(n); }
  void deallocate(T *p, size_t n) { allocator<T>().deallocate(p, n); }
};
using H = hive<int, A<int>>;
static_assert(H::block_capacity_hard_limits().max <= 10);
int main() {
  H h(hive_limits(4, 4));
  h.reserve(7);
  h.insert(42);
  try {
    h.reserve(9);
    return 1;
  } catch (const length_error &) {
  }
  try {
    h.reshape({7, 2});
    return 2;
  } catch (const length_error &) {
  }
  if (h.capacity() != 8 || h.block_capacity_limits().max != 4 ||
      h.max_size() > 10)
    return 3;
  return *h.begin();
}
