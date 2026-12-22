/* cf-test
purpose = "A completed result object is destroyed when a local destructor interrupts return."
clauses = ["except.ctor","stmt.return"]
mode = "run"
result = 42
hosted = false
*/
int n;
struct A {
  ~A() { n += 2; }
};
struct B {
  ~B() noexcept(false) { throw 40; }
};
A f() {
  B b;
  return A{};
}
int main() {
  try {
    A a = f();
  } catch (int e) {
    return n + e;
  }
  return 1;
}
