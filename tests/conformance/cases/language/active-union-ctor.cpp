/* cf-test
purpose = "A constexpr union constructor selects a non-first data member"
clauses = ["class.union","basic.life","class.base.init","expr.const"]
mode = "run"
result = 42
hosted = false
*/
union V {
  int i;
  double d;
  constexpr V() : d(42.) {}
  constexpr ~V() {}
};
constexpr V u;
int main() { return u.d; }
