/* cf-test
purpose = "A sideways dynamic_cast stops at the target base subobject."
clauses = ["expr.add", "expr.dynamic.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Left {
  virtual constexpr int f() const { return 0; }
};
struct Right {
  virtual constexpr int g() const { return 1; }
};
struct Item : Left, Right {
  int data[8]{};
};
constexpr Item items[2]{};
constexpr const Right *r = items;
constexpr auto l = dynamic_cast<const Left *>(r);
static_assert(l == items);
constexpr auto invalid = l + 2; // cf-fail
