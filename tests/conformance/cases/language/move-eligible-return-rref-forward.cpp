/* cf-test
purpose = "Forward a named rvalue reference in a return statement."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T> T &&f(T &&r) { return r; }
int main() {
  int n = 40;
  return f(n) + f(2);
}
