/* cf-test
purpose = "Preserve an unexpanded argument pack through a chain of aliases."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class... T> struct A {
  int value;
  A(T... x) : value((x + ... + 0)) {}
};
template <class... U> using B = A<U...>;
template <class... V> using C = B<int, V...>;
int main() {
  C x(short(40), char(2));
  static_assert(std::is_same_v<decltype(x), A<int, char>>);
  return x.value;
}
