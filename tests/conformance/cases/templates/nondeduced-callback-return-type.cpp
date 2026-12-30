/* cf-test
purpose = "Substitute a non-deduced callback result type."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<class T> struct Id {
  using type = T;
};
struct V {
  int n;
};
V v{42};
template<class T> int call(T x, typename Id<T>::type (*f)(int)) {
  return f(42);
}
int main() {
  return call(0, [](int i) { return i; });
}
