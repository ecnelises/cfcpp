/* cf-test
purpose = "Permit user-defined conversions for individual list elements."
clauses = ["over.ics.list","over.best.ics"]
mode = "run"
result = 42
*/
struct X {
  X(int) {}
};
struct A {
  A(X, X) {}
};
struct B {
  B(int *, int *) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
