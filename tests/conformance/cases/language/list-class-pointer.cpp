/* cf-test
purpose = "Reject an integer to pointer conversion when ranking a list."
clauses = ["over.ics.list"]
mode = "run"
result = 42
*/
struct A {
  A(int, int) {}
};
struct B {
  B(int *, int) {}
};
int f(const A &) { return 42; }
int f(B &&) { return 0; }
int main() { return f({1, 2}); }
