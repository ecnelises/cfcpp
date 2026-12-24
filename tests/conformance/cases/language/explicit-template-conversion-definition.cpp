/* cf-test
purpose = "Rebind names in a conversion condition on an out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  template <class T> explicit(sizeof(T) == 1) operator T() const;
};
template <class U> C::operator U() const { return 21; }
int main() {
  int i = C{};
  return static_cast<char>(C{}) + i;
}
