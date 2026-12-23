/* cf-test
purpose = "Deduce through the pointer type in a base template argument."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <type_traits>

template <class U> struct Read {
  int value;
  Read(U p) : value(*p) {}
};
template <class T> struct Deref : Read<T *> {
  using Read<T *>::Read;
};
int main() {
  int n = 42;
  Deref x(&n);
  static_assert(std::is_same_v<decltype(x), Deref<int>>);
  return x.value;
}
