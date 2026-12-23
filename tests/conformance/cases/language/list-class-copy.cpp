/* cf-test
purpose = "Include an implicit copy constructor for a single same-type element."
clauses = ["over.ics.list"]
mode = "run"
result = 42
*/
struct A {
  A() = default;
};
struct B {
  B(int) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() {
  A a;
  return f({a});
}
