/* cf-test
purpose = "Name a member parameter by its class name in an out-of-line definition."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  int f(struct S &);
};
struct S {
  int n;
};
int A::f(S &s) { return s.n; }
int main() {
  S s{42};
  return A{}.f(s);
}
