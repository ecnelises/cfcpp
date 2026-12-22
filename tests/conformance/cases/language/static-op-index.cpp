/* cf-test
purpose = "A static subscript operator preserves the side effect of a temporary object expression"
clauses = ["over.sub","expr.ref"]
mode = "diagnose"
[cxx20]
code = "E.version"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
int n = 0;
struct A {
  static int operator[](int a) { return a; } // cf-fail
};
A get() {
  ++n;
  return A{};
}
int main() {
  int r = get()[41];
  return r + n;
}
