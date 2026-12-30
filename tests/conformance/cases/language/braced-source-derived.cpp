/* cf-test
purpose = "Retain a standard derived-to-base binding through nested braces."
clauses = ["over.best.ics", "over.ics.list"]
mode = "run"
result = 42
*/
struct B {
  int n;
  B(int a) : n(a) {}
  B(const B &) = default;
};
struct D : B {
  D(int a) : B(a) {}
};
int f(B b) { return b.n; }
int main() {
  D d(42);
  return f({{d}});
}
