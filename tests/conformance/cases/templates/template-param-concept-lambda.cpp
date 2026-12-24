/* cf-test
purpose = "Retain the concept parameter in the environment of a generic lambda."
clauses = ["temp.arg.template", "expr.prim.lambda"]
mode = "run"
result = 42
years = [26]
*/
template <class>
concept Yes = true;
template <template <class> concept C> int f() {
  return []<class T>(T x) { return C<T> ? x : 1; }(42);
}
int main() { return f<Yes>(); }
