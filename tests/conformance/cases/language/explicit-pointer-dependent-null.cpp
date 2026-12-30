/* cf-test
purpose = "Retain a wide functional conversion of nullptr in a template."
clauses = ["expr.type.conv", "temp.inst", "expr.reinterpret.cast"]
mode = "run"
result = 42
*/
using Word = unsigned long long;
template<class T, class P> auto get(P v) { return T(v); }
int main() {
  auto u = get<Word>(nullptr);
  return 42;
}
