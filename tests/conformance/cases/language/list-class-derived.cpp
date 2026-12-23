/* cf-test
purpose = "Prefer a derived-to-base conversion over a user-defined conversion."
clauses = ["over.ics.list"]
mode = "run"
result = 42
*/
struct A {
  A() {}
};
struct D : A {};
struct B {
  B(const D &) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() {
  D d;
  return f({d});
}
