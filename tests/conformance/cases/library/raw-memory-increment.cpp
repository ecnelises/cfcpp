/* cf-test
purpose = "Destroy the most recent object if advancing a single-pass input iterator throws."
clauses = ["uninitialized.copy", "specialized.algorithms", "except.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
struct Value {
  static inline int alive;
  explicit Value(int) { ++alive; }
  ~Value() { --alive; }
  Value *operator&() = delete;
};
struct Input {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using pointer = const int *;
  using reference = const int &;
  using iterator_category = std::input_iterator_tag;
  const int *p;
  const int &operator*() const { return *p; }
  Input &operator++() {
    if (*p == 3)
      throw Value::alive;
    ++p;
    return *this;
  }
  Input operator++(int) {
    auto t = *this;
    ++*this;
    return t;
  }
  friend bool operator==(Input x, Input y) { return x.p == y.p; }
};
int main() {
  int a[] = {1, 2, 3, 4};
  auto p = std::allocator<Value>{}.allocate(4);
  int n = 0;
  try {
    std::uninitialized_copy_n(Input{a}, 4, p);
  } catch (int e) {
    n += e;
  }
  if (Value::alive || n != 3)
    return 1;
  try {
    std::ranges::uninitialized_copy(Input{a}, Input{a + 4}, p, p + 4);
  } catch (int e) {
    n += e;
  }
  std::allocator<Value>{}.deallocate(p, 4);
  return n == 6 && Value::alive == 0 ? 42 : 2;
}
