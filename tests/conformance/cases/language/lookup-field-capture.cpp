/* cf-test
purpose = "A default capture reaches an inherited field before the global variable."
clauses = ["class.member.lookup", "basic.lookup.unqual", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
int number = 1;
struct B {
  int number = 42;
};
struct D : B {
  int f() {
    return [&]() { return number; }();
  }
};
int main() {
  D d;
  return d.f();
}
