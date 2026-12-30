/* cf-test
purpose = "Substitute the iterator value type before checking a callback."
clauses = ["temp.deduct.type", "iterator.traits"]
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
  return call(&v, [](const V *p) { return p->n; });
}
