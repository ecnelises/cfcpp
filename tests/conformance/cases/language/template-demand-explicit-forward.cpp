/* cf-test
purpose = "An explicit specialization can supply layout when the primary has no definition."
clauses = ["temp.inst","temp.expl.spec"]
mode = "run"
result = 42
*/
template <class T> struct X;
using P = X<int>;
template <> struct X<int> {
  int i;
};
int main() {
  P p{42};
  return p.i;
}
