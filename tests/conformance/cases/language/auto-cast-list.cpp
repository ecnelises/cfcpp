/* cf-test
purpose = "Select an initializer-list constructor after brace deduction."
clauses = ["expr.type.conv", "dcl.type.auto.deduct", "over.match.list"]
mode = "run"
result = 42
years = [23, 26]
*/
#include <initializer_list>
struct C {
  int n;
  C() : n(18) {}
  C(const C &c) : n(c.n + 1) {}
  C(std::initializer_list<C> init) : n(init.begin()->n + 4) {}
};
int main() {
  C c;
  return auto(c).n + auto{c}.n;
}
