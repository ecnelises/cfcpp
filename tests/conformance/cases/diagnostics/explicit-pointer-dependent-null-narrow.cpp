/* cf-test
purpose = "Diagnose truncating a null pointer literal through a dependent type."
clauses = ["expr.type.conv", "temp.inst"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
using Word = unsigned long long;
template<class T, class P> auto get(P v) { return T(v); } // cf-fail
int main() {
  auto u = get<int>(nullptr);
  return 42;
}
