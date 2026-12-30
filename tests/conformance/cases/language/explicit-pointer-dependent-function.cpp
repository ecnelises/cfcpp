/* cf-test
purpose = "Retain functional conversion of a function pointer parameter."
clauses = ["expr.type.conv", "temp.inst", "conv.func"]
mode = "run"
result = 42
*/
int f() { return 1; }
using Word = unsigned long long;
template<class T, class P> auto get(P v) { return T(v); }
int main() {
  auto u = get<Word>(f);
  return 42;
}
