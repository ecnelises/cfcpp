/* cf-test
purpose = "Substitute defaults of a projected template in declaration order."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T, class U = T> struct Pair {
  T a;
  U b;
  Pair(T x) : a(x), b(x) {}
};
template <class T> using Same = Pair<T>;
int main() {
  Same x{21};
  static_assert(std::is_same_v<decltype(x), Pair<int, int>>);
  return x.a + x.b;
}
