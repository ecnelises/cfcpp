/* cf-test
purpose = "Match a template taking a concept parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept True = true;
template <template <class> concept P> constexpr int value = P<int> ? 42 : 1;
template <template <template <class> concept> auto V> int f() {
  return V<True>;
}
int main() { return f<value>(); }
