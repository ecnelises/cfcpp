/* cf-test
purpose = "Preserve lvalue binding for a single reference-related element."
clauses = ["over.ics.list","over.ics.ref"]
mode = "run"
result = 42
*/
struct A {
  A() = default;
  A(int) {}
};
struct B {
  B(int) {}
};
int f(A &&) { return 0; }
int f(const A &) { return 42; }
int f(B) { return 1; }
int main() {
  A a;
  return f({a});
}
