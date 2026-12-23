/* cf-test
purpose = "A captured object supplies an inherited field before a global type alias."
clauses = ["class.member.lookup", "basic.lookup.unqual", "expr.prim.lambda.capture"]
mode = "run"
result = 42
*/
using count = long;
struct B {
  int count = 42;
};
struct D : B {
  int f() {
    return [this]() { return count; }();
  }
};
int main() {
  D d;
  return d.f();
}
