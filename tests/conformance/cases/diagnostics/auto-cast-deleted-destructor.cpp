/* cf-test
purpose = "Check the copied object destructor in decltype."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.dtor.deleted"
years = [23, 26]
*/
struct X {
  X(const X &) {}
  ~X() = delete;
};
X &x();
using Y = decltype(auto(x())); // cf-fail
int main() { return 42; }
