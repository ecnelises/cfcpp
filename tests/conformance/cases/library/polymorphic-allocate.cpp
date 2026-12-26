/* cf-test
purpose = "Construct and destroy the actual derived type through the allocator and move it when a polymorphic value changes allocation domains"
clauses = ["polymorphic", "polymorphic.general", "polymorphic.ctor", "polymorphic.assign", "polymorphic.dtor"]
mode = "run"
result = 42
years = [26]
hosted = true
reference_requires = {__cpp_lib_polymorphic = 202502}
*/
#include <memory>
#include <type_traits>
#include <utility>

struct Base {
  virtual int read() const { return 0; }
  virtual ~Base() = default;
};
int moves = 0, copies = 0;
bool fail = false;
struct Item : Base {
  int n;
  explicit Item(int v) : n(v) {}
  Item(const Item &other) : n(other.n) {
    if (fail)
      throw 1;
    ++copies;
  }
  Item(Item &&other) : n(other.n) {
    if (fail)
      throw 2;
    other.n = -1;
    ++moves;
  }
  int read() const override { return n; }
};

int live[3]{}, blocks[3]{};
template <class T> struct Owner {
  using value_type = T;
  int id;
  explicit Owner(int n) : id(n) {}
  template <class U> Owner(const Owner<U> &a) noexcept : id(a.id) {}
  T *allocate(std::size_t n) {
    ++blocks[id];
    return std::allocator<T>{}.allocate(n);
  }
  void deallocate(T *p, std::size_t n) noexcept {
    --blocks[id];
    std::allocator<T>{}.deallocate(p, n);
  }
  template <class U, class... Args> void construct(U *p, Args &&...args) {
    std::construct_at(p, std::forward<Args>(args)...);
    if constexpr (std::is_same_v<U, Item>)
      ++live[id];
  }
  template <class U> void destroy(U *p) noexcept {
    if constexpr (std::is_same_v<U, Item>)
      --live[id];
    std::destroy_at(p);
  }
  bool operator==(const Owner &a) const noexcept { return id == a.id; }
};

static_assert(!std::is_convertible_v<Item, std::polymorphic<Base>>);
using Value = std::polymorphic<Base, Owner<Base>>;

bool test() {
  Owner<Base> a(1), b(2);
  Value x(std::allocator_arg, a, std::in_place_type<Item>, 23);
  Value y(std::allocator_arg, b, x);
  if (copies != 1 || live[1] != 1 || live[2] != 1)
    return false;
  Value z(std::allocator_arg, b, std::move(x));
  if (moves != 1 || z->read() != 23 || live[2] != 2 || copies != 1)
    return false;
  Value w(std::allocator_arg, a, std::in_place_type<Item>, 19);
  int before = blocks[1];
  fail = true;
  try {
    w = y;
    return false;
  } catch (int n) {
    if (n != 1 || w->read() != 19 || blocks[1] != before)
      return false;
  }
  try {
    w = std::move(y);
    return false;
  } catch (int n) {
    if (n != 2 || w->read() != 19 || y->read() != 23 || blocks[1] != before)
      return false;
  }
  fail = false;
  w = std::move(y);
  if (w->read() != 23 || w.get_allocator().id != 1 || moves != 2)
    return false;
  w = z;
  return (*w).read() == 23 && copies == 2 && w.get_allocator().id == 1;
}
int main() {
  return test() && !blocks[1] && !blocks[2] && !live[1] && !live[2] ? 42 : 1;
}
