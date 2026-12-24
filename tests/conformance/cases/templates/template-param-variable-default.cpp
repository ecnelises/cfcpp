/* cf-test
purpose = "Resolve the default variable template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int value = 42;
template <template <class> auto V = value> struct A {
  int n = V<int>;
};
int main() { return A<>{}.n; }
