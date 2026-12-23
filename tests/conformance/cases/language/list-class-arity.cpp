/* cf-test
purpose = "Reject too few constructor parameters for a braced argument."
clauses = ["over.ics.list","over.match.list"]
mode = "run"
result = 42
*/
struct A {
  A(int, int) {}
};
struct B {
  B(int *) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
