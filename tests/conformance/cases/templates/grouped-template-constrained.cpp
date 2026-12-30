/* cf-test
purpose = "Identical parameter types with and without a constraint admit partial ordering."
clauses = ["temp.fct", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T> int(f)(T x) { return 1; }
template<class T>
  requires(sizeof(T) > 1)
int((f))(T x) {
  return x;
}
int main() { return f(42); }
