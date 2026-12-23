/* cf-test
purpose = "Prefer a constructible single-element destination."
clauses = ["over.ics.list"]
mode = "run"
result = 42
*/
struct A {
  A(int i) : n(i) {}
  int n;
};
struct B {
  B(void *) {}
};
int f(A a) { return a.n; }
int f(B) { return 0; }
int main() { return f({42}); }
