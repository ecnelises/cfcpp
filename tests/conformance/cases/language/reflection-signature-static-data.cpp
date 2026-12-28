/* cf-test
purpose = "A static reflection does not affect the function type of a class-valued return."
clauses = ["basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
struct A;
A f(int);
using I = decltype(^^::);
struct A {
  static constexpr I value = ^^int;
};
int main() { return 42; }
