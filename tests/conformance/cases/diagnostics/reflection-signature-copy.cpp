/* cf-test
purpose = "Apply the immediate signature rule to a disabled, deleted copy constructor."
clauses = ["basic.types.general", "expr.const.imm", "temp.inst", "class.copy.ctor"]
years = [26]
mode = "diagnose"
code = "E.reflect.function"
*/
using I = decltype(^^::);
template<class T> struct X {
  T value;
  X(const X &) // cf-fail
  requires false = delete;
};
int main() { return sizeof(X<I>) ? 42 : 1; }
