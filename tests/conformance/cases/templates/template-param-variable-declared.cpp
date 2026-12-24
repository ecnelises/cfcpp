/* cf-test
purpose = "Respect the argument scope when the template name is used within a constraint."
clauses = ["temp.arg.template", "temp.constr.decl"]
mode = "run"
result = 42
years = [26]
*/
template <class> constexpr bool yes = true;
template <template <class> auto V>
  requires(V<int>)
int f() {
  return 42;
}
int main() { return f<yes>(); }
