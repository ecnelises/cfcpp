/* cf-test
purpose = "The injected class name carries the primary arguments during member type deduction"
clauses = ["temp.local","temp.dep.type"]
mode = "run"
result = 42
*/
template <class> struct Meta;
template <class T> struct Pair;
template <class T> struct Meta<Pair<T>> {
  using type = T;
};
template <class T> struct Pair {
  using value_type = typename Meta<Pair>::type;
  value_type x;
};
int main() {
  Pair<int> p{42};
  return p.x;
}
