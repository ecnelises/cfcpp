/* cf-test
purpose = "An implicit trivial class assignment starts the selected member lifetime"
clauses = ["class.union","basic.life"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int i;
};
union V {
  A a;
  int b;
};
int main() {
  V u{.b = 42};
  u.a = A{42};
  return u.a.i;
}
