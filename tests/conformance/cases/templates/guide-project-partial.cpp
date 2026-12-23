/* cf-test
purpose = "Recover an alias argument by matching the concrete return type of a guide."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
#include <type_traits>

template <class T> struct Storage {
  int n;
  template <class U> Storage(U x) : n(*x) {}
};
template <class T> Storage(T *) -> Storage<T *>;
template <class V> using Ptr = Storage<V *>;
int main() {
  int n = 42;
  Ptr p(&n);
  static_assert(std::is_same_v<decltype(p), Storage<int *>>);
  return p.n;
}
