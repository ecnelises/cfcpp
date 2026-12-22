/* cf-test
purpose = "An exception from return operand temporaries destroys the unique result of a comma prvalue."
clauses = ["except.ctor","stmt.return","expr.comma"]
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
A f() { return (B{}, A{}); }
int main() {
  try {
    A a = f();
  } catch (int e) {
    return n + e;
  }
  return 1;
}
