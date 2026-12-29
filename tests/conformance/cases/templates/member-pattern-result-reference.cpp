/* cf-test
purpose = "Refer to an initially incomplete result through a reference."
clauses = ["dcl.fct.def.general"]
mode = "run"
result = 42
*/
template<class T> struct S &f(T &p) { return p; }
struct S {
  int n;
};
int main() {
  S s{42};
  return f(s).n;
}
