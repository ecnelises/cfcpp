/* cf-test
purpose = "Retain a designated variant in the static initialization image"
clauses = ["class.union","basic.life","dcl.init.aggr","expr.const"]
mode = "run"
result = 42
hosted = false
*/
union U {
  int a;
  int b;
};
constexpr U u{.b = 42};
static_assert(u.b == 42);
int main() { return u.b; }
