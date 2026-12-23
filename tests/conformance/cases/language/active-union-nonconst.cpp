/* cf-test
purpose = "A smaller active member suffices for initialization of the constant object"
clauses = ["class.union","basic.life","expr.const","dcl.init.aggr"]
mode = "run"
result = 42
hosted = false
*/
union X {
  double d;
  int i;
};
constexpr X u{.i = 42};
int main() { return u.i; }
