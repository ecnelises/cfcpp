/* cf-test
purpose = "Apply a fixed type before ranking conversions in an alias guide."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T, class V> struct Pair {
  T first;
  V second;
  Pair(T x, V y) : first(x), second(y) {}
};
template <class T> using Left = Pair<int, T>;
int main() {
  Left p(short(40), char(2));
  static_assert(std::is_same_v<decltype(p), Pair<int, char>>);
  return p.first + p.second;
}
