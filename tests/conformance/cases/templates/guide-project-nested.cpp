/* cf-test
purpose = "Deduce a nested specialization inside an alias argument."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct Box {
  T value;
};
template <class V> struct Copy {
  int n;
  Copy(V x) : n(x.value) {}
};
template <class T> using Unbox = Copy<Box<T>>;
int main() {
  Unbox x(Box<int>{42});
  static_assert(std::is_same_v<decltype(x), Copy<Box<int>>>);
  return x.n;
}
