/* cf-test
purpose = "Use an explicit conversion template in a direct cast."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct"]
mode = "run"
result = 42
*/
struct S {
  template <class T> explicit(true) operator T() const { return 42; }
};
int f(int n) { return n; }
int main() {
  S s;
  return f(static_cast<int>(s));
}
