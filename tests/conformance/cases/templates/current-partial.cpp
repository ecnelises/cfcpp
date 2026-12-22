/* cf-test
purpose = "The injected class name in a partial specialization preserves the original template arguments"
clauses = ["temp.local","temp.dep.type"]
mode = "run"
result = 42
*/
template <class> struct Meta;
template <class T> struct Pair;
template <class T> struct Meta<Pair<T>> {
  using type = T;
};
template <class T> struct Pair<T *> {
  using value_type = typename Meta<Pair>::type;
  value_type x;
};
int main() {
  int i = 42;
  Pair<int *> p{&i};
  return *p.x;
}
