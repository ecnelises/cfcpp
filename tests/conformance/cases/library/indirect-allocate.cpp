/* cf-test
purpose = "Initialize a stateful allocator before construction, copy through a const reference and rebuild for unequal non-propagating allocations with rollback"
clauses = ["indirect", "indirect.ctor", "indirect.assign", "indirect.dtor"]
mode = "run"
result = 42
years = [26]
hosted = true
reference_requires = {__cpp_lib_indirect = 202502}
*/
#include <memory>
#include <type_traits>
#include <utility>

int counts[3]{};
int assignments = 0;
bool fail = false;
template <class T> struct Owner {
  using value_type = T;
  int id;
  constexpr explicit Owner(int i = 1) : id(i) {}
  template <class U> constexpr Owner(const Owner<U> &a) noexcept : id(a.id) {}
  T *allocate(std::size_t n) {
    ++counts[id];
    return std::allocator<T>{}.allocate(n);
  }
  void deallocate(T *p, std::size_t n) noexcept {
    --counts[id];
    std::allocator<T>{}.deallocate(p, n);
  }
  bool operator==(const Owner &a) const noexcept { return id == a.id; }
};

struct Box {
  int value;
  explicit Box(int n = 7) : value(n) {}
  Box(Box &) = delete;
  Box(const Box &other) : value(other.value) {
    if (fail)
      throw 1;
  }
  Box(Box &&other) : value(other.value) {
    if (fail)
      throw 2;
    other.value = -1;
  }
  Box &operator=(Box &) = delete;
  Box &operator=(const Box &other) {
    ++assignments;
    value = other.value;
    return *this;
  }
  Box &operator=(Box &&) = delete;
};
using Value = std::indirect<Box, Owner<Box>>;
static_assert(!std::is_convertible_v<int, std::indirect<int>>);
static_assert(std::is_constructible_v<std::indirect<std::allocator_arg_t>,
                                      std::allocator_arg_t>);

bool test() {
  Value a, b(std::in_place, 12);
  Value copy(a);
  if (counts[1] != 3 || copy->value != 7)
    return false;
  copy = b;
  if (assignments != 1 || copy->value != 12)
    return false;
  Owner<Box> second(2);
  Value c(std::allocator_arg, second, std::in_place, 30);
  fail = true;
  try {
    c = b;
    return false;
  } catch (int n) {
    if (n != 1 || counts[2] != 1 || c->value != 30)
      return false;
  }
  try {
    c = std::move(b);
    return false;
  } catch (int n) {
    if (n != 2 || c->value != 30 || b->value != 12 || counts[2] != 1)
      return false;
  }
  fail = false;
  c = b;
  if (c->value != 12 || c.get_allocator().id != 2 || assignments != 1)
    return false;
  c = std::move(a);
  if (!a.valueless_after_move() || c->value != 7 || counts[1] != 2)
    return false;
  Value d(std::allocator_arg, second, std::move(b));
  return b.valueless_after_move() && d->value == 12 && counts[1] == 1 &&
         counts[2] == 2;
}
int main() {
  return test() && counts[0] == 0 && counts[1] == 0 && counts[2] == 0 ? 42 : 1;
}
