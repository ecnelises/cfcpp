/* cf-test
purpose = "Reject implicit use of an explicit conversion specialization."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct", "temp.mem", "temp.over.link"]
mode = "diagnose"
code = "E.type.conversion"
*/
struct D {
  template <class U> explicit(sizeof(U) == 1) operator U() const;
};
template <class T> D::operator T() const { return 42; }
int main() {
  char c = D{}; // cf-fail
  return c;
}
