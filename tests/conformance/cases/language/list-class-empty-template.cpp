/* cf-test
purpose = "Reject empty braces for a constructor template with an undeduced argument."
clauses = ["over.ics.list","over.match.list"]
mode = "run"
result = 42
*/
struct A {
  A() = default;
};
struct B {
  template <class T> B(T) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({}); }
