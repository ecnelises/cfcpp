/* cf-test
purpose = "The following default can name an earlier default argument class."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T = class S, class U = S> struct X {
  U *p;
};
S *q;
int main() {
  X<> a{q};
  return a.p ? 1 : 42;
}
