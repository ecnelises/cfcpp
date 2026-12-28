/* cf-test
purpose = "A copy assignment defaulted on the first declaration can become immediate."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst", "class.copy.assign"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
template<class T> struct X {
  T value;
  X &operator=(const X &) = default;
};
int main() { return sizeof(X<I>) ? 42 : 1; }
