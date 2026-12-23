/* cf-test
purpose = "Rank named conversions by the implicit object reference qualifier."
clauses = ["expr.ref","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  operator int() const & { return 1; }
  operator int() && { return 42; }
};
int main() {
  X x;
  return x.operator int() == 1 ? X{}.operator int() : 2;
}
