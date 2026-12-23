/* cf-test
purpose = "Propagate the enclosing object through an inner lambda to read a base field."
clauses = ["class.member.lookup", "basic.lookup.unqual", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
struct D : B {
  int f() {
    return [this]() { return [&] { return n; }(); }();
  }
};
int main() {
  D d;
  return d.f();
}
