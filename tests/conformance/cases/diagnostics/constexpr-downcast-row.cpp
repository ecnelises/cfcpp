/* cf-test
purpose = "Downcasting a base pointer into a multidimensional array recovers one row, not the full union member."
clauses = ["expr.add", "expr.static.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  int i;
};
struct Derived : Base {};
union Matrix {
  Derived items[2][3];
  int other;
};
constexpr Matrix m{.items = {}};
constexpr const Base *b = &m.items[0][1];
constexpr auto invalid = static_cast<const Derived *>(b) + 3; // cf-fail
