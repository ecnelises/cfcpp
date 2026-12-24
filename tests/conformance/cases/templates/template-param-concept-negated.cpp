/* cf-test
purpose = "Evaluate a negation outside a concept-dependent constraint."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept No = false;
template <template <class> concept C>
  requires(!C<int>)
int f() {
  return 42;
}
int main() { return f<No>(); }
