/* cf-test
purpose = "Deducing a pointer alias captures its pointee type"
clauses = ["temp.alias","temp.deduct.type"]
mode = "run"
result = 42
*/
#include <utility>
template <class T> using Ptr = T *;
template <class T> int f(Ptr<T> p) {
  static_assert(std::is_same_v<T, int>);
  return *p;
}
int main() {
  int x = 42;
  return f(&x);
}
