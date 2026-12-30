/* cf-test
purpose = "Pass an lvalue closure to a callback parameter using iterator traits."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
#include <iterator>

struct V {
  int n;
};
V v{42};
template<class T>
int call(T a, int (*f)(const typename std::iterator_traits<T>::value_type *)) {
  return f(a);
}
int main() {
  auto g = [](const V *p) { return p->n; };
  return call(&v, g);
}
