/* cf-test
purpose = "Forward arguments to base specializations whose type list has its own expansion."
clauses = ["temp.variadic", "class.base.init"]
mode = "run"
result = 42
*/
#include <utility>
template <class...> struct List {};
template <class L, unsigned N> struct Entry {
  int v;
  Entry(int n) : v(n + N) {}
};
template <class T, class I> struct Store;
template <class... T, unsigned... I>
struct Store<List<T...>, std::integer_sequence<unsigned, I...>>
    : Entry<List<T...>, I>... {
  template <class... V>
  Store(V &&...v) : Entry<List<T...>, I>(std::forward<V>(v))... {}
  template <unsigned N> int get() { return Entry<List<T...>, N>::v; }
};
int main() {
  Store<List<short, long>, std::integer_sequence<unsigned, 0, 1>> s(20, 21);
  return s.get<0>() + s.get<1>();
}
