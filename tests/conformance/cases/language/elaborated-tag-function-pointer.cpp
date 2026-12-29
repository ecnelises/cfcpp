/* cf-test
purpose = "Introduce a parameter type in a function pointer alias."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  using F = int (*)(class S &);
};
struct S {
  int n;
};
int f(S &s) { return s.n; }
int main() {
  A::F g = f;
  S s{42};
  return g(s);
}
