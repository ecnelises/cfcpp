/* cf-test
purpose = "Convert a comparator with two parameters using an iterator's value type."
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
int sort(T a, T b,
         int (*cmp)(const typename std::iterator_traits<T>::value_type *,
                    const typename std::iterator_traits<T>::value_type *)) {
  return cmp(a, b);
}
int main() {
  return sort(&v, &v,
              [](const V *a, const V *b) -> int { return a->n - b->n + 42; });
}
