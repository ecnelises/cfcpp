/* cf-test
purpose = "Match a template taking a variable template as an argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr int n = 42;
template <template <class> auto V> struct X {
  int value = V<int>;
};
template <template <template <class> auto> class T> int f() {
  return T<n>{}.value;
}
int main() { return f<X>(); }
