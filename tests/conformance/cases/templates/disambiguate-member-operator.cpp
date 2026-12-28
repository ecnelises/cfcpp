/* cf-test
purpose = "Apply a disambiguator to the template call operator."
clauses = ["temp.names", "expr.ref"]
mode = "run"
result = 42
*/
struct X {
  template<class T> int operator()(T n) { return n; }
};
int main() {
  X x;
  return x.template operator()<int>(42);
}
