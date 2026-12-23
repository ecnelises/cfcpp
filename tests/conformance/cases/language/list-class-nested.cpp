/* cf-test
purpose = "Rank nested braced arguments in a second constructor selection."
clauses = ["over.ics.list","over.best.ics"]
mode = "run"
result = 42
*/
struct A {
  A(int, int) {}
};
struct B {
  B(int *) {}
};
struct X {
  X(A) {}
};
struct Y {
  Y(B) {}
};
int f(X) { return 42; }
int f(Y) { return 0; }
int main() { return f({{1, 2}}); }
