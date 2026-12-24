/* cf-test
purpose = "Directly construct the result from an immovable prvalue."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "class.copy.ctor"]
mode = "run"
result = 42
years = [23, 26]
*/
struct C {
  C() = default;
  C(const C &) = delete;
  C(C &&) = delete;
  int n = 42;
};
int main() { return auto(C{}).n; }
