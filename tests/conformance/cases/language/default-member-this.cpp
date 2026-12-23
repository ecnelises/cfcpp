/* cf-test
purpose = "Refer to the object under construction by spelling this in a member initializer"
clauses = ["class.base.init","expr.prim.this"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int a;
  int b = this->a + 1;
  constexpr S(int a) : a(a) {}
};
constexpr S s(41);
static_assert(s.b == 42);
int main() {
  S t(41);
  return t.b;
}
