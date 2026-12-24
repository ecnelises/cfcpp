/* cf-test
purpose = "Use a conversion specialization before its out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  template <class T> explicit(sizeof(T) == 1) operator T() const;
};
int before() {
  int i = C{};
  return i;
}
template <class U> C::operator U() const { return 21; }
int main() { return before() + static_cast<char>(C{}); }
