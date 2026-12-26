/* cf-test
purpose = "A pointer to the first base subobject cannot walk the array of derived objects."
clauses = ["expr.add", "conv.ptr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  int i;
};
struct Derived : Base {};
constexpr Derived items[3]{};
constexpr const Base *first = items;
constexpr auto invalid = first + 2; // cf-fail
