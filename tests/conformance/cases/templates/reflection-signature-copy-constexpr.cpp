/* cf-test
purpose = "A disabled constexpr copy constructor of a class specialization can become immediate."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst", "class.copy.ctor"]
years = [26]
mode = "run"
result = 42
*/
using I = decltype(^^::);
template<class T> struct X {
  T value;
  constexpr X(const X &)
    requires false
  = delete;
};
int main() { return sizeof(X<I>) ? 42 : 1; }
