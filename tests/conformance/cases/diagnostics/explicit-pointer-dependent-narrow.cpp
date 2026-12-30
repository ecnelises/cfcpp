/* cf-test
purpose = "Reject a narrow dependent target after substitution."
clauses = ["expr.type.conv", "temp.inst"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
int x;
using Word = unsigned long long;
template<class T, class P> auto get(P v) { return T(v); } // cf-fail
int main() {
  auto u = get<int>(&x);
  return 42;
}
