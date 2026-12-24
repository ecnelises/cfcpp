/* cf-test
purpose = "Supply a template that accepts a type template template parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class> struct Box {
  int n = 42;
};
template <template <class> class C> constexpr int n = C<int>{}.n;
template <template <template <class> class> auto V> int f() { return V<Box>; }
int main() { return f<n>(); }
