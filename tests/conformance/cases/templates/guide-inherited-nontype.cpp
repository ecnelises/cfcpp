/* cf-test
purpose = "Recover the class bound from a reference to an array."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <int N> struct Base {
  int n;
  Base(const char (&s)[N]) : n(N + s[0]) {}
};
template <int K> struct Text : Base<K> {
  using Base<K>::Base;
};
int main() {
  Text d("&ab");
  static_assert(std::is_same_v<decltype(d), Text<4>>);
  return d.n;
}
