/* cf-test
purpose = "Check conversion of a null pointer literal in a class list."
clauses = ["over.ics.list"]
mode = "run"
result = 42
*/
struct A {
  A(int *) {}
};
struct B {
  B(int) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({nullptr}); }
