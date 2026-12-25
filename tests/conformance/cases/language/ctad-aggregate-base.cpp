/* cf-test
purpose = "Aggregate deduction includes direct public non-virtual base classes."
clauses = ["over.match.class.deduct", "dcl.type.class.deduct"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T> struct Base {
  T first;
};
template <class T, class U> struct Derived : Base<T> {
  U second;
};
struct PlainBase {
  int first;
};
template <class U> struct PlainDerived : PlainBase {
  U second;
};
constexpr Derived d{Base<int>{10}, 32L};
static_assert(std::is_same_v<decltype(d), const Derived<int, long>>);
constexpr PlainDerived p{{10}, 32L};
static_assert(std::is_same_v<decltype(p), const PlainDerived<long>>);
int main() {
  int a = d.first + static_cast<int>(d.second);
  int b = p.first + static_cast<int>(p.second);
  return (a == 42 && b == 42) ? 42 : 1;
}
