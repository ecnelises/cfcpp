/* cf-test
purpose = "Select user deduction guides by their trailing constraints."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
#include <type_traits>
template <class T> struct Wrap {
  constexpr Wrap(int v) : value(v) {}
  T value;
};
template <class U>
Wrap(U u)->Wrap<int>
  requires(sizeof(u) == 1);
template <class U>
Wrap(U u)->Wrap<long>
  requires(sizeof(u) > 1);
int main() {
  Wrap a(char(20));
  Wrap b(22);
  static_assert(std::is_same_v<decltype(a), Wrap<int>>);
  static_assert(std::is_same_v<decltype(b), Wrap<long>>);
  return a.value + b.value;
}
