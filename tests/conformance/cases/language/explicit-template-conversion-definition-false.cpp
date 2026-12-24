/* cf-test
purpose = "Preserve explicit false on an out-of-class conversion definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  template <class T> explicit(false) operator T() const;
};
template <class U> C::operator U() const { return 42; }
int main() {
  int i = C{};
  return i;
}
