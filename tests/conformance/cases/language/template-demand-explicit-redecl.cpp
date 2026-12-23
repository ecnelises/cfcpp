/* cf-test
purpose = "An explicit specialization can be declared before its definition."
clauses = ["temp.inst","temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T> struct X {
  int a;
};
template <> struct X<int>;
using P = X<int>;
template <> struct X<int> {
  int i;
};
int main() {
  P p{42};
  return p.i;
}
