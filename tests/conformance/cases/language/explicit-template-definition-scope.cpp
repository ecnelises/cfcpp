/* cf-test
purpose = "Find an explicit condition in the class scope on an out-of-class definition."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct C {
  static constexpr bool direct = true;
  template <class T> explicit(direct) C(T);
  int n;
};
template <class U> C::C(U i) : n(i) {}
int main() { return C(42).n; }
