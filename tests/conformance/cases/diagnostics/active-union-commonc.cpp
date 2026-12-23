/* cf-test
purpose = "Exclude the common initial sequence exception in constant evaluation"
clauses = ["class.union","basic.life","class.mem","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct A {
  int x;
  int y;
};
struct B {
  int i;
  float j;
};
union V {
  A a;
  B b;
};
constexpr V v{{42, 1}};
static_assert(v.b.i == 42); // cf-fail
int main() { return 42; }
