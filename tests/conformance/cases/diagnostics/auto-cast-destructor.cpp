/* cf-test
purpose = "Check deletion of the temporary destructor."
clauses = ["expr.type.conv", "dcl.type.auto.deduct"]
mode = "diagnose"
code = "E.dtor.deleted"
years = [23, 26]
*/
struct C {
  int n;
  C(int n) : n(n) {}
  ~C() = delete;
};
using D = decltype(auto(C(1))); // cf-fail
int main() { return 42; }
