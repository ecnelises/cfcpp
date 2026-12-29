/* cf-test
purpose = "Move a class value and forward a closure through the standard library."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
#include <utility>
namespace L {
struct E;
struct E {
  template<class... T> friend E f(E e, T &&...t);
  int i;
};
struct Other {
  template<class... T> friend E f(E e, T &&...t);
};
template<class... T> E f(E e, T &&...hs) { return {42}; }
template<class... U> int g(E e, U &&...args) {
  return f(std::move(e), std::forward<U>(args)...).i;
}
int test() {
  return g(E{}, [](int) { return 42; });
}
} // namespace L
int main() { return L::test(); }
