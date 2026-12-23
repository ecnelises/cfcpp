/* cf-test
purpose = "An explicitly defaulted trivial class assignment can begin a union member lifetime"
clauses = ["class.union","basic.life","class.copy.assign"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int x;
  A &operator=(const A &) = default;
};
union V {
  int b;
  A a;
};
int main() {
  V v{.b = 5};
  v.a = A{42};
  return v.a.x;
}
