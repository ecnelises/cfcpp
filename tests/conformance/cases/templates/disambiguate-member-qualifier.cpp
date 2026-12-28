/* cf-test
purpose = "Recognize an explicit template argument list after the class qualifier."
clauses = ["temp.names", "expr.ref"]
mode = "run"
result = 42
*/
struct X {
  template<class T> int a(T n) { return n; }
};
int main() {
  X x;
  return x.X::template a<int>(42);
}
