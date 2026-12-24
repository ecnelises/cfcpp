/* cf-test
purpose = "Supply a dependent template argument as a default."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class> struct X {
  int n = 42;
};
template <template <class> class V> constexpr int value = V<int>{}.n;
template <template <class> class T,
          template <template <class> class U = T> auto W>
int f() {
  return W<>;
}
int main() { return f<X, value>(); }
