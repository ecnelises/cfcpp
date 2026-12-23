/* cf-test
purpose = "Compare union member pointers as equal while retaining the selected member"
clauses = ["class.union","basic.life","expr.eq","expr.mptr.oper"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
int read(U &u, int U::*p) { return u.*p; }
static_assert(&U::a == &U::b);
int main() {
  U u{.b = 42};
  return read(u, &U::b);
}
