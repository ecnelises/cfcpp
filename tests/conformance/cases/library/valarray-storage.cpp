/* cf-test
purpose = "Count element lifetimes across construction, resize and move assignment."
clauses = ["valarray.cons", "valarray.assign", "valarray.members"]
mode = "run"
result = 42
hosted = true
*/
#include <type_traits>
#include <utility>
#include <valarray>
struct Num {
  int value;
  static inline int live = 0;
  Num(int n = 0) : value(n) { ++live; }
  Num(const Num &n) : value(n.value) { ++live; }
  Num &operator=(const Num &n) {
    value = n.value;
    return *this;
  }
  Num &operator+=(const Num &n) {
    value += n.value;
    return *this;
  }
  ~Num() { --live; }
};
int main() {
  using A = std::valarray<Num>;
  static_assert(std::is_nothrow_move_constructible_v<A>);
  static_assert(std::is_nothrow_move_assignable_v<A>);
  {
    A a(Num(3), 4);
    if (Num::live != 4)
      return 1;
    A b = a;
    Num *p = &b[0];
    if (Num::live != 8 || p == &a[0])
      return 2;
    b += a;
    if (b.sum().value != 24)
      return 3;
    b.resize(3, Num(8));
    if (Num::live != 7 || b.sum().value != 24)
      return 4;
    a = std::move(b);
    if (a.sum().value != 24)
      return 5;
  }
  return Num::live == 0 ? 42 : 6;
}
