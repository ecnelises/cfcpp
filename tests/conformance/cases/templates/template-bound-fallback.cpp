/* cf-test
purpose = "Discard a candidate after deduction when the inner constant parameter has an incompatible type."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, template <T> class F> int run(F<42>, T) { return 1; }
int run(...) { return 42; }
template <int N> struct B {};
int main() {
  int *p = nullptr;
  return run(B<42>{}, p);
}
